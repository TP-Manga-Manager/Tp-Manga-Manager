#include "InterfaceGraphique.h"
#include <QtWidgets>
#include <QSignalBlocker>
#include <QStatusBar>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QLockFile>
#include <algorithm>

namespace {
QString texte(const std::string& s) { return QString::fromUtf8(s.data(),int(s.size())); }
std::string chaine(const QString& t) { return t.toUtf8().toStdString(); }
int dernier(const ProfilLecture& p,int id) {
    auto it=p.chapitresLus.find(id);
    return it==p.chapitresLus.end()?0:it->second;
}
QString progressionTexte(const GestionProfils& g,const Manga& m) {
    int n=dernier(g.courant(),m.getId());
    auto pourcent=g.progression(m);
    return pourcent?QString("%1 / %2 · %3 %").arg(n).arg(*m.getChapitres()).arg(*pourcent,0,'f',1)
                   :QString("%1 chapitre(s) · total inconnu").arg(n);
}
void cellule(QTableWidget* table,int r,int c,const QString& valeur) {
    table->setItem(r,c,new QTableWidgetItem(valeur));
}
}

void InterfaceGraphique::chargerProfils() {
    gestionProfils=GestionProfils();
    fichierProfils=fichier+".profils.json";
    sourceProfils.clear();
    sourceProfilsExiste=QFileInfo::exists(fichierProfils);
    profilsDisponibles=true;
    if(sourceProfilsExiste) {
        QFile f(fichierProfils);
        std::string erreur;
        if(!f.open(QIODevice::ReadOnly) || f.size()>4*1024*1024) profilsDisponibles=false;
        else {
            sourceProfils=f.readAll();
            profilsDisponibles=f.error()==QFileDevice::NoError &&
                gestionProfils.charger(sourceProfils.toStdString(),erreur);
        }
        if(!profilsDisponibles) QMessageBox::warning(this,"Profils",
            "Le fichier de profils est illisible. Il est conservé sans modification. "
            "Le catalogue reste disponible.\n"+texte(erreur));
    }
    actualiserLecture();
}

bool InterfaceGraphique::sauverProfils(const GestionProfils& proposition) {
    if(!profilsDisponibles || fichierProfils.isEmpty()) return false;
    // Ne pas écraser les données modifiées par une autre instance.
    QLockFile verrou(fichierProfils+".lock");
    if(!verrou.tryLock(200)) {
        QMessageBox::warning(this,"Profils","Le fichier est utilisé par une autre instance.");
        return false;
    }
    bool existe=QFileInfo::exists(fichierProfils);
    QFile actuel(fichierProfils);
    if(existe!=sourceProfilsExiste ||
       (existe && (!actuel.open(QIODevice::ReadOnly) || actuel.readAll()!=sourceProfils))) {
        QMessageBox::warning(this,"Profils","Le fichier a changé. Rouvrez le catalogue avant d'enregistrer.");
        return false;
    }
    actuel.close();
    auto contenu=QByteArray::fromStdString(proposition.serialiser());
    QSaveFile f(fichierProfils);
    f.setDirectWriteFallback(false);
    if(!f.open(QIODevice::WriteOnly) || f.write(contenu)!=contenu.size() || !f.commit()) {
        QMessageBox::warning(this,"Profils","Écriture impossible. Les données précédentes sont conservées.");
        return false;
    }
    gestionProfils=proposition;
    sourceProfils=contenu;
    sourceProfilsExiste=true;
    actualiserLecture();
    return true;
}

void InterfaceGraphique::actualiserLecture() {
    if(!boutonFavori || !boutonLecture || !etiquetteProfil) return;
    const auto* m=bibliotheque.rechercherParId(idSelection);
    bool ok=profilsDisponibles && m;
    etiquetteProfil->setText(profilsDisponibles ? "Profil : "+texte(gestionProfils.courant().nom) : QString("Profils indisponibles"));
    boutonFavori->setEnabled(ok);
    boutonLecture->setEnabled(ok);
    boutonFavori->setText(ok && gestionProfils.courant().favoris.count(m->getId()) ? "★ Favori" : "☆ Favori");
    boutonLecture->setText(ok ? progressionTexte(gestionProfils,*m) : QString("Suivi de lecture"));
    boutonLecture->setToolTip("Modifier le dernier chapitre lu");
}

void InterfaceGraphique::basculerFavori() {
    if(!profilsDisponibles || !bibliotheque.rechercherParId(idSelection)) return;
    GestionProfils copie=gestionProfils;
    auto& favoris=copie.courant().favoris;
    if(favoris.count(idSelection)) favoris.erase(idSelection);
    else favoris.insert(idSelection);
    if(sauverProfils(copie)) statusBar()->showMessage("Favoris enregistrés.",3000);
}

void InterfaceGraphique::saisirLecture() {
    const auto* m=bibliotheque.rechercherParId(idSelection);
    if(!profilsDisponibles || !m) return;
    int maximum=m->getChapitres()?qBound(0,*m->getChapitres(),1000000):1000000;
    int actuel=qBound(0,dernier(gestionProfils.courant(),idSelection),maximum);
    bool ok=false;
    int n=QInputDialog::getInt(this,"Suivi de lecture",
        "Dernier chapitre lu (0 = non commencé) :",
        actuel,0,maximum,1,&ok);
    if(!ok) return;
    GestionProfils copie=gestionProfils;
    if(copie.suivre(*m,n) && sauverProfils(copie)) statusBar()->showMessage("Progression enregistrée.",3000);
}

void InterfaceGraphique::espaceLecture() {
    if(!profilsDisponibles) {
        QMessageBox::information(this,"Mon espace","Ouvrez un catalogue avec un fichier de profils valide.");
        return;
    }
    QDialog d(this); d.setWindowTitle("Mon espace de lecture");
    d.resize(700,520);
    auto* l=new QVBoxLayout(&d);
    auto* haut=new QHBoxLayout;
    haut->addWidget(new QLabel("Profil"));
    auto* profil=new QComboBox; haut->addWidget(profil,1);
    auto* nouveau=new QPushButton("Nouveau profil"); haut->addWidget(nouveau);
    l->addLayout(haut);
    auto* pref=new QLineEdit;
    pref->setPlaceholderText("Ex. Aventure, Action, Mystere");
    auto* prefL=new QHBoxLayout;
    prefL->addWidget(new QLabel("Genres préférés"));
    prefL->addWidget(pref,1);
    auto* sauver=new QPushButton("Enregistrer"); prefL->addWidget(sauver);
    l->addLayout(prefL);
    auto* choix=new QComboBox;
    choix->addItems({"Mes favoris","Mon suivi","Recommandations"});
    l->addWidget(choix);
    auto* explication=new QLabel; explication->setWordWrap(true); l->addWidget(explication);
    auto* liste=new QTableWidget(0,4);
    liste->setHorizontalHeaderLabels({"ID","Manga","Score","Suivi / raison"});
    liste->verticalHeader()->hide();
    liste->setSelectionBehavior(QAbstractItemView::SelectRows);
    liste->setSelectionMode(QAbstractItemView::SingleSelection);
    liste->setEditTriggers(QAbstractItemView::NoEditTriggers);
    liste->setAlternatingRowColors(true);
    liste->horizontalHeader()->setSectionResizeMode(0,QHeaderView::ResizeToContents);
    liste->horizontalHeader()->setSectionResizeMode(1,QHeaderView::Stretch);
    liste->horizontalHeader()->setSectionResizeMode(2,QHeaderView::ResizeToContents);
    liste->horizontalHeader()->setSectionResizeMode(3,QHeaderView::ResizeToContents);
    l->addWidget(liste,1);
    auto* bas=new QHBoxLayout;
    auto* ouvrir=new QPushButton("Ouvrir la fiche"); bas->addWidget(ouvrir);
    bas->addStretch();
    auto* fermer=new QPushButton("Fermer"); bas->addWidget(fermer);
    l->addLayout(bas);
    int ouvrirId=-1;
    auto actualiserListe=[&]{
        liste->setRowCount(0);
        auto catalogue=bibliotheque.rechercherParMotCle("");
        auto ajouterLigne=[&](const Manga& m,const QString& raison) {
            int r=liste->rowCount(); liste->insertRow(r);
            cellule(liste,r,0,QString::number(m.getId()));
            cellule(liste,r,1,texte(m.getTitre()));
            cellule(liste,r,2,m.getScore()?QString::number(*m.getScore()):QString("Inconnu"));
            cellule(liste,r,3,raison);
        };
        if(choix->currentIndex()==2) {
            explication->setText("Suggestions selon les genres préférés, les favoris et les scores. "
                                 "Les mangas favoris et entièrement lus sont exclus.");
            for(const auto& rec:gestionProfils.recommander(catalogue)) {
                const auto* m=bibliotheque.rechercherParId(rec.id);
                if(m) ajouterLigne(*m,rec.genresCommuns?
                    QString("%1 genre(s) commun(s)").arg(rec.genresCommuns):QString("Score du catalogue"));
            }
        } else {
            explication->setText(choix->currentIndex()==0?"Retrouvez les mangas marqués comme favoris.":"Les chapitres lus et le pourcentage sont enregistrés par profil.");
            for(const auto& m:catalogue) {
                if(choix->currentIndex()==0 && !gestionProfils.courant().favoris.count(m.getId())) continue;
                if(choix->currentIndex()==1 && !gestionProfils.courant().chapitresLus.count(m.getId())) continue;
                ajouterLigne(m,progressionTexte(gestionProfils,m));
            }
        }
        if(liste->rowCount()) liste->selectRow(0);
        else explication->setText(explication->text()+" Aucun manga dans cette liste.");
        ouvrir->setEnabled(liste->rowCount()>0);
    };
    auto rafraichirProfil=[&]{
        const QSignalBlocker bloc(profil);
        profil->clear();
        for(const auto& p:gestionProfils.profils) profil->addItem(texte(p.nom));
        profil->setCurrentIndex(static_cast<int>(gestionProfils.actif));
        QStringList genres;
        for(const auto& g:gestionProfils.courant().genres) genres<<texte(g);
        pref->setText(genres.join(", "));
        actualiserListe();
    };
    connect(profil,&QComboBox::currentIndexChanged,&d,[&](int i){
        if(i<0 || static_cast<size_t>(i)>=gestionProfils.profils.size()) return;
        GestionProfils copie=gestionProfils; copie.actif=static_cast<size_t>(i);
        sauverProfils(copie); rafraichirProfil();
    });
    connect(nouveau,&QPushButton::clicked,&d,[&]{
        bool ok=false;
        auto nom=QInputDialog::getText(&d,"Nouveau profil","Nom du profil :",QLineEdit::Normal,{},&ok).trimmed();
        if(!ok) return;
        GestionProfils copie=gestionProfils;
        for(const auto& p:copie.profils) if(texte(p.nom).compare(nom,Qt::CaseInsensitive)==0) {
            QMessageBox::warning(&d,"Profil","Ce nom est déjà utilisé."); return;
        }
        if(!copie.ajouter(chaine(nom))) { QMessageBox::warning(&d,"Profil","Nom vide, trop long ou déjà utilisé."); return; }
        if(sauverProfils(copie)) rafraichirProfil();
    });
    connect(sauver,&QPushButton::clicked,&d,[&]{
        GestionProfils copie=gestionProfils; copie.courant().genres.clear();
        for(const auto& v:pref->text().split(',')) if(!v.trimmed().isEmpty()) copie.courant().genres.push_back(chaine(v.trimmed()));
        if(sauverProfils(copie)) { rafraichirProfil(); QMessageBox::information(&d,"Préférences","Genres enregistrés."); }
    });
    connect(choix,&QComboBox::currentIndexChanged,&d,[&]{ actualiserListe(); });
    auto ouvrirSelection=[&]{
        int r=liste->currentRow();
        if(r>=0 && liste->item(r,0)) { ouvrirId=liste->item(r,0)->text().toInt(); d.accept(); }
    };
    connect(ouvrir,&QPushButton::clicked,&d,ouvrirSelection);
    connect(liste,&QTableWidget::cellDoubleClicked,&d,[&](int,int){ouvrirSelection();});
    connect(fermer,&QPushButton::clicked,&d,&QDialog::reject);
    rafraichirProfil(); d.exec();
    if(ouvrirId>0) {
        // Repasser au catalogue sans filtre pour ouvrir le manga choisi.
        top5=false; modePersonnages=false; page=0;
        filtre->setChecked(false); idSelection=ouvrirId;
        recherche->setText(QString::number(ouvrirId));
        actualiser(); onglets->setCurrentIndex(0);
    }
}
