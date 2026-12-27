#include "InterfaceGraphique.h"
#include "ApiManga.h"
#include <QtWidgets>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QEventLoop>
#include <QFile>
#include <QDir>
#include <QSaveFile>
#include <QTimer>
#include <QUrl>

namespace {
constexpr int tailleMax=1024*1024;
QString q(const std::string& texte) { return QString::fromUtf8(texte.data(),int(texte.size())); }
bool lireCache(const QString& chemin,int id,DonneesApi& d) {
    QFile f(chemin); std::string erreur;
    return f.open(QIODevice::ReadOnly) && f.size()<=tailleMax &&
        ApiManga::lireCache(f.readAll().toStdString(),id,d,erreur);
}
bool ecrireCache(const QString& chemin,const DonneesApi& d) {
    QSaveFile f(chemin); f.setDirectWriteFallback(false);
    auto octets=QByteArray::fromStdString(ApiManga::serialiser(d));
    return f.open(QIODevice::WriteOnly) && f.write(octets)==octets.size() && f.commit();
}
struct Reponse {
    QByteArray corps;
    int http=0;
    QString erreur;
    bool ok=false;
};
Reponse requete(QNetworkAccessManager& manager,int id,QProgressDialog& progression) {
    Reponse r;
    // Seul l'identifiant public du manga est envoyé, pas les profils ou la lecture.
    QNetworkRequest request{QUrl("https://api.jikan.moe/v4/manga/"+QString::number(id))};
    request.setHeader(QNetworkRequest::UserAgentHeader,"MangaManagerTP/1.0");
    request.setRawHeader("Accept","application/json");
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,QNetworkRequest::SameOriginRedirectPolicy);
    auto* reply=manager.get(request);
    QEventLoop boucle;
    QTimer limite; limite.setSingleShot(true);
    QObject::connect(&limite,&QTimer::timeout,reply,&QNetworkReply::abort);
    QObject::connect(&progression,&QProgressDialog::canceled,reply,&QNetworkReply::abort);
    QObject::connect(reply,&QNetworkReply::readyRead,&boucle,[&]{
        r.corps+=reply->readAll();
        if(r.corps.size()>tailleMax) reply->abort();
    });
    QObject::connect(reply,&QNetworkReply::finished,&boucle,&QEventLoop::quit);
    limite.start(12000);
    if(!reply->isFinished()) boucle.exec();
    limite.stop();
    r.corps+=reply->readAll();
    r.http=reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    r.ok=reply->error()==QNetworkReply::NoError && r.http==200 && r.corps.size()<=tailleMax;
    if(!r.ok) r.erreur=reply->errorString();
    reply->deleteLater();
    return r;
}
void pauseRequetes(QProgressDialog& progression) {
    if(progression.wasCanceled()) return;
    QEventLoop boucle;
    QTimer minuterie; minuterie.setSingleShot(true);
    QObject::connect(&minuterie,&QTimer::timeout,&boucle,&QEventLoop::quit);
    QObject::connect(&progression,&QProgressDialog::canceled,&boucle,&QEventLoop::quit);
    minuterie.start(1300); // moins de 60 requêtes par minute
    boucle.exec();
}
}

void InterfaceGraphique::enrichirCatalogue() {
    if(fichier.isEmpty() || bibliotheque.nombreMangas()==0) {
        QMessageBox::information(this,"Enrichissement","Ouvrez d'abord un catalogue."); return;
    }
    QDialog options(this); options.setWindowTitle("Enrichir les fiches");
    auto* l=new QVBoxLayout(&options);
    auto* info=new QLabel("Source : Jikan, interface publique de MyAnimeList. "
        "Seuls les champs manquants sont complétés (auteur, titres alternatifs, date, statut, genres, chapitres et score). "
        "Les médias, titres, descriptions, personnages et informations déjà saisis sont conservés. "
        "Aucune couverture commerciale ni synopsis n'est téléchargé.");
    info->setWordWrap(true); l->addWidget(info);
    auto* selection=new QRadioButton("Manga sélectionné");
    auto* tout=new QRadioButton("Tout le catalogue");
    selection->setEnabled(bibliotheque.rechercherParId(idSelection)!=nullptr);
    if(selection->isEnabled()) selection->setChecked(true); else tout->setChecked(true);
    l->addWidget(selection); l->addWidget(tout);
    auto* horsLigne=new QCheckBox("Mode hors ligne (cache uniquement)"); l->addWidget(horsLigne);
    auto* detail=new QLabel("Le cache est consulté en priorité. Si une fiche manque, une requête HTTPS est effectuée, "
                           "sauf en mode hors ligne. L'import complet peut durer plusieurs minutes.");
    detail->setWordWrap(true); l->addWidget(detail);
    auto* boutons=new QDialogButtonBox;
    auto* lancer=boutons->addButton("Lancer l'import",QDialogButtonBox::AcceptRole);
    boutons->addButton("Annuler",QDialogButtonBox::RejectRole);
    l->addWidget(boutons);
    connect(boutons,&QDialogButtonBox::accepted,&options,&QDialog::accept);
    connect(boutons,&QDialogButtonBox::rejected,&options,&QDialog::reject);
    options.resize(550,350);
    lancer->setDefault(true);
    if(options.exec()!=QDialog::Accepted) return;

    bool offline=horsLigne->isChecked();
    auto catalogue=bibliotheque.rechercherParMotCle("");
    std::vector<int> ids;
    for(const auto& m:catalogue) if(tout->isChecked() || m.getId()==idSelection) ids.push_back(m.getId());
    if(ids.empty()) return;
    Bibliotheque proposition=bibliotheque;
    QString dossierCache=fichier+".cache_jikan";
    if(!offline && !QDir().mkpath(dossierCache))
        QMessageBox::warning(this,"Cache","Impossible de créer le cache. Les réponses en ligne pourront être appliquées mais ne seront pas mises en cache.");
    QNetworkAccessManager manager;
    QProgressDialog progression("Préparation…","Annuler",0,int(ids.size()),this);
    progression.setWindowTitle("Enrichissement des fiches");
    progression.setWindowModality(Qt::ApplicationModal);
    progression.setMinimumDuration(0); progression.setAutoClose(false); progression.setAutoReset(false);
    progression.setValue(0); progression.show();
    int traites=0, enrichis=0, champs=0, cache=0, reseau=0, absents=0, discordants=0, cacheEchecs=0;
    bool reseauStop=false;
    QStringList explications;
    for(int id:ids) {
        if(progression.wasCanceled()) break;
        auto* m=proposition.rechercherParId(id); if(!m) continue;
        progression.setLabelText(QString("Fiche %1 / %2 : %3").arg(traites+1).arg(ids.size()).arg(q(m->getTitre())));
        QApplication::processEvents();
        if(progression.wasCanceled()) break;
        DonneesApi d; std::string erreur;
        QString chemin=QDir(dossierCache).filePath(QString::number(id)+".json");
        bool enCache=lireCache(chemin,id,d);
        bool disponible=enCache;
        if(enCache) ++cache;
        else if(!offline && !reseauStop) {
            auto r=requete(manager,id,progression);
            if(progression.wasCanceled()) break;
            if(r.ok && ApiManga::lire(r.corps.toStdString(),id,d,erreur)) {
                disponible=true; ++reseau;
                if(ApiManga::titreCorrespond(*m,d) && !ecrireCache(chemin,d)) ++cacheEchecs;
            } else {
                if(explications.size()<6) explications<<QString("ID %1 : %2").arg(id).arg(r.ok?q(erreur):r.erreur);
                if(r.http==429 || r.http==0 || r.http>=500) reseauStop=true;
            }
            // Temporisation explicite pour respecter le quota du service.
            pauseRequetes(progression);
        }
        if(disponible) {
            if(ApiManga::titreCorrespond(*m,d)) {
                int n=ApiManga::enrichir(*m,d); champs+=n; if(n>0) ++enrichis;
            } else {
                ++discordants;
                if(explications.size()<6) explications<<QString("ID %1 : titre différent, fiche ignorée.").arg(id);
            }
        } else ++absents;
        ++traites;
        progression.setValue(traites);
    }
    bool annule=progression.wasCanceled();
    progression.hide();
    QString bilan=QString("%1 fiche(s) examinée(s) sur %2\n%3 depuis le cache · %4 depuis Internet\n"
        "%5 fiche(s) enrichissable(s), %6 champ(s) manquant(s) complété(s)\n%7 fiche(s) non disponible(s), %8 identité(s) non confirmée(s)")
        .arg(traites).arg(ids.size()).arg(cache).arg(reseau).arg(enrichis).arg(champs).arg(absents).arg(discordants);
    if(annule) bilan+="\nImport interrompu.";
    if(reseauStop) bilan+="\nConnexion ou quota indisponible : seules les fiches du cache restant ont été consultées.";
    if(cacheEchecs>0) bilan+=QString("\n%1 entrée(s) non enregistrée(s) dans le cache.").arg(cacheEchecs);
    if(!explications.empty()) bilan+="\n\n"+explications.join("\n");
    if(enrichis==0) {
        QMessageBox::information(this,"Bilan de l'import",bilan+"\n\nCatalogue inchangé.");
        return;
    }
    if(QMessageBox::question(this,"Appliquer les métadonnées ?",bilan+
        "\n\nEnregistrer ces ajouts dans le catalogue actuel ? Une copie .bak sera créée.",
        QMessageBox::Yes|QMessageBox::No,QMessageBox::No)==QMessageBox::Yes) {
        enregistrer(proposition,idSelection,"Enrichissement API enregistré");
    }
}
