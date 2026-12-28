#include "InterfaceGraphique.h"
#include "MediaService.h"
#include <QtWidgets>
#include <QImageReader>
#include <QUuid>
#include <QDesktopServices>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QSaveFile>
#include <QSet>
#include <QStandardPaths>
#include <QTimer>
#include <QGuiApplication>
#include <QScreen>
#include <QPainter>
#include <QPainterPath>
#include <QThread>
#include <QElapsedTimer>
#include <QLinearGradient>
#include <QAudioOutput>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QVideoSink>
#include <QVideoFrame>
#include <QUrl>
#include <QSettings>
#include <QSignalBlocker>
#include <QResizeEvent>
#include <algorithm>
#include <map>
#include <filesystem>
#include <limits>
#include <cmath>

namespace {
QString q(const std::string& s) { return QString::fromUtf8(s.data(), int(s.size())); }
std::string s(const QString& x) { return x.toUtf8().toStdString(); }
QString connu(const std::string& x) { return x.empty() ? QString("Non renseigné") : q(x); }
QString joindre(const std::vector<std::string>& liste) {
    QStringList l;
    for (const auto& x : liste) l << q(x);
    return l.join(", ");
}
std::vector<std::string> separer(const QString& texte) {
    std::vector<std::string> v;
    for (const auto& x : texte.split(',')) if (!x.trimmed().isEmpty()) v.push_back(s(x.trimmed()));
    return v;
}
template<class T> QString nombre(const std::optional<T>& valeur) {
    if (!valeur) return "Non documenté";
    return QString::number(*valeur);
}
// Visuel typographique original : ne prétend pas représenter un visage.
QPixmap avatarPersonnage(const std::string& nom, const QSize& taille) {
    QPixmap image(taille); image.fill(Qt::transparent);
    QPainter p(&image); p.setRenderHint(QPainter::Antialiasing);
    const auto lettres=q(nom).simplified().split(' ',Qt::SkipEmptyParts);
    QString initiales;
    if(!lettres.isEmpty()) initiales=lettres.first().left(1);
    if(lettres.size()>1) initiales+=lettres.last().left(1);
    if(initiales.isEmpty()) initiales="?";
    const int teinte=int(qHash(q(nom))%360);
    QLinearGradient fond(0,0,taille.width(),taille.height());
    fond.setColorAt(0,QColor::fromHsl(teinte,110,100));
    fond.setColorAt(1,QColor::fromHsl((teinte+42)%360,90,55));
    p.setPen(Qt::NoPen); p.setBrush(fond);
    p.drawRoundedRect(QRect(1,1,taille.width()-2,taille.height()-2),12,12);
    QFont police; police.setBold(true); police.setPixelSize(qMax(18,taille.width()/3));
    p.setFont(police);p.setPen(Qt::white);
    p.drawText(QRect(0,0,taille.width(),taille.height()*3/4),Qt::AlignCenter,initiales.toUpper());
    police.setBold(false);police.setPixelSize(qMax(10,taille.width()/10));
    p.setFont(police);p.drawText(QRect(0,taille.height()*3/4,taille.width(),taille.height()/4),Qt::AlignCenter,"INITIALES");
    return image;
}
QString reperePersonnage(const QString& catalogue,int manga,const Personnage& personnage) {
    QFile f(QDir(QFileInfo(catalogue).absolutePath()).filePath("assets/sources_personnages.json"));
    if(!f.open(QIODevice::ReadOnly)) return {};
    const auto obj=QJsonDocument::fromJson(f.readAll()).object()
        .value(QString("%1_%2").arg(manga).arg(personnage.getId())).toObject();
    if(obj.value("nom").toString()!=q(personnage.getNom())) return {};
    const auto a=obj.value("age"), h=obj.value("taille_cm");
    if(a.isDouble() && (!personnage.getAge() || a.toInt()!=*personnage.getAge())) return {};
    if(h.isDouble() && (!personnage.getTaille() || std::abs(h.toDouble()-*personnage.getTaille())>0.001)) return {};
    return obj.value("repere").toString();
}
QLabel* texte(const QString& valeur = {}) {
    auto* l = new QLabel(valeur); l->setWordWrap(true); l->setTextFormat(Qt::PlainText); return l;
}
QPushButton* bouton(const QString& t, QLayout* layout = nullptr) {
    auto* b = new QPushButton(t);
    if (layout) layout->addWidget(b);
    return b;
}
void cellule(QTableWidget* t, int row, int col, const QString& valeur) {
    auto* item = new QTableWidgetItem(valeur);
    t->setItem(row, col, item);
}
void initialiserTable(QTableWidget* t, const QStringList& cols) {
    t->setColumnCount(cols.size()); t->setHorizontalHeaderLabels(cols);
    t->verticalHeader()->hide();
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::SingleSelection);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setAlternatingRowColors(true);
    t->horizontalHeader()->setStretchLastSection(true);
}
QString cheminMedia(const std::string& chemin, TypeMedia type) {
    std::filesystem::path resultat;
    if (!MediaService::verifier(chemin, type, resultat)) return {};
    return q(resultat.u8string());
}
// Sources fournies par le répertoire HTML de l'équipe; aucune image inventée.
QStringList sourcesAffiche(const QString& catalogue,int id) {
    QFile f(QDir(QFileInfo(catalogue).absolutePath()).filePath("assets/sources_affiches.json"));
    if(!f.open(QIODevice::ReadOnly)) return {};
    const auto objet=QJsonDocument::fromJson(f.readAll()).object();
    QStringList urls;
    for(const auto& source:objet.value(QString::number(id)).toObject().value("urls").toArray()) {
        const QUrl url(source.toString());
        if(url.isValid() && url.scheme()=="https" && !url.host().isEmpty()) urls<<url.toString();
    }
    return urls;
}

QPixmap recadrer(const QPixmap& image, const QSize& taille) {
    if(image.isNull()||taille.width()<1||taille.height()<1) return {};
    auto p=image.scaled(taille,Qt::KeepAspectRatioByExpanding,Qt::SmoothTransformation);
    return p.copy((p.width()-taille.width())/2,(p.height()-taille.height())/2,taille.width(),taille.height());
}
class HeroFrame final : public QFrame {
public:
    using QFrame::QFrame;
    void artwork(const QPixmap& image, bool panorama=false) { visuel=image; large=panorama; update(); }
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this); p.setRenderHint(QPainter::Antialiasing);
        const QRectF r=rect().adjusted(1,1,-1,-1);
        QPainterPath clip; clip.addRoundedRect(r,12,12); p.setClipPath(clip);
        p.fillRect(r,QColor("#10152b"));
        if(!visuel.isNull()) {
            // L'affiche réelle donne les couleurs du fond. Aucun personnage de substitution.
            if(large) {
                p.drawPixmap(rect(),recadrer(visuel,size()));
            } else {
                const auto fond=recadrer(visuel,size());
                const auto flou=fond.scaled(48,18,Qt::IgnoreAspectRatio,Qt::SmoothTransformation)
                                    .scaled(size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
                p.drawPixmap(rect(),flou);
                p.fillRect(r,QColor(11,14,32,95));

            }
        }
        QLinearGradient fade(0,0,width(),0);
        fade.setColorAt(0,QColor(10,13,30,252));
        fade.setColorAt(.28,QColor(11,14,32,242));
        fade.setColorAt(.45,QColor(12,14,32,220));
        fade.setColorAt(.62,QColor(12,14,32,80));
        fade.setColorAt(.82,QColor(12,14,32,5));
        fade.setColorAt(1,QColor(11,14,30,5)); p.fillRect(r,fade);
        QLinearGradient bas(0,0,0,height());
        bas.setColorAt(0,QColor(11,13,30,15));bas.setColorAt(.78,QColor(11,13,30,0));bas.setColorAt(1,QColor(11,13,30,100));p.fillRect(r,bas);
        // Motif fleuri discret, dessiné par le programme et placé derrière la couverture.
        const auto fleur=[&](qreal x,qreal y,qreal rayon) {
            p.save();p.translate(x,y);p.setPen(Qt::NoPen);
            p.setBrush(QColor(236,159,202,45));
            for(int petale=0;petale<5;++petale){
                p.drawEllipse(QRectF(-rayon*.40,-rayon,rayon*.80,rayon*.96));p.rotate(72);
            }
            p.setBrush(QColor(247,220,177,72));
            p.drawEllipse(QPointF(0,0),rayon*.23,rayon*.23);p.restore();
        };
        fleur(width()-36,30,21);fleur(width()-68,63,13);
        fleur(width()-28,height()-34,16);
        if(!visuel.isNull() && !large) {
            const int marge=16;
            const int zoneLargeur=qMax(1,width()/2-2*marge);
            const QPixmap livre=visuel.scaled(zoneLargeur,qMax(1,height()-2*marge),Qt::KeepAspectRatio,Qt::SmoothTransformation);
            const QRect couverture(width()*3/4-livre.width()/2,(height()-livre.height())/2,livre.width(),livre.height());
            p.fillRect(couverture.adjusted(-3,-3,3,3),QColor(8,11,23,190));
            p.drawPixmap(couverture,livre);
            p.setPen(QPen(QColor("#9d82d9"),1)); p.setBrush(Qt::NoBrush);
            p.drawRect(couverture.adjusted(-1,-1,1,1));
        }
        p.fillRect(QRect(16,26,3,qMax(30,height()-52)),QColor("#c695dc"));
        p.setClipping(false); p.setPen(QPen(QColor("#665076"),1)); p.setBrush(Qt::NoBrush);p.drawRoundedRect(r,12,12);
    }
private: QPixmap visuel; bool large=false;
};

class GalerieDelegate final : public QStyledItemDelegate {
public:
    explicit GalerieDelegate(QListWidget* parent) : QStyledItemDelegate(parent), liste(parent) {}
    QSize sizeHint(const QStyleOptionViewItem&,const QModelIndex&) const override {return liste->gridSize()-QSize(8,8);}
    void paint(QPainter* p,const QStyleOptionViewItem& opt,const QModelIndex& index) const override {
        p->save(); p->setRenderHint(QPainter::Antialiasing);
        const QRect r=opt.rect.adjusted(2,2,-3,-3);
        QPainterPath clip;clip.addRoundedRect(QRectF(r),10,10);p->setClipPath(clip);
        p->fillRect(r,QColor("#181c30"));
        const QRect visuel(r.left(),r.top(),r.width(),qMax(1,r.height()-53));
        const auto icon=qvariant_cast<QIcon>(index.data(Qt::DecorationRole));
        auto image=icon.pixmap(QSize(480,480),QIcon::Normal,QIcon::Off);
        if(!image.isNull()) {
            const auto fond=recadrer(image,visuel.size()).scaled(14,18,Qt::IgnoreAspectRatio,Qt::SmoothTransformation)
                            .scaled(visuel.size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
            p->drawPixmap(visuel,fond);
            p->fillRect(visuel,QColor(10,14,29,135));
            const auto affiche=image.scaled(visuel.size(),Qt::KeepAspectRatio,Qt::SmoothTransformation);
            p->drawPixmap(visuel.left()+(visuel.width()-affiche.width())/2,
                          visuel.top()+(visuel.height()-affiche.height())/2,affiche);
        } else {
            QLinearGradient fond(visuel.topLeft(),visuel.bottomRight());
            fond.setColorAt(0,QColor("#232641"));fond.setColorAt(1,QColor("#131729"));
            p->fillRect(visuel,fond);
            auto font=opt.font;font.setPixelSize(13);p->setFont(font);p->setPen(QColor("#c0b8d3"));
            p->drawText(visuel.adjusted(12,10,-12,-10),Qt::AlignCenter|Qt::TextWordWrap,"Couverture à compléter");
        }
        QRect titre=r.adjusted(9,r.height()-51,-8,-20);
        auto font=opt.font;font.setPixelSize(r.width()>170?15:13);font.setBold(true);p->setFont(font);p->setPen(Qt::white);
        p->drawText(titre,Qt::AlignVCenter|Qt::AlignLeft|Qt::TextWordWrap,index.data(Qt::UserRole+1).toString());
        font.setBold(false);font.setPixelSize(11);p->setFont(font);p->setPen(QColor("#d8c4ff"));
        p->drawText(r.adjusted(9,r.height()-21,-9,-3),Qt::AlignVCenter|Qt::AlignLeft,index.data(Qt::UserRole+2).toString());
        p->setClipping(false);const bool choisi=opt.state&QStyle::State_Selected;
        p->setBrush(Qt::NoBrush);p->setPen(QPen(choisi?QColor("#c7a1ff"):QColor("#454967"),choisi?3:1));p->drawRoundedRect(QRectF(r),10,10);
        p->restore();
    }
private: QListWidget* liste;
};
QSettings preferences() {
    return QSettings(QSettings::IniFormat, QSettings::UserScope, "TP Manga Manager", "Manga Manager V4");
}
bool confirmer(QWidget* w, const QString& t) {
    return QMessageBox::question(w, "Confirmer", t, QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes;
}
}

InterfaceGraphique::InterfaceGraphique(QWidget* parent) : QMainWindow(parent) {
    construire();
    const QRect disponible = QGuiApplication::primaryScreen()->availableGeometry();
    resize(qMin(1360, disponible.width()-30), qMin(850, disponible.height()-50));
    setMinimumSize(840, 530);
    setWindowTitle("Manga Manager • Catalogue");
}

void InterfaceGraphique::construire() {
    // Navigation fixe, deplacable en haut, bas, gauche ou droite.
    navigation = new QToolBar("Navigation", this);
    navigation->setObjectName("navigation");
    navigation->setMovable(false);
    navigation->setToolButtonStyle(Qt::ToolButtonTextOnly);
    navigation->setAllowedAreas(Qt::AllToolBarAreas);
    addToolBar(Qt::TopToolBarArea, navigation);
    auto* logo = new QLabel("Manga Manager"); logo->setObjectName("brand");
    navigation->addWidget(logo); navigation->addSeparator();
    auto* catalogue = navigation->addAction("Catalogue"); catalogue->setObjectName("navCatalogue");
    auto* classement = navigation->addAction("Top 5"); classement->setObjectName("navTop5");
    auto* recherchePerso = navigation->addAction("Personnages"); recherchePerso->setObjectName("navPersonnages");
    navigation->addSeparator();
    auto* stats = navigation->addAction("Statistiques");
    auto* espace = navigation->addAction("Favoris / espace");
    auto* importer = navigation->addAction("Enrichir les fiches");
    auto* ouvrir = navigation->addAction("Ouvrir JSON");
    auto* disposition = navigation->addAction("Disposition");
    pleinEcran = navigation->addAction("Plein écran");
    pleinEcran->setCheckable(true);
    pleinEcran->setShortcut(QKeySequence(Qt::Key_F11));
    auto* quitter = navigation->addAction("Quitter");
    quitter->setShortcut(QKeySequence("Ctrl+Q"));
    auto* choixNavigation = new QActionGroup(navigation);
    choixNavigation->setExclusive(true);
    for(auto* action : {catalogue,classement,recherchePerso}) {
        action->setCheckable(true); choixNavigation->addAction(action);
    }
    catalogue->setChecked(true);
    auto* menuOutils=new QMenu(navigation);
    navigation->removeAction(stats); menuOutils->addAction(stats);
    navigation->removeAction(importer); menuOutils->addAction(importer);
    navigation->removeAction(ouvrir); menuOutils->addAction(ouvrir);
    navigation->removeAction(disposition); menuOutils->addAction(disposition);
    navigation->removeAction(pleinEcran); menuOutils->addAction(pleinEcran); this->addAction(pleinEcran);
    navigation->removeAction(quitter); menuOutils->addAction(quitter); this->addAction(quitter);
    auto* outil=new QToolButton(navigation); outil->setText("Outils ▾");
    outil->setPopupMode(QToolButton::InstantPopup); outil->setMenu(menuOutils);
    navigation->addWidget(outil);
    auto* espaceNav=new QWidget; espaceNav->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred);navigation->addWidget(espaceNav);


    auto* central = new QWidget;
    defilement = new QScrollArea;
    defilement->setWidgetResizable(true);
    defilement->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    defilement->setWidget(central);
    setCentralWidget(defilement);
    auto* racine = new QVBoxLayout(central);
    racine->setContentsMargins(16,6,16,14);
    racine->setSpacing(6);
    auto* haut = new QHBoxLayout;
    titrePage = texte("Parcourir les mangas"); titrePage->setObjectName("secondary");
    compteur = texte(); compteur->setObjectName("secondary");
    haut->addStretch(); haut->addWidget(compteur);

    etiquetteProfil = texte("Profil : Lecteur");
    etiquetteProfil->setObjectName("secondary");
    haut->addWidget(etiquetteProfil);
    auto* theme = new QPushButton("Thème");
    theme->setCheckable(true);
    theme->setChecked(preferences().value("themeSombre",true).toBool());
    theme->setToolTip("Basculer entre les modes clair et sombre");
    haut->addWidget(theme);
    auto* ambiance = new QPushButton("Ambiance");
    haut->addWidget(ambiance);
    connect(theme,&QPushButton::toggled,this,&InterfaceGraphique::appliquerTheme);

    auto* filtres = new QHBoxLayout;
    recherche = new QLineEdit;
    recherche->setPlaceholderText("Rechercher un titre ou un ID...");
    recherche->setClearButtonEnabled(true);
    recherche->setMinimumWidth(210); recherche->setMaximumWidth(350);
    recherche->setPlaceholderText("Rechercher un manga, un personnage…");
    navigation->addWidget(recherche);
    tri = new QComboBox;
    tri->addItems({"Titre A–Z", "Score décroissant", "Chapitres décroissants", "Identifiant", "Score puis titre", "Sélection"});
    tri->setCurrentIndex(5);
    filtres->addWidget(tri, 1);
    genre = new QComboBox;
    genre->addItem("Tous les genres");
    filtres->addWidget(genre,1);
    filtre = new QCheckBox("Score min.");
    scoreMinimum = new QDoubleSpinBox; scoreMinimum->setRange(0,10); scoreMinimum->setDecimals(2);
    scoreMinimum->setValue(8); scoreMinimum->setEnabled(false);
    filtres->addWidget(filtre); filtres->addWidget(scoreMinimum);

    banniere = new HeroFrame; banniere->setObjectName("hero");
    auto* heroLayout = new QHBoxLayout(banniere);
    heroLayout->setContentsMargins(26,20,24,18); heroLayout->setSpacing(8);
    auto* introduction = new QVBoxLayout;
    introduction->setSpacing(8);
    heroTitre = texte("Découvrez votre catalogue"); heroTitre->setObjectName("heroTitle");
    heroMeta = texte(); heroMeta->setObjectName("heroMeta");
    heroResume = texte(); heroResume->setObjectName("heroDescription");
    heroResume->setMaximumHeight(100);
    heroResume->setTextInteractionFlags(Qt::TextSelectableByMouse);
    introduction->addWidget(heroTitre); introduction->addWidget(heroMeta);
    introduction->addWidget(heroResume); introduction->addStretch();
    auto* heroActions = new QHBoxLayout;
    auto* bandeAnnonce = bouton("▶  Vidéo de présentation",heroActions); bandeAnnonce->setObjectName("primary");
    auto* ficheComplete = bouton("Fiche complète",heroActions);
    sourceAffiche = bouton("Références de la couverture ↗",heroActions);
    sourceAffiche->setEnabled(false);
    connect(sourceAffiche,&QPushButton::clicked,this,[this]{
        const auto urls=sourcesAffiche(fichier,idSelection);
        if(urls.isEmpty()) return;
        if(urls.size()==1) { QDesktopServices::openUrl(QUrl(urls.first())); return; }
        QMenu menu(this);
        for(const auto& adresse:urls) {
            auto* action=menu.addAction(QUrl(adresse).host());
            connect(action,&QAction::triggered,this,[adresse]{QDesktopServices::openUrl(QUrl(adresse));});
        }
        menu.exec(sourceAffiche->mapToGlobal(QPoint(0,sourceAffiche->height())));
    });
    heroActions->addStretch(); introduction->addLayout(heroActions);
    heroLayout->addLayout(introduction,6);
    heroLayout->addStretch(6);
    banniere->setFixedHeight(277);
    racine->addWidget(banniere);



    auto* sectionCatalogue = titrePage; sectionCatalogue->setText("Catalogue");
    sectionCatalogue->setObjectName("heading");
    auto* ligneCatalogue=new QHBoxLayout;
    ligneCatalogue->addWidget(sectionCatalogue);ligneCatalogue->addStretch();
    ligneCatalogue->addLayout(filtres);
    racine->addLayout(ligneCatalogue);
    auto* actions = new QHBoxLayout;
    auto* ajouter = bouton("+ Ajouter un manga", actions); ajouter->setObjectName("primary");
    modifier = bouton("Modifier", actions);
    supprimer = bouton("Supprimer", actions);
    auto* importAffiches = bouton("Importer les couvertures",actions);
    actions->addStretch();
    auto* modeGalerie = bouton("Galerie",actions);
    modeGalerie->setCheckable(true);


    auto* liste = new QWidget;
    auto* listeLayout = new QVBoxLayout(liste); listeLayout->setContentsMargins(0,0,0,0);
    table = new QTableWidget;
    initialiserTable(table, {"ID", "Titre", "Chapitres", "Score"});
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    table->horizontalHeader()->setStretchLastSection(false);
    table->setColumnWidth(0,65); table->setColumnWidth(2,75); table->setColumnWidth(3,65);
    vuesCatalogue = new QStackedWidget;
    vuesCatalogue->addWidget(table);
    galerie = new QListWidget;
    galerie->setViewMode(QListView::IconMode);
    galerie->setResizeMode(QListView::Adjust);
    galerie->setMovement(QListView::Static);
    galerie->setWrapping(false);
    galerie->setWordWrap(true);
    galerie->setIconSize(QSize(480,480));
    galerie->setItemDelegate(new GalerieDelegate(galerie));
    galerie->setGridSize(QSize(198,253));
    galerie->setFlow(QListView::LeftToRight);
    galerie->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    galerie->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    galerie->setSpacing(2);
    vuesCatalogue->setFixedHeight(270);
    galerie->setSelectionMode(QAbstractItemView::SingleSelection);
    vuesCatalogue->addWidget(galerie);
    listeLayout->addWidget(vuesCatalogue);
    connect(modeGalerie,&QPushButton::toggled,this,[this,modeGalerie](bool actif){
        vuesCatalogue->setCurrentIndex(actif?1:0);
        modeGalerie->setText(actif?"Liste":"Galerie");
        auto pref=preferences(); pref.setValue("galerieV4",actif);
    });
    modeGalerie->setChecked(preferences().value("galerieV4",true).toBool());
    auto* pagination = new QHBoxLayout;
    precedent = bouton("Précédent", pagination);
    indicateurPage = texte(); pagination->addWidget(indicateurPage,1,Qt::AlignCenter);
    suivant = bouton("Suivant", pagination);
    listeLayout->addLayout(pagination);
    racine->addWidget(liste);
    auto* titrePersonnages = texte("Personnages principaux");
    titrePersonnages->setObjectName("heading"); racine->addWidget(titrePersonnages);
    auto* defilementPersos = new QScrollArea;
    defilementPersos->setWidgetResizable(true);
    defilementPersos->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    defilementPersos->setFixedHeight(120);
    auto* cadrePersos = new QWidget;
    cartesPersonnages = new QHBoxLayout(cadrePersos);
    cartesPersonnages->setContentsMargins(0,2,0,2); cartesPersonnages->setSpacing(10);
    defilementPersos->setWidget(cadrePersos);
    racine->addWidget(defilementPersos);
    racine->addLayout(actions);
    racine->addLayout(haut);


    auto* fiche = new QWidget; fiche->setObjectName("detail");
    auto* ficheLayout = new QVBoxLayout(fiche);
    titreFiche = texte("Sélectionnez un manga"); titreFiche->setObjectName("ficheTitre");
    ficheLayout->addWidget(titreFiche);
    auto* lectureActions = new QHBoxLayout;
    boutonFavori = bouton("☆ Favori", lectureActions);
    boutonLecture = bouton("Suivi : 0 chapitre", lectureActions);
    lectureActions->setSpacing(6);
    ficheLayout->addLayout(lectureActions);
    onglets = new QTabWidget;
    ficheLayout->addWidget(onglets);
    auto* infos = new QWidget;
    auto* infosLayout = new QVBoxLayout(infos);
    couverture = texte("Pas de couverture disponible");
    couverture->setObjectName("cover"); couverture->setAlignment(Qt::AlignCenter);
    // Fiche : couverture proportionnée à gauche, données et synopsis à droite.
    auto* ficheContenu = new QHBoxLayout;
    couverture->setFixedWidth(220);
    couverture->setMinimumHeight(300);
    couverture->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Expanding);
    ficheContenu->addWidget(couverture);
    auto* coverActions = new QHBoxLayout;
    auto* coverPrev = bouton("‹ Manga précédent", coverActions);
    auto* coverNext = bouton("Manga suivant ›", coverActions);
    infosLayout->addLayout(coverActions);
    auto* zoneResume = new QScrollArea; zoneResume->setWidgetResizable(true);
    resume = texte(); resume->setAlignment(Qt::AlignTop); resume->setMargin(8);
    zoneResume->setWidget(resume); ficheContenu->addWidget(zoneResume,1);
    infosLayout->insertLayout(0,ficheContenu,1);
    onglets->addTab(infos,"Fiche");

    auto* pagePerso = new QWidget;
    auto* pLayout = new QVBoxLayout(pagePerso);
    personnages = new QTableWidget;
    initialiserTable(personnages,{"ID","Nom","Rôle"});
    personnages->horizontalHeader()->setSectionResizeMode(1,QHeaderView::Stretch);
    personnages->setColumnWidth(0,50);
    pLayout->addWidget(personnages,1);
    auto* pActions = new QHBoxLayout;
    auto* pAjouter = bouton("Ajouter",pActions);
    auto* pModifier = bouton("Modifier",pActions);
    auto* pSupprimer = bouton("Supprimer",pActions);
    pLayout->addLayout(pActions);
    auto* pScroll = new QScrollArea; pScroll->setWidgetResizable(true);
    auto* pDetail = new QWidget;
    auto* pDetailLayout = new QHBoxLayout(pDetail);
    portrait = texte(); portrait->setAlignment(Qt::AlignCenter); portrait->setFixedWidth(126);
    detailsPersonnage = texte("Sélectionnez un personnage."); detailsPersonnage->setAlignment(Qt::AlignTop);
    pDetailLayout->addWidget(portrait); pDetailLayout->addWidget(detailsPersonnage,1);
    pScroll->setWidget(pDetail); pLayout->addWidget(pScroll,1);
    onglets->addTab(pagePerso,"Personnages");

    auto* media = new QWidget;
    auto* mLayout = new QVBoxLayout(media);
    video = new QVideoWidget;
    video->setMinimumHeight(300); video->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    mLayout->addWidget(video,1);
    etatVideo = texte("Vidéo de présentation : sélectionnez un manga."); mLayout->addWidget(etatVideo);
    auto* vActions = new QHBoxLayout;
    auto* vPlay = bouton("▶  Lire la vidéo",vActions); vPlay->setObjectName("primary");
    auto* vPause = bouton("Pause",vActions);
    auto* vStop = bouton("Arrêter",vActions);
    auto* vExterne = bouton("Ouvrir le MP4",vActions);
    mLayout->addLayout(vActions);
    auto* progressionVideo = new QSlider(Qt::Horizontal);
    progressionVideo->setObjectName("videoProgress");
    progressionVideo->setRange(0,1000); progressionVideo->setValue(0); progressionVideo->setEnabled(false);
    mLayout->addWidget(progressionVideo);
    auto* dureeVideo=texte("00:00 / 00:00");dureeVideo->setObjectName("secondary");
    mLayout->addWidget(dureeVideo);
    etatAudio = texte("Audio : sélectionnez un manga."); mLayout->addWidget(etatAudio);
    auto* aActions = new QHBoxLayout;
    auto* aPlay = bouton("Lecture / reprise",aActions);
    auto* aPause = bouton("Pause",aActions);
    auto* aStop = bouton("Arrêt",aActions);
    mLayout->addLayout(aActions);
    auto* audioPrefs = new QFormLayout;
    sonActif = new QCheckBox("Son global actif"); sonActif->setChecked(true);
    pisteActive = new QCheckBox("Piste active"); pisteActive->setChecked(true);
    volumeGlobal = new QSpinBox; volumeGlobal->setRange(0,100); volumeGlobal->setSuffix(" %"); volumeGlobal->setValue(70);
    volumePiste = new QSpinBox; volumePiste->setRange(0,100); volumePiste->setSuffix(" %"); volumePiste->setValue(70);
    audioPrefs->addRow(sonActif); audioPrefs->addRow(pisteActive);
    audioPrefs->addRow("Volume global",volumeGlobal); audioPrefs->addRow("Volume piste",volumePiste);
    mLayout->addLayout(audioPrefs);
    auto* mediaScroll = new QScrollArea;
    mediaScroll->setWidgetResizable(true);
    mediaScroll->setWidget(media);
    onglets->addTab(mediaScroll,"Médias");
    fiche->setMinimumHeight(570);
    racine->addWidget(fiche);
    racine->addStretch();
    connect(ficheComplete,&QPushButton::clicked,this,[this]{
        onglets->setCurrentIndex(0); defilement->ensureWidgetVisible(onglets);
    });
    connect(bandeAnnonce,&QPushButton::clicked,this,[this]{
        onglets->setCurrentIndex(2); defilement->ensureWidgetVisible(onglets); jouerVideo();
    });
    connect(importAffiches,&QPushButton::clicked,this,&InterfaceGraphique::importerAffiches);

    sortieAudio = new QAudioOutput(this); sortieVideo = new QAudioOutput(this);
    lecteurAudio = new QMediaPlayer(this); lecteurVideo = new QMediaPlayer(this);
    lecteurAudio->setAudioOutput(sortieAudio);
    lecteurVideo->setAudioOutput(sortieVideo); lecteurVideo->setVideoOutput(video);
    sortieAmbiance = new QAudioOutput(this);
    lecteurAmbiance = new QMediaPlayer(this);
    lecteurAmbiance->setAudioOutput(sortieAmbiance);
    lecteurAmbiance->setLoops(QMediaPlayer::Infinite);
    volumeAmbiance=qBound(0,preferences().value("volumeAmbiance",25).toInt(),100);

    // Connexions entre actions graphiques et methodes metier.
    connect(catalogue,&QAction::triggered,this,[this]{ top5=false; modePersonnages=false; recherche->clear(); page=0; actualiser(); });
    connect(classement,&QAction::triggered,this,[this]{ top5=true; modePersonnages=false; recherche->clear(); page=0; actualiser(); });
    connect(recherchePerso,&QAction::triggered,this,[this]{ top5=false; modePersonnages=true; recherche->clear(); page=0; actualiser(); recherche->setFocus(); });
    connect(stats,&QAction::triggered,this,&InterfaceGraphique::statistiques);
    connect(espace,&QAction::triggered,this,&InterfaceGraphique::espaceLecture);
    connect(importer,&QAction::triggered,this,&InterfaceGraphique::enrichirCatalogue);
    connect(ambiance,&QPushButton::clicked,this,&InterfaceGraphique::ouvrirAmbiance);
    connect(boutonFavori,&QPushButton::clicked,this,&InterfaceGraphique::basculerFavori);
    connect(boutonLecture,&QPushButton::clicked,this,&InterfaceGraphique::saisirLecture);
    actualiserLecture();
    connect(ouvrir,&QAction::triggered,this,[this]{
        const auto nom=QFileDialog::getOpenFileName(this,"Ouvrir un catalogue",QDir::currentPath(),"Fichiers JSON (*.json)");
        if (!nom.isEmpty()) ouvrirCatalogue(nom);
    });
    connect(disposition,&QAction::triggered,this,[this]{
        QStringList positions={"Haut","Bas","Gauche","Droite"};
        int index=preferences().value("positionV4",0).toInt();
        bool ok=false;
        auto valeur=QInputDialog::getItem(this,"Disposition","Position du menu",positions,qBound(0,index,3),false,&ok);
        if(ok) changerDisposition(positions.indexOf(valeur));
    });
    connect(pleinEcran,&QAction::triggered,this,&InterfaceGraphique::basculerPleinEcran);
    auto* echap = new QShortcut(QKeySequence(Qt::Key_Escape),this);
    connect(echap,&QShortcut::activated,this,[this]{ if(isFullScreen()) basculerPleinEcran(); });
    connect(quitter,&QAction::triggered,this,[this]{ if(confirmer(this,"Quitter Manga Manager ?")) close(); });
    connect(recherche,&QLineEdit::textChanged,this,[this]{ page=0; actualiser(); });
    connect(tri,&QComboBox::currentIndexChanged,this,[this]{ page=0; actualiser(); });
    connect(genre,&QComboBox::currentIndexChanged,this,[this]{ page=0; actualiser(); });
    connect(filtre,&QCheckBox::toggled,this,[this](bool actif){ scoreMinimum->setEnabled(actif); page=0; actualiser(); });
    connect(scoreMinimum,&QDoubleSpinBox::valueChanged,this,[this]{ page=0; actualiser(); });
    connect(precedent,&QPushButton::clicked,this,[this]{ if(page>0) {--page; actualiser();} });
    connect(suivant,&QPushButton::clicked,this,[this]{ ++page; actualiser(); });
    connect(table,&QTableWidget::itemSelectionChanged,this,[this]{
        if(chargement) return;
        const int r=table->currentRow();
        if(r>=0 && table->item(r,0)) {
            { QSignalBlocker bloc(galerie); galerie->setCurrentRow(r); }
            afficherFiche(table->item(r,0)->data(Qt::UserRole).toInt());
        }
    });
    connect(galerie,&QListWidget::currentRowChanged,this,[this](int r){
        if(!chargement && r>=0 && r<table->rowCount()) table->selectRow(r);
    });
    connect(coverPrev,&QPushButton::clicked,this,[this]{ int row=table->currentRow(); if(row>0) table->selectRow(row-1); else if(page>0) {--page; actualiser(); table->selectRow(table->rowCount()-1);} });
    connect(coverNext,&QPushButton::clicked,this,[this]{ int row=table->currentRow(); if(row+1<table->rowCount()) table->selectRow(row+1); else if(suivant->isEnabled()) {++page; actualiser();} });
    connect(ajouter,&QPushButton::clicked,this,[this]{ editerManga(true); });
    connect(modifier,&QPushButton::clicked,this,[this]{ editerManga(false); });
    connect(supprimer,&QPushButton::clicked,this,&InterfaceGraphique::supprimerManga);
    connect(personnages,&QTableWidget::itemSelectionChanged,this,&InterfaceGraphique::afficherPersonnage);
    connect(pAjouter,&QPushButton::clicked,this,[this]{ editerPersonnage(true); });
    connect(pModifier,&QPushButton::clicked,this,[this]{ editerPersonnage(false); });
    connect(pSupprimer,&QPushButton::clicked,this,&InterfaceGraphique::supprimerPersonnage);
    connect(vPlay,&QPushButton::clicked,this,&InterfaceGraphique::jouerVideo);
    // A slider uses a fraction to avoid overflowing QSlider's integer range.
    const auto tempsVideo=[](qint64 ms) {
        const qint64 sec=qMax(qint64(0),ms)/1000;
        return QString("%1:%2").arg(sec/60,2,10,QChar('0')).arg(sec%60,2,10,QChar('0'));
    };
    const auto actualiserProgression=[this,progressionVideo,dureeVideo,tempsVideo] {
        const qint64 duree=lecteurVideo->duration(), position=lecteurVideo->position();
        progressionVideo->setEnabled(duree>0 && lecteurVideo->isSeekable());
        if(!progressionVideo->isSliderDown()){
            QSignalBlocker bloque(progressionVideo);
            progressionVideo->setValue(duree>0?int(1000.0*double(position)/double(duree)):0);
        }
        dureeVideo->setText(tempsVideo(position)+" / "+tempsVideo(duree));
    };
    connect(lecteurVideo,&QMediaPlayer::positionChanged,this,[actualiserProgression](qint64){actualiserProgression();});
    connect(lecteurVideo,&QMediaPlayer::durationChanged,this,[actualiserProgression](qint64){actualiserProgression();});
    connect(lecteurVideo,&QMediaPlayer::seekableChanged,this,[actualiserProgression](bool){actualiserProgression();});
    connect(progressionVideo,&QSlider::sliderReleased,this,[this,progressionVideo]{
        if(lecteurVideo->isSeekable()&&lecteurVideo->duration()>0)
            lecteurVideo->setPosition(qint64(double(lecteurVideo->duration())*progressionVideo->value()/1000.0));
    });
    connect(vExterne,&QPushButton::clicked,this,[this] {
        const auto* m=bibliotheque.rechercherParId(idSelection);
        if(!m) return;
        const auto chemin=cheminMedia(m->getMedia().bandeAnnonce,TypeMedia::Video);
        if(chemin.isEmpty() || !QDesktopServices::openUrl(QUrl::fromLocalFile(chemin)))
            QMessageBox::warning(this,"Vidéo","Impossible d’ouvrir le MP4 avec le lecteur du système.");
    });
    connect(vPause,&QPushButton::clicked,lecteurVideo,&QMediaPlayer::pause);
    connect(vStop,&QPushButton::clicked,lecteurVideo,&QMediaPlayer::stop);
    connect(aPlay,&QPushButton::clicked,this,&InterfaceGraphique::jouerAudio);
    connect(aPause,&QPushButton::clicked,lecteurAudio,&QMediaPlayer::pause);
    connect(aStop,&QPushButton::clicked,lecteurAudio,&QMediaPlayer::stop);
    connect(sonActif,&QCheckBox::toggled,this,&InterfaceGraphique::actualiserVolume);
    connect(pisteActive,&QCheckBox::toggled,this,&InterfaceGraphique::actualiserVolume);
    connect(volumeGlobal,&QSpinBox::valueChanged,this,&InterfaceGraphique::actualiserVolume);
    connect(volumePiste,&QSpinBox::valueChanged,this,&InterfaceGraphique::actualiserVolume);
    connect(lecteurAudio,&QMediaPlayer::errorOccurred,this,[this](QMediaPlayer::Error,const QString& erreur){etatAudio->setText("Audio indisponible : "+erreur);});
    connect(lecteurVideo,&QMediaPlayer::errorOccurred,this,[this](QMediaPlayer::Error,const QString& erreur){etatVideo->setText("Vidéo indisponible : "+erreur);});
    connect(lecteurAudio,&QMediaPlayer::playbackStateChanged,this,[this](QMediaPlayer::PlaybackState etat){
        etatAudio->setText(etat==QMediaPlayer::PlayingState?"Audio : en lecture":etat==QMediaPlayer::PausedState?"Audio : en pause":"Audio : arrêté");
    });
    auto prefs=preferences();
    sonActif->setChecked(prefs.value("sonGlobal",true).toBool());
    volumeGlobal->setValue(prefs.value("volumeGlobal",70).toInt());
    changerDisposition(qBound(0,prefs.value("positionV4",0).toInt(),3));
    statusBar()->showMessage("Ouvrez un catalogue JSON.");
    appliquerTheme(theme->isChecked());
}
void InterfaceGraphique::appliquerTheme(bool sombre) {
    auto pref=preferences();
    pref.setValue("themeSombre",sombre);
    if(sombre) {
        setStyleSheet(R"(
        QWidget { background:#0d1121; color:#f2efff; font-size:13px; }
        QMainWindow, QScrollArea { background:#0d1121; border:0; }
        QToolBar { background:#121428; border:0; padding:6px; spacing:6px; }
        QToolButton { background:transparent; color:#d8d6e8; border:0; border-radius:6px; padding:10px 11px; }
        QToolButton:hover, QToolButton:checked { background:#7448be; color:white; }
        QLabel { background:transparent; }
        QLabel#brand { color:#e3b7e4; font-weight:800; font-size:20px; padding:6px 10px; }
        QLabel#heading { font-size:19px; font-weight:700; }
        QLabel#secondary { color:#afaec5; }
        QLabel#ficheTitre { font-size:20px; font-weight:700; }
        QFrame#hero { background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #1a1735,stop:0.65 #30245a,stop:1 #171a31); border:1px solid #4b3968; border-radius:14px; }
        QLabel#heroTitle { font-size:42px; font-weight:800; color:white; }
        QLabel#heroMeta { color:#d0b7ff; font-weight:600; font-size:15px; }
        QLabel#heroDescription { color:#f2edf9; font-size:15px; }
        QLabel#artLabel { color:#b4aacd; font-size:10px; }
        QPushButton#characterName { background:transparent; border:0; text-align:left; padding:2px; font-size:16px; font-weight:700; color:#f3eaff; }
        QFrame#characterCard { background:#1c1d33; border:1px solid #4a3a58; border-radius:9px; }
        QPushButton { background:#22243c; border:1px solid #343751; color:#f1eaff; padding:8px 12px; border-radius:7px; }
        QPushButton:hover { background:#3b315d; border-color:#ab7cff; }
        QPushButton:disabled { color:#6f7088; background:#171929; }
        QPushButton#primary { background:#81489d; border:1px solid #c693da; color:white; font-weight:700; }
        QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox { background:#181b30; color:#f1eaff; border:1px solid #393852; padding:7px; border-radius:7px; }
        QLineEdit:focus, QComboBox:focus { border-color:#b88bff; }
        QTableWidget { background:#15182a; alternate-background-color:#1d2137; border:1px solid #393852; gridline-color:#292d45; selection-background-color:#6241a5; }
        QHeaderView::section { background:#22243c; color:#e9e2fa; border:0; padding:7px; }
        QListWidget { background:transparent; border:0; outline:0; }
        QListWidget::item { background:#191d33; color:#f4efff; border:1px solid #343653; border-radius:8px; padding:3px; }
        QListWidget::item:selected { background:transparent; border:0; color:white; }
        QListWidget::item:hover { border-color:#ac83e5; }
        QSlider#videoProgress::groove:horizontal { background:#767181; height:6px; border-radius:3px; }
        QSlider#videoProgress::sub-page:horizontal { background:#d65b83; border-radius:3px; }
        QSlider#videoProgress::handle:horizontal { background:#f1a7c1; width:14px; margin:-4px 0; border-radius:7px; }
        QTabWidget::pane { border:1px solid #343653; border-radius:7px; }
        QTabBar::tab { background:#1d2136; color:#d8d4e9; padding:9px 17px; }
        QTabBar::tab:selected { background:#7242be; color:white; }
        QScrollBar:vertical, QScrollBar:horizontal { background:#15182b; border:0; width:9px; height:9px; }
        QScrollBar::handle { background:#63518b; border-radius:4px; min-height:25px; min-width:25px; }
        QScrollBar::add-line, QScrollBar::sub-line { width:0; height:0; }
        QStatusBar { color:#abaac0; background:#121526; }
    )");
        return;
    }
    setStyleSheet(R"(
        QWidget { background:#f4f6fa; color:#17283e; font-size:13px; }
        QMainWindow { background:#f4f6fa; }
        QToolBar { background:#17283e; border:0; padding:7px; spacing:3px; }
        QToolButton { background:transparent; color:#eaf1fa; border:none; padding:9px 12px; text-align:left; }
        QToolButton:hover, QToolButton:checked { background:#304a65; border-radius:5px; }
        QLabel#brand { color:#d8bbff; font-size:20px; font-weight:bold; padding:6px 10px; }
        QFrame#hero { background:#e9dff9; border:1px solid #c8b4e6; border-radius:14px; }
        QLabel#heroTitle { color:white; font-size:42px; font-weight:bold; }
        QLabel#heroMeta { color:#e4cfff; font-weight:bold; }
        QLabel#heroDescription { color:#f2edf9; }
        QFrame#characterCard { background:white; border:1px solid #d8cbe9; border-radius:9px; }
        QLabel#heading { font-size:30px; font-weight:bold; }
        QLabel#ficheTitre { font-size:20px; font-weight:bold; padding:5px; }
        QLabel#secondary { color:#547088; }
        QWidget#detail { background:white; border:1px solid #dce4ec; border-radius:8px; }
        QLabel#cover { background:#e7edf3; color:#536c83; border-radius:6px; }
        QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox, QTextEdit { background:white; border:1px solid #cbd6e2; border-radius:5px; padding:7px; }
        QPushButton { background:white; border:1px solid #cbd6e2; border-radius:5px; padding:8px 12px; }
        QPushButton:hover { background:#dfeeea; border-color:#23867d; }
        QPushButton:disabled { color:#8c9ba9; background:#e9eef2; }
        QPushButton#primary { background:#197c72; color:white; border-color:#197c72; font-weight:bold; }
        QTableWidget { background:white; alternate-background-color:#f0f5f8; border:1px solid #dce4ec; gridline-color:#e4eaf0; selection-background-color:#cde7e2; selection-color:#123830; }
        QListWidget { background:#f4f6fa; border:0; }
        QListWidget::item { background:white; border:1px solid #dce4ec; border-radius:8px; padding:4px; }
        QListWidget::item:selected { background:#cde7e2; color:#123830; border-color:#23867d; }
        QHeaderView::section { background:#e7edf3; color:#3c546a; border:0; padding:8px; font-weight:bold; }
        QTabBar::tab { padding:8px 14px; background:#e7edf3; color:#405c73; }
        QTabBar::tab:selected { background:white; color:#197c72; font-weight:bold; }
        QSlider#videoProgress::groove:horizontal { background:#767181; height:6px; border-radius:3px; }
        QSlider#videoProgress::sub-page:horizontal { background:#d65b83; border-radius:3px; }
        QSlider#videoProgress::handle:horizontal { background:#f1a7c1; width:14px; margin:-4px 0; border-radius:7px; }
        QTabWidget::pane { border:1px solid #dce4ec; }
    )");
}

bool InterfaceGraphique::ouvrirCatalogue(const QString& nom, bool silencieux) {
    Bibliotheque nouvelle;
    if(!nouvelle.charger(s(QFileInfo(nom).absoluteFilePath()))) {
        if(!silencieux) QMessageBox::warning(this,"Catalogue indisponible","Fichier absent ou JSON invalide. Le catalogue précédent est conservé. Utilisez « Ouvrir JSON ».");
        return false;
    }
    arreterMedias();
    bibliotheque=std::move(nouvelle);
    fichier=QFileInfo(nom).absoluteFilePath(); idSelection=13; page=0;
    QDir::setCurrent(QFileInfo(fichier).absolutePath());
    { QSignalBlocker bloqueGenre(genre);
      genre->clear(); genre->addItem("Tous les genres");
      QSet<QString> genres;
      for(const auto& manga:bibliotheque.catalogue())
          for(const auto& g:manga.getGenres()) genres.insert(q(g));
      QStringList tries=genres.values(); tries.sort(Qt::CaseInsensitive); genre->addItems(tries);
    }
    top5=false; modePersonnages=false;
    chargerProfils();
    recherche->clear(); actualiser();
    statusBar()->showMessage("Catalogue : "+QDir::toNativeSeparators(fichier));
    return true;
}

void InterfaceGraphique::actualiser() {
    if(chargement) return;
    chargement=true;
    if(auto* action=navigation->findChild<QAction*>(modePersonnages?"navPersonnages":top5?"navTop5":"navCatalogue")) action->setChecked(true);
    const auto genreChoisi=genre->currentText();
    { QSignalBlocker bloqueGenre(genre);
      QSet<QString> genres;
      for(const auto& manga:bibliotheque.catalogue())
          for(const auto& g:manga.getGenres()) genres.insert(q(g));
      QStringList tries=genres.values(); tries.sort(Qt::CaseInsensitive);
      genre->clear(); genre->addItem("Tous les genres"); genre->addItems(tries);
      genre->setCurrentIndex(qMax(0,genre->findText(genreChoisi)));
    }
    titrePage->setText(modePersonnages?"Recherche de personnages":top5?"Top 5 mangas":"Catalogue");
    recherche->setPlaceholderText(modePersonnages?"Rechercher un personnage...":"Rechercher un titre ou un ID...");
    const QString mot=recherche->text().trimmed();
    resultats=bibliotheque.catalogue();
    // Rechercher les titres et personnages sans discrimination de casse.
    resultats.erase(std::remove_if(resultats.begin(),resultats.end(),[&](const Manga& m){
        if(genre->currentIndex()>0) {
            bool correspond=false;
            for(const auto& g:m.getGenres()) if(q(g)==genre->currentText()) correspond=true;
            if(!correspond) return true;
        }
        if(filtre->isChecked() && (!m.getScore() || *m.getScore()<scoreMinimum->value())) return true;
        if(top5 && !m.getScore()) return true;
        if(mot.isEmpty()) return false;
        if(modePersonnages) {
            for(const auto& p:m.getPersonnages()) if(q(p.getNom()).contains(mot,Qt::CaseInsensitive)) return false;
            return true;
        }
        bool idNumerique=false; int ident=mot.toInt(&idNumerique);
        if(idNumerique) return m.getId()!=ident && !q(m.getTitre()).contains(mot,Qt::CaseInsensitive);
        if(q(m.getTitre()).contains(mot,Qt::CaseInsensitive) || q(m.getTitreOriginal()).contains(mot,Qt::CaseInsensitive) || q(m.getAuteur()).contains(mot,Qt::CaseInsensitive)) return false;
        for(const auto& g:m.getGenres()) if(q(g).contains(mot,Qt::CaseInsensitive)) return false;
        for(const auto& t:m.getTitresAlternatifs()) if(q(t).contains(mot,Qt::CaseInsensitive)) return false;
        return true;
    }),resultats.end());
    auto cmpTitre=[](const Manga& a,const Manga& b){ int c=QString::compare(q(a.getTitre()),q(b.getTitre()),Qt::CaseInsensitive); return c==0?a.getId()<b.getId():c<0; };
    std::sort(resultats.begin(),resultats.end(),[&](const Manga& a,const Manga& b){
        int choix=top5?4:tri->currentIndex();
        if(choix==5) {
            // Sélection de la page d'accueil, puis tous les autres titres par score.
            const std::vector<int> ordre={13,11,12,25,21,42};
            auto rang=[&](int id){auto it=std::find(ordre.begin(),ordre.end(),id);return int(it-ordre.begin());};
            int x=rang(a.getId()),y=rang(b.getId());
            if(x!=y) return x<y;
            if(a.getScore()!=b.getScore()) return a.getScore().value_or(-1)>b.getScore().value_or(-1);
        }
        if(choix==3) return a.getId()<b.getId();
        if(choix==1 || choix==4) { if(a.getScore()!=b.getScore()) return a.getScore().value_or(-1)>b.getScore().value_or(-1); }
        if(choix==2 && a.getChapitres()!=b.getChapitres()) return a.getChapitres().value_or(-1)>b.getChapitres().value_or(-1);
        return cmpTitre(a,b);
    });
    if(top5 && resultats.size()>5) resultats.erase(resultats.begin()+5,resultats.end());
    int total=int(resultats.size()), pages=std::max(1,(total+taillePage-1)/taillePage);
    page=qBound(0,page,pages-1);
    int avecAffiche=0;
    for(const auto& manga:bibliotheque.catalogue())
        if(!cheminMedia(manga.getMedia().couverture,TypeMedia::Image).isEmpty()) ++avecAffiche;
    compteur->setText(QString("%1 résultat(s) · %2/%3 couvertures").arg(total).arg(avecAffiche).arg(bibliotheque.nombreMangas()));
    indicateurPage->setText(QString("Page %1 / %2").arg(page+1).arg(pages));
    precedent->setEnabled(page>0); suivant->setEnabled(page+1<pages);
    const int debut=page*taillePage, fin=std::min(total,debut+taillePage);
    table->clearContents(); table->setRowCount(fin-debut);
    galerie->clear();
    int aSelectionner=-1;
    for(int i=debut;i<fin;++i) {
        const auto& m=resultats[i]; int r=i-debut;
        cellule(table,r,0,QString::number(m.getId())); table->item(r,0)->setData(Qt::UserRole,m.getId());
        QString titre=q(m.getTitre());
        if(modePersonnages && !mot.isEmpty()) {
            QStringList noms; for(const auto& p:m.getPersonnages()) if(q(p.getNom()).contains(mot,Qt::CaseInsensitive)) noms<<q(p.getNom());
            titre+=" — "+noms.join(", ");
        }
        cellule(table,r,1,titre); cellule(table,r,2,nombre(m.getChapitres())); cellule(table,r,3,nombre(m.getScore()));
        QPixmap miniature;
        if(!m.getMedia().couverture.empty()) {
            auto chemin=cheminMedia(m.getMedia().couverture,TypeMedia::Image);
            if(!chemin.isEmpty()) miniature.load(chemin);
        }
        
        auto* carte=new QListWidgetItem(QIcon(miniature),titre+"\n"+nombre(m.getScore())+" / 10",galerie);
        carte->setData(Qt::UserRole+1,titre);
        carte->setData(Qt::UserRole+2,nombre(m.getScore())+" / 10");
        carte->setTextAlignment(Qt::AlignHCenter);
        carte->setToolTip(titre);
        if(m.getId()==idSelection) aSelectionner=r;
    }
    if(aSelectionner<0 && table->rowCount()>0) aSelectionner=0;
    if(aSelectionner>=0) { table->selectRow(aSelectionner); galerie->setCurrentRow(aSelectionner); }
    chargement=false;
    afficherFiche(aSelectionner>=0?table->item(aSelectionner,0)->data(Qt::UserRole).toInt():-1);
}

void InterfaceGraphique::afficherFiche(int id) {
    if(id!=idSelection) arreterMedias();
    idSelection=id;
    const auto* m=bibliotheque.rechercherParId(id);
    modifier->setEnabled(m!=nullptr); supprimer->setEnabled(m!=nullptr);
    actualiserLecture();
    QSignalBlocker bloquer(personnages);
    personnages->clearContents(); personnages->setRowCount(0);
    imageCouverture=QPixmap(); imagePortrait=QPixmap();
    actualiserBanniere(m);
    if(!m) { titreFiche->setText("Aucun manga sélectionné"); resume->clear(); detailsPersonnage->clear(); redimensionnerImages(); return; }
    titreFiche->setText(q(m->getTitre()));
    QStringList lignes;
    lignes << "ID : "+QString::number(m->getId())
           << "Titre original : "+connu(m->getTitreOriginal())
           << "Titres alternatifs : "+(m->getTitresAlternatifs().empty()?QString("Non renseignés"):joindre(m->getTitresAlternatifs()))
           << "Auteur : "+connu(m->getAuteur())
           << "Date : "+connu(m->getDatePublication())
           << "Statut : "+connu(m->getStatut())
           << "Genres : "+(m->getGenres().empty()?QString("Non renseignés"):joindre(m->getGenres()))
           << "Chapitres : "+nombre(m->getChapitres())
           << "Score : "+nombre(m->getScore())+" / 10"
           << QString() << "Synopsis" << connu(m->getSynopsis());
    QString info=lignes.join('\n');
    resume->setText(info);
    const auto chemin=cheminMedia(m->getMedia().couverture,TypeMedia::Image);
    if(!chemin.isEmpty()) imageCouverture.load(chemin);
    redimensionnerImages();
    personnages->setRowCount(int(m->getPersonnages().size()));
    int r=0, aSelectionner=0;
    for(const auto& p:m->getPersonnages()) {
        cellule(personnages,r,0,QString::number(p.getId())); cellule(personnages,r,1,q(p.getNom())); cellule(personnages,r,2,connu(p.getRole()));
        if(modePersonnages && !recherche->text().isEmpty() && q(p.getNom()).contains(recherche->text(),Qt::CaseInsensitive)) aSelectionner=r;
        ++r;
    }
    if(r>0) personnages->selectRow(aSelectionner);
    afficherPersonnage();
    if(modePersonnages) onglets->setCurrentIndex(1);
    { QSignalBlocker a(pisteActive),b(volumePiste); pisteActive->setChecked(m->getMedia().audioActif); volumePiste->setValue(m->getMedia().volume); }
    actualiserVolume();
    if(lecteurAudio->playbackState()==QMediaPlayer::StoppedState) etatAudio->setText("Audio : "+connu(m->getMedia().audio));
    if(lecteurVideo->playbackState()==QMediaPlayer::StoppedState) etatVideo->setText("Vidéo : "+connu(m->getMedia().bandeAnnonce));
}

void InterfaceGraphique::afficherPersonnage() {
    const auto* m=bibliotheque.rechercherParId(idSelection);
    int r=personnages->currentRow();
    imagePortrait=QPixmap();
    if(!m || r<0 || !personnages->item(r,0)) { detailsPersonnage->setText("Aucun personnage sélectionné."); redimensionnerImages(); return; }
    const auto* p=m->rechercherPersonnageParId(personnages->item(r,0)->text().toInt());
    if(!p) return;
    detailsPersonnage->setText(QString("%1\nÂge : %2 • Taille : %3\nRôle : %4\n%5\nCapacités : %6")
        .arg(q(p->getNom()),nombre(p->getAge()),p->getTaille()?nombre(p->getTaille())+" cm":QString("Non documentée"),connu(p->getRole()),connu(p->getDescription()),joindre(p->getCapacites())));
    auto chemin=cheminMedia(p->getImage(),TypeMedia::Image);
    if(!chemin.isEmpty()) imagePortrait.load(chemin);
    const auto repere=reperePersonnage(fichier,m->getId(),*p);
    if(!repere.isEmpty()) detailsPersonnage->setText(detailsPersonnage->text()+"\nRepère : "+repere);
    if(imagePortrait.isNull()) {
        imagePortrait=avatarPersonnage(p->getNom(),QSize(172,220));
        portrait->setToolTip("Initiales — aucun portrait autorisé importé");
    } else portrait->setToolTip("Portrait importé");
    redimensionnerImages();
}
void InterfaceGraphique::redimensionnerImages() {
    if(imageCouverture.isNull()) {
        couverture->setPixmap(QPixmap()); couverture->setText("Couverture non fournie");
    }
    else couverture->setPixmap(imageCouverture.scaled(qMax(60,couverture->width()-10),qMax(100,couverture->height()-6),Qt::KeepAspectRatio,Qt::SmoothTransformation));
    if(imagePortrait.isNull()) { portrait->setPixmap(QPixmap()); portrait->setText("Sans portrait"); }
    else portrait->setPixmap(imagePortrait.scaled(118,152,Qt::KeepAspectRatio,Qt::SmoothTransformation));
}
void InterfaceGraphique::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);
    if(couverture && portrait) redimensionnerImages();
    if(galerie && vuesCatalogue && defilement) {
        const int largeur=qBound(130,(defilement->viewport()->width()-36)/6-2,240);
        galerie->setGridSize(QSize(largeur,qBound(190,largeur+46,298)));
        vuesCatalogue->setFixedHeight(galerie->gridSize().height()+16);
        banniere->setFixedHeight(qBound(230,event->size().height()*34/100,330));
    }
}
void InterfaceGraphique::arreterMedias() {
    lecteurAudio->stop(); lecteurVideo->stop(); lecteurAudio->setSource(QUrl()); lecteurVideo->setSource(QUrl()); idAudio=-1;
}
void InterfaceGraphique::actualiserVolume() {
    sortieAudio->setVolume(float(volumeGlobal->value()*volumePiste->value())/10000.0f);
    sortieAudio->setMuted(!sonActif->isChecked() || !pisteActive->isChecked());
    sortieVideo->setVolume(float(volumeGlobal->value())/100.0f);
    sortieVideo->setMuted(!sonActif->isChecked());
    actualiserAmbiance();
    auto pref=preferences(); pref.setValue("sonGlobal",sonActif->isChecked()); pref.setValue("volumeGlobal",volumeGlobal->value());
}
void InterfaceGraphique::jouerAudio() {
    const auto* m=bibliotheque.rechercherParId(idSelection); if(!m) return;
    const auto chemin=cheminMedia(m->getMedia().audio,TypeMedia::Audio);
    if(chemin.isEmpty()) { etatAudio->setText("Audio absent ou chemin invalide."); return; }
    if(!sonActif->isChecked() || !pisteActive->isChecked()) { etatAudio->setText("Activez le son et la piste pour écouter."); return; }
    lecteurVideo->pause();
    if(idAudio!=idSelection || lecteurAudio->source()!=QUrl::fromLocalFile(chemin)) { lecteurAudio->setSource(QUrl::fromLocalFile(chemin)); idAudio=idSelection; }
    lecteurAudio->play();
}
void InterfaceGraphique::jouerVideo() {
    const auto* m=bibliotheque.rechercherParId(idSelection); if(!m) return;
    auto chemin=cheminMedia(m->getMedia().bandeAnnonce,TypeMedia::Video);
    if(chemin.isEmpty()) { etatVideo->setText("Vidéo absente ou chemin invalide."); return; }
    lecteurAudio->pause();
    auto url=QUrl::fromLocalFile(chemin); if(lecteurVideo->source()!=url) lecteurVideo->setSource(url);
    lecteurVideo->play(); etatVideo->setText("Vidéo : "+q(m->getMedia().bandeAnnonce));
}
void InterfaceGraphique::enregistrer(Bibliotheque& proposition,int id,const QString& message) {
    if(!proposition.sauvegarder()) { QMessageBox::warning(this,"Écriture refusée","Les modifications ne sont pas appliquées. Vérifiez les doublons, les permissions, et si le JSON a été modifié par un autre programme."); return; }
    arreterMedias(); bibliotheque=std::move(proposition);
    idSelection=id; actualiser(); statusBar()->showMessage(message+" · sauvegarde JSON et .bak",8000);
}

void InterfaceGraphique::editerManga(bool ajout) {
    if(fichier.isEmpty()) { QMessageBox::warning(this,"Catalogue","Ouvrez d'abord un catalogue JSON."); return; }
    const Manga* ancien=ajout?nullptr:bibliotheque.rechercherParId(idSelection);
    if(!ajout && !ancien) return;
    QDialog d(this); d.setWindowTitle(ajout?"Ajouter un manga":"Modifier le manga"); d.resize(570,650);
    auto* l=new QVBoxLayout(&d); auto* scroll=new QScrollArea; scroll->setWidgetResizable(true);
    auto* contenu=new QWidget; auto* f=new QFormLayout(contenu);
    QSpinBox *id=new QSpinBox, *chap=new QSpinBox, *volume=new QSpinBox;
    id->setRange(1,std::numeric_limits<int>::max()); id->setValue(ancien?ancien->getId():1); id->setEnabled(ajout);
    chap->setRange(-1,1000000); chap->setSpecialValueText("Inconnu"); chap->setValue(ancien?ancien->getChapitres().value_or(-1):-1);
    auto* score=new QDoubleSpinBox; score->setRange(-1,10); score->setDecimals(2); score->setSpecialValueText("Inconnu"); score->setValue(ancien?ancien->getScore().value_or(-1):-1);
    auto* titre=new QLineEdit(ancien?q(ancien->getTitre()):QString{});
    auto* original=new QLineEdit(ancien?q(ancien->getTitreOriginal()):QString{});
    auto* alternatives=new QLineEdit(ancien?joindre(ancien->getTitresAlternatifs()):QString{});
    auto* auteur=new QLineEdit(ancien?q(ancien->getAuteur()):QString{});
    auto* date=new QLineEdit(ancien?q(ancien->getDatePublication()):QString{});
    auto* statut=new QLineEdit(ancien?q(ancien->getStatut()):QString{});
    auto* genres=new QLineEdit(ancien?joindre(ancien->getGenres()):QString{});
    auto* synopsis=new QTextEdit; synopsis->setPlainText(ancien?q(ancien->getSynopsis()):QString{}); synopsis->setFixedHeight(85);
    auto* cover=new QLineEdit(ancien?q(ancien->getMedia().couverture):QString{});
    auto* trailer=new QLineEdit(ancien?q(ancien->getMedia().bandeAnnonce):QString{});
    auto* audio=new QLineEdit(ancien?q(ancien->getMedia().audio):QString{});
    auto* actif=new QCheckBox; actif->setChecked(ancien?ancien->getMedia().audioActif:true);
    volume->setRange(0,100); volume->setValue(ancien?ancien->getMedia().volume:70);
    f->addRow("Identifiant",id); f->addRow("Titre *",titre); f->addRow("Chapitres",chap); f->addRow("Score / 10",score);
    f->addRow("Titre original",original); f->addRow("Titres alternatifs (virgules)",alternatives);
    f->addRow("Auteur",auteur); f->addRow("Date",date); f->addRow("Statut",statut); f->addRow("Genres (virgules)",genres); f->addRow("Synopsis",synopsis);
    cover->setPlaceholderText("assets/images/couverture.png"); trailer->setPlaceholderText("assets/videos/video.mp4"); audio->setPlaceholderText("assets/audio/piste.mp3");
    f->addRow("Couverture (chemin relatif)",cover); f->addRow("Vidéo (chemin relatif)",trailer); f->addRow("Audio (chemin relatif)",audio);
    f->addRow("Piste active",actif); f->addRow("Volume piste",volume);
    scroll->setWidget(contenu); l->addWidget(scroll,1);
    auto* boutons=new QDialogButtonBox(QDialogButtonBox::Save|QDialogButtonBox::Cancel); l->addWidget(boutons);
    connect(boutons,&QDialogButtonBox::rejected,&d,&QDialog::reject);
    connect(boutons,&QDialogButtonBox::accepted,&d,[&]{
        if(titre->text().trimmed().isEmpty() || (ajout && bibliotheque.rechercherParId(id->value()))) { QMessageBox::warning(&d,"Données invalides","Titre obligatoire et identifiant unique."); return; }
        if(score->value()<0 && score->value()!=-1) { QMessageBox::warning(&d,"Score","Saisir -1 ou une valeur de 0 à 10."); return; }
        d.accept();
    });
    if(d.exec()!=QDialog::Accepted) return;
    Bibliotheque proposition=bibliotheque;
    Manga m=ancien?*ancien:Manga(id->value(),s(titre->text()),std::nullopt,std::nullopt);
    m.setTitre(s(titre->text().trimmed()));
    m.setChapitres(chap->value()<0?std::nullopt:std::optional<int>(chap->value()));
    m.setScore(score->value()<0?std::nullopt:std::optional<double>(score->value()));
    m.setInformationsComplementaires(s(original->text()),separer(alternatives->text()),s(auteur->text()),s(date->text()),s(statut->text()),s(synopsis->toPlainText()),separer(genres->text()));
    Media ressources; ressources.couverture=s(cover->text()); ressources.bandeAnnonce=s(trailer->text()); ressources.audio=s(audio->text()); ressources.audioActif=actif->isChecked(); ressources.volume=volume->value(); m.setMedia(ressources);
    if(ajout) { if(!proposition.ajouterManga(m)) return; }
    else *proposition.rechercherParId(m.getId())=m;
    enregistrer(proposition,m.getId(),ajout?"Manga ajouté":"Manga modifié");
}
void InterfaceGraphique::supprimerManga() {
    const auto* m=bibliotheque.rechercherParId(idSelection);
    if(!m || !confirmer(this,"Supprimer « "+q(m->getTitre())+" » et ses personnages ?")) return;
    Bibliotheque proposition=bibliotheque;
    if(proposition.supprimerManga(idSelection)) enregistrer(proposition,-1,"Manga supprimé");
}
void InterfaceGraphique::editerPersonnage(bool ajout) {
    const auto* m=bibliotheque.rechercherParId(idSelection); if(!m) return;
    int ligne=personnages->currentRow();
    const Personnage* ancien=nullptr;
    if(!ajout) { if(ligne<0 || !personnages->item(ligne,0)) return; ancien=m->rechercherPersonnageParId(personnages->item(ligne,0)->text().toInt()); if(!ancien) return; }
    QDialog d(this); d.setWindowTitle(ajout?"Ajouter un personnage":"Modifier le personnage");
    auto* l=new QVBoxLayout(&d); auto* f=new QFormLayout; l->addLayout(f);
    auto* id=new QSpinBox; id->setRange(1,std::numeric_limits<int>::max()); id->setValue(ancien?ancien->getId():1); id->setEnabled(ajout);
    auto* nom=new QLineEdit(ancien?q(ancien->getNom()):QString{});
    auto* age=new QSpinBox; age->setRange(-1,10000); age->setSpecialValueText("Non documenté"); age->setValue(ancien?ancien->getAge().value_or(-1):-1);
    auto* taille=new QDoubleSpinBox; taille->setRange(-1,100000); taille->setSpecialValueText("Non documentée"); taille->setValue(ancien?ancien->getTaille().value_or(-1):-1);
    auto* role=new QLineEdit(ancien?q(ancien->getRole()):QString{});
    auto* description=new QTextEdit; description->setFixedHeight(75); description->setPlainText(ancien?q(ancien->getDescription()):QString{});
    auto* capacites=new QLineEdit(ancien?joindre(ancien->getCapacites()):QString{});
    auto* image=new QLineEdit(ancien?q(ancien->getImage()):QString{});
    QImage imageImportee;
    auto* importer=new QPushButton("Choisir un portrait autorisé…");
    connect(importer,&QPushButton::clicked,&d,[&]{
        const auto source=QFileDialog::getOpenFileName(&d,"Choisir un portrait autorisé",QString(),"Images (*.png *.jpg *.jpeg *.webp)");
        if(source.isEmpty()) return;
        QImageReader lecteur(source); lecteur.setAutoTransform(true);
        const auto dimensions=lecteur.size();
        if(!dimensions.isValid() || dimensions.width()>12000 || dimensions.height()>12000) { QMessageBox::warning(&d,"Image","Dimensions non valides."); return; }
        const auto chargee=lecteur.read();
        if(chargee.isNull()) { QMessageBox::warning(&d,"Image","Impossible de lire le fichier."); return; }
        imageImportee=chargee.scaled(800,800,Qt::KeepAspectRatio,Qt::SmoothTransformation);
        image->setText("Portrait sélectionné (copie à la sauvegarde)"); image->setReadOnly(true);
    });
    f->addRow("Identifiant",id); f->addRow("Nom *",nom); f->addRow("Âge",age); f->addRow("Taille (cm)",taille);
    f->addRow("Rôle",role); f->addRow("Description",description); f->addRow("Capacités (virgules)",capacites); f->addRow("Image relative",image); f->addRow("",importer);
    auto* boutons=new QDialogButtonBox(QDialogButtonBox::Save|QDialogButtonBox::Cancel); l->addWidget(boutons);
    connect(boutons,&QDialogButtonBox::rejected,&d,&QDialog::reject);
    connect(boutons,&QDialogButtonBox::accepted,&d,[&]{
        if(nom->text().trimmed().isEmpty() || (ajout && m->rechercherPersonnageParId(id->value()))) { QMessageBox::warning(&d,"Données invalides","Nom obligatoire et identifiant unique dans ce manga."); return; }
        if(taille->value()<0 && taille->value()!=-1) { QMessageBox::warning(&d,"Taille","Saisir -1 ou une valeur positive."); return; }
        d.accept();
    });
    if(d.exec()!=QDialog::Accepted) return;
    if(!imageImportee.isNull()) {
        const QString relatif=QString("assets/images/personnages/%1_%2_%3.png").arg(idSelection).arg(id->value()).arg(QUuid::createUuid().toString(QUuid::WithoutBraces));
        const auto destination=QDir(QFileInfo(fichier).absolutePath()).filePath(relatif);
        QSaveFile sortie(destination);
        if(!QDir().mkpath(QFileInfo(destination).absolutePath()) || !sortie.open(QIODevice::WriteOnly) || !imageImportee.save(&sortie,"PNG") || !sortie.commit()) {
            QMessageBox::warning(this,"Portrait","Impossible d’enregistrer le portrait.");return;
        }
        image->setText(relatif);
    }
    Personnage p(id->value(),s(nom->text().trimmed()),age->value()<0?std::nullopt:std::optional<int>(age->value()),taille->value()<0?std::nullopt:std::optional<double>(taille->value()),s(role->text()),s(description->toPlainText()),separer(capacites->text()),s(image->text()));
    Bibliotheque proposition=bibliotheque; Manga* cible=proposition.rechercherParId(idSelection);
    if(ajout?cible->ajouterPersonnage(p):cible->modifierPersonnage(p)) enregistrer(proposition,idSelection,ajout?"Personnage ajouté":"Personnage modifié");
}
void InterfaceGraphique::supprimerPersonnage() {
    auto* m=bibliotheque.rechercherParId(idSelection); int r=personnages->currentRow();
    if(!m || r<0 || !personnages->item(r,0)) return;
    int id=personnages->item(r,0)->text().toInt();
    if(!confirmer(this,"Supprimer ce personnage ?")) return;
    Bibliotheque proposition=bibliotheque;
    if(proposition.rechercherParId(idSelection)->supprimerPersonnage(id)) enregistrer(proposition,idSelection,"Personnage supprimé");
}
void InterfaceGraphique::changerDisposition(int index) {
    const Qt::ToolBarArea zones[]={Qt::TopToolBarArea,Qt::BottomToolBarArea,Qt::LeftToolBarArea,Qt::RightToolBarArea};
    if(index<0 || index>3) return;
    addToolBar(zones[index],navigation); auto pref=preferences(); pref.setValue("positionV4",index);
}
void InterfaceGraphique::basculerPleinEcran() {
    if(isFullScreen()) showNormal(); else showFullScreen();
    pleinEcran->setChecked(isFullScreen());
}
void InterfaceGraphique::statistiques() {
    auto mangas=bibliotheque.rechercherParMotCle("");
    double somme=0; int notes=0, nbPers=0; std::map<std::string,int> genres;
    for(const auto& m:mangas) { if(m.getScore()) { somme+=*m.getScore(); ++notes; } nbPers+=int(m.getPersonnages().size()); for(const auto& g:m.getGenres()) ++genres[g]; }
    std::vector<std::pair<std::string,int>> classement(genres.begin(),genres.end());
    std::sort(classement.begin(),classement.end(),[](const auto& a,const auto& b){ return a.second==b.second?a.first<b.first:a.second>b.second; });
    QString contenu=QString("Mangas : %1\nPersonnages : %2\nScore moyen : %3\n\nGenres les plus présents :\n").arg(qulonglong(mangas.size())).arg(nbPers).arg(notes?QString::number(somme/notes,'f',2):"Inconnu");
    for(size_t i=0;i<std::min(size_t(5),classement.size());++i) contenu+=q(classement[i].first)+" : "+QString::number(classement[i].second)+"\n";
    if(classement.empty()) contenu+="Aucun genre renseigné.";
    QMessageBox::information(this,"Statistiques du catalogue",contenu);
}

// La bannière et la rangée de personnages reflètent la fiche réellement sélectionnée.
void InterfaceGraphique::actualiserBanniere(const Manga* m) {
    while(auto* element=cartesPersonnages->takeAt(0)) {
        if(element->widget()) { element->widget()->hide(); element->widget()->deleteLater(); }
        delete element;
    }
    static_cast<HeroFrame*>(banniere)->artwork(QPixmap());
    sourceAffiche->setEnabled(m && !sourcesAffiche(fichier,m->getId()).isEmpty());
    if(!m) {
        heroTitre->setText("Aucun résultat"); heroMeta->clear();
        heroResume->setText("Modifiez la recherche ou les filtres.");
        cartesPersonnages->addWidget(texte("Aucun personnage à afficher."));
        return;
    }
    heroTitre->setText(q(m->getTitre()));
    heroMeta->setText((m->getTitreOriginal().empty()?QString():q(m->getTitreOriginal())+"  ·  ")+connu(m->getAuteur())+"  ·  "+joindre(m->getGenres())+"  ·  "+nombre(m->getScore())+" / 10");
    const auto synopsis=connu(m->getSynopsis());
    heroResume->setText(synopsis.size()>260?synopsis.left(257)+"…":synopsis);
    heroResume->setToolTip(synopsis);
    QPixmap image;
    const auto chemin=cheminMedia(m->getMedia().couverture,TypeMedia::Image);
    if(!chemin.isEmpty()) image.load(chemin);
    // L'édition papier sert de visuel principal, sans affiche animée de substitution.
    static_cast<HeroFrame*>(banniere)->artwork(image);
    int ligne=0;
    for(const auto& p:m->getPersonnages()) {
        auto* carte=new QFrame; carte->setObjectName("characterCard");
        carte->setMinimumWidth(310); carte->setMaximumWidth(415);
        auto* contenu=new QHBoxLayout(carte);
        auto* photo=texte(); photo->setAlignment(Qt::AlignCenter); photo->setFixedSize(106,90);
        QPixmap portraitLocal;
        const auto cheminPortrait=cheminMedia(p.getImage(),TypeMedia::Image);
        if(!cheminPortrait.isEmpty()) portraitLocal.load(cheminPortrait);
        const bool portraitReel=!portraitLocal.isNull();
        if(!portraitReel) portraitLocal=avatarPersonnage(p.getNom(),photo->size());
        photo->setPixmap(portraitLocal.scaled(photo->size(),Qt::KeepAspectRatio,Qt::SmoothTransformation));
        photo->setToolTip(portraitReel?"Portrait fourni":"Initiales — portrait non fourni");
        contenu->addWidget(photo);
        auto* colonne=new QVBoxLayout;
        auto* nom=bouton(q(p.getNom()),colonne);nom->setObjectName("characterName");
        colonne->addWidget(texte(connu(p.getRole())));
        QString mesures;
        if(p.getAge()) mesures=nombre(p.getAge())+" ans";
        if(p.getTaille()) mesures+=(mesures.isEmpty()?QString():QString(" · "))+nombre(p.getTaille())+" cm";
        if(!mesures.isEmpty()) colonne->addWidget(texte(mesures));
        contenu->addLayout(colonne,1);
        const int index=ligne++;
        connect(nom,&QPushButton::clicked,this,[this,index]{
            onglets->setCurrentIndex(1); personnages->selectRow(index);
            defilement->ensureWidgetVisible(onglets);
        });
        cartesPersonnages->addWidget(carte);
    }
    if(ligne==0) cartesPersonnages->addWidget(texte("Aucun personnage renseigné pour ce manga."));
    cartesPersonnages->addStretch();
}

// Import local par identifiant, sans téléchargement ni écrasement en cas d'erreur.
void InterfaceGraphique::importerAffiches() {
    if(fichier.isEmpty()) { QMessageBox::warning(this,"Affiches","Ouvrez d'abord un catalogue."); return; }
    if(!confirmer(this,"Importer les images que vous êtes autorisés à utiliser ?\nNommez-les par ID manga (ex. 13.png). Les fichiers non fournis restent inchangés.")) return;
    const auto dossier=QFileDialog::getExistingDirectory(this,"Dossier des couvertures autorisées");
    if(dossier.isEmpty()) return;
    const QDir racine(QFileInfo(fichier).absolutePath());
    int ok=0, erreurs=0, absentes=0;
    for(const auto& m:bibliotheque.catalogue()) {
        const auto relatif=q(m.getMedia().couverture);
        if(relatif!=QString("assets/images/%1.png").arg(m.getId())) { ++absentes; continue; }
        QString source;
        for(const auto& ext:QStringList{"png","jpg","jpeg","webp"}) {
            auto candidate=QDir(dossier).filePath(QString::number(m.getId())+"."+ext);
            if(QFileInfo::exists(candidate)) {source=candidate; break;}
        }
        if(source.isEmpty()) { ++absentes; continue; }
        QImageReader lecteur(source); lecteur.setAutoTransform(true);
        // Limite raisonnable contre les images accidentellement gigantesques.
        const auto dimensions=lecteur.size();
        if(!dimensions.isValid() || dimensions.width()>12000 || dimensions.height()>12000) { ++erreurs; continue; }
        QImage image=lecteur.read();
        if(image.isNull()) { ++erreurs; continue; }
        if(image.width()>1600 || image.height()>2400) image=image.scaled(1600,2400,Qt::KeepAspectRatio,Qt::SmoothTransformation);
        const auto destination=racine.filePath(relatif);
        if(QFileInfo(source).canonicalFilePath()==QFileInfo(destination).canonicalFilePath()) { ++absentes; continue; }
        if(!QDir().mkpath(QFileInfo(destination).absolutePath())) { ++erreurs; continue; }
        const auto parent=QFileInfo(destination).absolutePath();
        if(QDir(parent).canonicalPath()!=QDir(parent).absolutePath() || QFileInfo(destination).isSymLink()) { ++erreurs; continue; }
        QSaveFile sortie(destination);
        if(!sortie.open(QIODevice::WriteOnly) || !image.save(&sortie,"PNG") || !sortie.commit()) { ++erreurs; continue; }
        ++ok;
    }
    actualiser();
    QMessageBox::information(this,"Import des couvertures",QString("Remplacées : %1\nInchangées : %2\nErreurs : %3\nLes images non fournies ou invalides n'ont pas été supprimées.").arg(ok).arg(absentes).arg(erreurs));
}

bool InterfaceGraphique::capturerDemonstration(const QString& dossier) {
    QDir().mkpath(dossier);
    if(bibliotheque.nombreMangas()!=100) return false;
    resize(1280,820); changerDisposition(0); vuesCatalogue->setCurrentIndex(1);
    int n=0; const int fps=10;
    auto frame=[&]{
        QApplication::processEvents();
        QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
        QApplication::processEvents();
        return grab().save(QDir(dossier).filePath(QString("frame-%1.jpg").arg(++n,4,10,QChar('0'))),"JPG",92);
    };
    auto hold=[&](double secondes){
        for(int i=0;i<int(secondes*fps);++i) if(!frame())return false;
        return true;
    };
    auto key=[&](int index){
        QApplication::processEvents();
        QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
        QApplication::processEvents();
        return grab().save(QDir(dossier).filePath(QString("vue-%1.png").arg(index,2,10,QChar('0'))));
    };
    auto scroll=[&](QScrollBar* bar,int destination){
        const int depart=bar->value();
        for(int i=1;i<=10;++i){bar->setValue(depart+(destination-depart)*i/10);if(!frame())return false;}
        return true;
    };
    defilement->verticalScrollBar()->setValue(0); recherche->clear(); top5=false; modePersonnages=false; filtre->setChecked(false); genre->setCurrentIndex(0);
    tri->setCurrentIndex(5);page=0; idSelection=13;actualiser();
    if(!key(1)||!hold(3))return false;
    if(galerie->count()<6)return false;
    galerie->setCurrentRow(1);if(!hold(2))return false;
    galerie->setCurrentRow(2);if(!hold(2))return false;
    if(!scroll(galerie->horizontalScrollBar(),galerie->horizontalScrollBar()->maximum())||!hold(1)||!scroll(galerie->horizontalScrollBar(),0))return false;
    recherche->setFocus();
    for(const QChar c:QString("Komi")){recherche->setText(recherche->text()+c);if(!hold(.3))return false;}
    if(resultats.empty()||!key(2)||!hold(2))return false;
    recherche->clear();top5=true;actualiser();if(resultats.size()!=5||!key(3)||!hold(2.5))return false;
    top5=false;modePersonnages=true;recherche->setText("Sasuke");if(resultats.empty()||!key(4)||!hold(2))return false;
    modePersonnages=false;recherche->setText("Naruto");idSelection=11;actualiser();onglets->setCurrentIndex(0);
    if(!scroll(defilement->verticalScrollBar(),defilement->verticalScrollBar()->maximum())||!key(5)||!hold(2))return false;
    onglets->setCurrentIndex(1);personnages->selectRow(0);if(!key(6)||!hold(2))return false;personnages->selectRow(1);if(!hold(2))return false;
    onglets->setCurrentIndex(2);if(!key(7)||!hold(2))return false;
    const auto* selection=bibliotheque.rechercherParId(11);
    if(!selection)return false;
    const auto media=cheminMedia(selection->getMedia().bandeAnnonce,TypeMedia::Video);
    if(media.isEmpty())return false;
    lecteurVideo->setSource(QUrl::fromLocalFile(media));lecteurVideo->play();
    QElapsedTimer attente;attente.start();
    while(!video->videoSink()->videoFrame().isValid() && attente.elapsed()<8000){QApplication::processEvents();QThread::msleep(25);}
    if(!video->videoSink()->videoFrame().isValid()){lecteurVideo->stop();return false;}
    for(int i=0;i<35;++i){if(!frame())return false;QThread::msleep(100);}
    lecteurVideo->stop();
    recherche->clear();top5=false;modePersonnages=false;idSelection=13;actualiser();onglets->setCurrentIndex(0);
    if(!scroll(defilement->verticalScrollBar(),0)||!hold(2))return false;
    return true;
}


// Test the real Qt widgets against the actual local catalogue, with a saved report.
bool InterfaceGraphique::testerInterface(const QString& rapport) {
    QFile log(rapport);
    if(!log.open(QIODevice::WriteOnly|QIODevice::Truncate|QIODevice::Text)) return false;
    bool ok=true;
    auto test=[&](bool condition,const QString& titre){
        log.write((QString(condition?"PASS : ":"FAIL : ")+titre+"\n").toUtf8());
        log.flush(); ok=ok&&condition;
    };
    recherche->clear(); modePersonnages=false; top5=false; filtre->setChecked(false);genre->setCurrentIndex(0);page=0;actualiser();
    test(resultats.size()==100,"Catalogue : 100 titres");
    test(compteur->text().contains("100/100"),"Couvertures : 100/100");
    int portraitsReels=0, totalPersonnages=0;
    for(const auto& m:bibliotheque.catalogue())
        for(const auto& personnage:m.getPersonnages()){
            ++totalPersonnages;
            const auto chemin=cheminMedia(personnage.getImage(),TypeMedia::Image);
            QImageReader lecteur(chemin);
            if(!chemin.isEmpty()&&!lecteur.read().isNull()) ++portraitsReels;
        }
    test(totalPersonnages==104 && portraitsReels==104,"Portraits réels lisibles : 104/104");
    recherche->setText("nArUtO");actualiser();
    test(std::any_of(resultats.begin(),resultats.end(),[](const Manga& m){return m.getId()==11;}),"Recherche titre");
    recherche->setText("11");actualiser();
    test(std::any_of(resultats.begin(),resultats.end(),[](const Manga& m){return m.getId()==11;}),"Recherche ID");
    recherche->setText("zzzz_abc_introuvable");actualiser();test(resultats.empty(),"Recherche sans résultat");
    recherche->clear();actualiser();
    tri->setCurrentIndex(0);actualiser();
    test(std::is_sorted(resultats.begin(),resultats.end(),[](const Manga&a,const Manga&b){return QString::compare(q(a.getTitre()),q(b.getTitre()),Qt::CaseInsensitive)<0;}),"Tri titre");
    tri->setCurrentIndex(1);actualiser();
    test(std::is_sorted(resultats.begin(),resultats.end(),[](const Manga&a,const Manga&b){return a.getScore().value_or(-1)>b.getScore().value_or(-1);}),"Tri score");
    tri->setCurrentIndex(2);actualiser();
    test(std::is_sorted(resultats.begin(),resultats.end(),[](const Manga&a,const Manga&b){return a.getChapitres().value_or(-1)>b.getChapitres().value_or(-1);}),"Tri chapitres");
    tri->setCurrentIndex(3);actualiser();
    test(std::is_sorted(resultats.begin(),resultats.end(),[](const Manga&a,const Manga&b){return a.getId()<b.getId();}),"Tri ID");
    scoreMinimum->setValue(9);filtre->setChecked(true);actualiser();
    test(!resultats.empty()&&std::all_of(resultats.begin(),resultats.end(),[](const Manga&m){return m.getScore()&&*m.getScore()>=9;}),"Filtre score");
    filtre->setChecked(false);
    int action=genre->findText("Action");genre->setCurrentIndex(action);actualiser();
    test(action>0&&!resultats.empty()&&std::all_of(resultats.begin(),resultats.end(),[](const Manga&m){const auto& g=m.getGenres();return std::find(g.begin(),g.end(),"Action")!=g.end();}),"Filtre genre");
    genre->setCurrentIndex(0);top5=true;actualiser();test(resultats.size()==5,"Top 5");
    top5=false;modePersonnages=true;recherche->setText("Sasuke");actualiser();
    test(resultats.size()==1&&resultats.front().getId()==11,"Recherche personnage");
    if(!resultats.empty()){
        idSelection=11;actualiser();onglets->setCurrentIndex(1);
        test(personnages->rowCount()==2,"Deux personnages Naruto");
        test(!imagePortrait.isNull()&&portrait->toolTip()=="Portrait importé","Vrai portrait du personnage, sans repli sur les initiales");
        const auto* m=bibliotheque.rechercherParId(11);
        test(m&&!m->getSynopsis().empty()&&!m->getGenres().empty(),"Synopsis et genres");
        if(m){
            onglets->setCurrentIndex(2);
            const auto chemin=cheminMedia(m->getMedia().bandeAnnonce,TypeMedia::Video);
            bool frameValide=false;
            const auto connexion=connect(video->videoSink(),&QVideoSink::videoFrameChanged,this,[&](const QVideoFrame& frame){if(frame.isValid())frameValide=true;});
            lecteurVideo->setSource(QUrl::fromLocalFile(chemin));lecteurVideo->play();
            QElapsedTimer attente;attente.start();
            while(!frameValide&&attente.elapsed()<8000){QApplication::processEvents();QThread::msleep(25);}
            disconnect(connexion);lecteurVideo->stop();lecteurVideo->setSource(QUrl());
            test(frameValide,"Lecture du fichier Naruto dans Qt");
        }
    }
    return ok;
}
