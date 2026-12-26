#include "InterfaceGraphique.h"
#include "MediaService.h"
#include <QtWidgets>
#include <QGuiApplication>
#include <QScreen>
#include <QPainter>
#include <QLinearGradient>
#include <QAudioOutput>
#include <QMediaPlayer>
#include <QVideoWidget>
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
    if (!valeur) return "Inconnu";
    return QString::number(*valeur);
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
// Couverture de remplacement typographique, originale et clairement identifiée.
QPixmap vignetteOriginale(const Manga& m) {
    QPixmap image(440,260); image.fill(Qt::transparent);
    QPainter p(&image); p.setRenderHint(QPainter::Antialiasing);
    int teinte=(m.getId()%360+360)%360;
    QLinearGradient fond(0,0,440,260);
    fond.setColorAt(0,QColor::fromHsv(teinte,125,54));
    fond.setColorAt(1,QColor::fromHsv((teinte+40)%360,180,115));
    p.setPen(Qt::NoPen); p.setBrush(fond); p.drawRoundedRect(image.rect(),16,16);
    p.setPen(QPen(QColor(255,255,255,32),2));
    for(int i=0;i<6;++i) { p.drawEllipse(QPointF(400,40),40+i*28,40+i*28); }
    p.setPen(QColor("#E0F2FE"));
    p.setFont(QFont("Segoe UI",11,QFont::DemiBold));
    p.drawText(QRect(22,17,395,25),Qt::AlignLeft,"MANGA MANAGER  •  FICHE");
    p.setPen(Qt::white); p.setFont(QFont("Segoe UI",23,QFont::Bold));
    p.drawText(QRect(22,49,394,155),Qt::AlignLeft|Qt::AlignVCenter|Qt::TextWordWrap,q(m.getTitre()));
    p.setPen(QColor("#DDEAF3")); p.setFont(QFont("Segoe UI",10));
    p.drawText(QRect(22,222,400,25),Qt::AlignLeft,"Vignette originale · couverture officielle absente");
    return image;
}
QSettings preferences() {
    return QSettings("interface_graphique.ini", QSettings::IniFormat);
}
bool confirmer(QWidget* w, const QString& t) {
    return QMessageBox::question(w, "Confirmer", t, QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes;
}
}

InterfaceGraphique::InterfaceGraphique(QWidget* parent) : QMainWindow(parent) {
    construire();
    const QRect disponible = QGuiApplication::primaryScreen()->availableGeometry();
    resize(qMin(1240, disponible.width()-30), qMin(765, disponible.height()-50));
    setMinimumSize(760, 490);
    setWindowTitle("Manga Manager • Catalogue");
}

void InterfaceGraphique::construire() {
    // Navigation fixe, deplacable en haut, bas, gauche ou droite.
    navigation = new QToolBar("Navigation", this);
    navigation->setObjectName("navigation");
    navigation->setMovable(false);
    navigation->setToolButtonStyle(Qt::ToolButtonTextOnly);
    navigation->setAllowedAreas(Qt::AllToolBarAreas);
    addToolBar(Qt::LeftToolBarArea, navigation);
    auto* catalogue = navigation->addAction("Catalogue");
    auto* classement = navigation->addAction("Top 5");
    auto* recherchePerso = navigation->addAction("Personnages");
    navigation->addSeparator();
    auto* stats = navigation->addAction("Statistiques");
    auto* espace = navigation->addAction("Mon espace");
    auto* importer = navigation->addAction("Enrichir les fiches");
    auto* ouvrir = navigation->addAction("Ouvrir JSON");
    auto* disposition = navigation->addAction("Disposition");
    pleinEcran = navigation->addAction("Plein écran");
    pleinEcran->setCheckable(true);
    pleinEcran->setShortcut(QKeySequence(Qt::Key_F11));
    auto* quitter = navigation->addAction("Quitter");
    quitter->setShortcut(QKeySequence("Ctrl+Q"));

    auto* central = new QWidget;
    setCentralWidget(central);
    auto* racine = new QVBoxLayout(central);
    racine->setContentsMargins(24,18,24,18);
    racine->setSpacing(12);
    auto* marque = new QLabel("MANGA MANAGER");
    marque->setObjectName("brand");
    racine->addWidget(marque);
    auto* haut = new QHBoxLayout;
    titrePage = texte("Catalogue"); titrePage->setObjectName("heading");
    compteur = texte(); compteur->setObjectName("secondary");
    haut->addWidget(titrePage); haut->addStretch(); haut->addWidget(compteur);
    racine->addLayout(haut);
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
    filtres->addWidget(recherche, 3);
    tri = new QComboBox;
    tri->addItems({"Titre A–Z", "Score décroissant", "Chapitres décroissants", "Identifiant", "Score puis titre"});
    filtres->addWidget(tri, 1);
    filtre = new QCheckBox("Score min.");
    scoreMinimum = new QDoubleSpinBox; scoreMinimum->setRange(0,10); scoreMinimum->setDecimals(2);
    scoreMinimum->setValue(8); scoreMinimum->setEnabled(false);
    filtres->addWidget(filtre); filtres->addWidget(scoreMinimum);
    racine->addLayout(filtres);

    auto* actions = new QHBoxLayout;
    auto* ajouter = bouton("+ Ajouter un manga", actions); ajouter->setObjectName("primary");
    modifier = bouton("Modifier", actions);
    supprimer = bouton("Supprimer", actions);
    actions->addStretch();
    auto* modeGalerie = bouton("Galerie",actions);
    modeGalerie->setCheckable(true);
    racine->addLayout(actions);

    auto* division = new QSplitter(Qt::Horizontal);
    division->setChildrenCollapsible(false);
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
    galerie->setWrapping(true);
    galerie->setWordWrap(true);
    galerie->setIconSize(QSize(150,100));
    galerie->setGridSize(QSize(165,145));
    galerie->setSpacing(4);
    galerie->setSelectionMode(QAbstractItemView::SingleSelection);
    vuesCatalogue->addWidget(galerie);
    listeLayout->addWidget(vuesCatalogue);
    connect(modeGalerie,&QPushButton::toggled,this,[this,modeGalerie](bool actif){
        vuesCatalogue->setCurrentIndex(actif?1:0);
        modeGalerie->setText(actif?"Liste":"Galerie");
        auto pref=preferences(); pref.setValue("galerie",actif);
    });
    modeGalerie->setChecked(preferences().value("galerie",true).toBool());
    auto* pagination = new QHBoxLayout;
    precedent = bouton("Précédent", pagination);
    indicateurPage = texte(); pagination->addWidget(indicateurPage,1,Qt::AlignCenter);
    suivant = bouton("Suivant", pagination);
    listeLayout->addLayout(pagination);
    division->addWidget(liste);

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
    couverture->setMinimumHeight(130); couverture->setMaximumHeight(215);
    infosLayout->addWidget(couverture);
    auto* coverActions = new QHBoxLayout;
    auto* coverPrev = bouton("‹ Manga précédent", coverActions);
    auto* coverNext = bouton("Manga suivant ›", coverActions);
    infosLayout->addLayout(coverActions);
    auto* zoneResume = new QScrollArea; zoneResume->setWidgetResizable(true);
    resume = texte(); resume->setAlignment(Qt::AlignTop); resume->setMargin(8);
    zoneResume->setWidget(resume); infosLayout->addWidget(zoneResume,1);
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
    portrait = texte(); portrait->setAlignment(Qt::AlignCenter); portrait->setFixedWidth(90);
    detailsPersonnage = texte("Sélectionnez un personnage."); detailsPersonnage->setAlignment(Qt::AlignTop);
    pDetailLayout->addWidget(portrait); pDetailLayout->addWidget(detailsPersonnage,1);
    pScroll->setWidget(pDetail); pLayout->addWidget(pScroll,1);
    onglets->addTab(pagePerso,"Personnages");

    auto* media = new QWidget;
    auto* mLayout = new QVBoxLayout(media);
    video = new QVideoWidget;
    video->setMinimumHeight(125); video->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    mLayout->addWidget(video,1);
    etatVideo = texte("Bande-annonce : sélectionnez un manga."); mLayout->addWidget(etatVideo);
    auto* vActions = new QHBoxLayout;
    auto* vPlay = bouton("Lire vidéo",vActions);
    auto* vPause = bouton("Pause",vActions);
    auto* vStop = bouton("Arrêter",vActions);
    mLayout->addLayout(vActions);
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
    division->addWidget(fiche);
    division->setStretchFactor(0, 3); division->setStretchFactor(1, 2);
    racine->addWidget(division,1);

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
        int index=preferences().value("position",2).toInt();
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
    changerDisposition(qBound(0,prefs.value("position",2).toInt(),3));
    statusBar()->showMessage("Ouvrez un catalogue JSON.");
    appliquerTheme(theme->isChecked());
}
void InterfaceGraphique::appliquerTheme(bool sombre) {
    auto pref=preferences();
    pref.setValue("themeSombre",sombre);
    if(sombre) {
        setStyleSheet(R"(
            QWidget { background:#111827; color:#e5edf7; font-size:13px; }
            QMainWindow { background:#111827; }
            QToolBar { background:#0b1220; border:0; padding:7px; spacing:3px; }
            QToolButton { background:transparent; color:#dbeafe; border:none; padding:10px 12px; text-align:left; }
            QToolButton:hover, QToolButton:checked { background:#263950; border-radius:6px; }
            QLabel#brand { color:#67e8c9; font-size:12px; font-weight:bold; letter-spacing:2px; }
            QLabel#heading { font-size:28px; font-weight:bold; color:#f2f7ff; }
            QLabel#ficheTitre { font-size:20px; font-weight:bold; padding:4px; color:#f2f7ff; }
            QLabel#secondary { color:#a9bcd0; }
            QWidget#detail { background:#182538; border:1px solid #33465f; border-radius:8px; }
            QLabel#cover { background:#0b1422; border:1px solid #31445b; color:#aec2db; border-radius:8px; }
            QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox, QTextEdit, QAbstractItemView { background:#1d2b40; color:#edf5ff; border:1px solid #415672; border-radius:5px; padding:6px; }
            QComboBox QAbstractItemView { selection-background-color:#23685e; selection-color:white; }
            QPushButton { background:#25374e; color:#eaf3ff; border:1px solid #435b77; border-radius:6px; padding:7px 10px; }
            QPushButton:hover, QPushButton:checked { background:#245d57; border-color:#5ce0bf; }
            QPushButton:disabled { color:#77889b; background:#172334; border-color:#314156; }
            QPushButton#primary { background:#42d9b4; color:#092b28; border-color:#42d9b4; font-weight:bold; }
            QTableWidget { background:#182538; alternate-background-color:#1c2c40; border:1px solid #33465f; gridline-color:#30425a; selection-background-color:#23685e; selection-color:#ffffff; }
            QListWidget { background:#111827; border:0; }
            QListWidget::item { background:#1c2c40; color:#eaf3ff; border:1px solid #354861; border-radius:8px; padding:4px; }
            QListWidget::item:selected { background:#245d57; border-color:#67e8c9; color:white; }
            QHeaderView::section { background:#24364d; color:#dceafa; border:0; padding:7px; font-weight:bold; }
            QTabBar::tab { padding:7px 10px; background:#24364d; color:#c1d4e8; }
            QTabBar::tab:selected { background:#182538; color:#67e8c9; font-weight:bold; }
            QTabWidget::pane { border:1px solid #33465f; }
            QScrollArea { border:1px solid #33465f; }
            QCheckBox { spacing:6px; }
            QScrollBar:vertical { background:#172334; width:12px; }
            QScrollBar::handle:vertical { background:#506580; min-height:24px; border-radius:5px; }
            QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height:0; }
        )");
        return;
    }
    setStyleSheet(R"(
        QWidget { background:#f4f6fa; color:#17283e; font-size:13px; }
        QMainWindow { background:#f4f6fa; }
        QToolBar { background:#17283e; border:0; padding:7px; spacing:3px; }
        QToolButton { background:transparent; color:#eaf1fa; border:none; padding:9px 12px; text-align:left; }
        QToolButton:hover, QToolButton:checked { background:#304a65; border-radius:5px; }
        QLabel#brand { color:#23867d; font-size:13px; font-weight:bold; letter-spacing:2px; }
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
    fichier=QFileInfo(nom).absoluteFilePath(); idSelection=-1; page=0;
    top5=false; modePersonnages=false;
    chargerProfils();
    recherche->clear(); actualiser();
    statusBar()->showMessage("Catalogue : "+QDir::toNativeSeparators(fichier));
    return true;
}

void InterfaceGraphique::actualiser() {
    if(chargement) return;
    chargement=true;
    titrePage->setText(modePersonnages?"Recherche de personnages":top5?"Top 5 mangas":"Catalogue");
    recherche->setPlaceholderText(modePersonnages?"Rechercher un personnage...":"Rechercher un titre ou un ID...");
    const QString mot=recherche->text().trimmed();
    resultats=bibliotheque.rechercherParTitre("");
    // Rechercher les titres et personnages sans discrimination de casse.
    resultats.erase(std::remove_if(resultats.begin(),resultats.end(),[&](const Manga& m){
        if(filtre->isChecked() && (!m.getScore() || *m.getScore()<scoreMinimum->value())) return true;
        if(top5 && !m.getScore()) return true;
        if(mot.isEmpty()) return false;
        if(modePersonnages) {
            for(const auto& p:m.getPersonnages()) if(q(p.getNom()).contains(mot,Qt::CaseInsensitive)) return false;
            return true;
        }
        bool idNumerique=false; int ident=mot.toInt(&idNumerique);
        if(idNumerique) return m.getId()!=ident && !q(m.getTitre()).contains(mot,Qt::CaseInsensitive);
        return !q(m.getTitre()).contains(mot,Qt::CaseInsensitive) && !q(m.getTitreOriginal()).contains(mot,Qt::CaseInsensitive);
    }),resultats.end());
    auto cmpTitre=[](const Manga& a,const Manga& b){ int c=QString::compare(q(a.getTitre()),q(b.getTitre()),Qt::CaseInsensitive); return c==0?a.getId()<b.getId():c<0; };
    std::sort(resultats.begin(),resultats.end(),[&](const Manga& a,const Manga& b){
        int choix=top5?4:tri->currentIndex();
        if(choix==3) return a.getId()<b.getId();
        if(choix==1 || choix==4) { if(a.getScore()!=b.getScore()) return a.getScore().value_or(-1)>b.getScore().value_or(-1); }
        if(choix==2 && a.getChapitres()!=b.getChapitres()) return a.getChapitres().value_or(-1)>b.getChapitres().value_or(-1);
        return cmpTitre(a,b);
    });
    if(top5 && resultats.size()>5) resultats.erase(resultats.begin()+5,resultats.end());
    int total=int(resultats.size()), pages=std::max(1,(total+taillePage-1)/taillePage);
    page=qBound(0,page,pages-1);
    compteur->setText(QString("%1 résultat(s) · %2 mangas").arg(total).arg(bibliotheque.nombreMangas()));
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
        if(miniature.isNull()) miniature=vignetteOriginale(m);
        auto* carte=new QListWidgetItem(QIcon(miniature),titre+"\n"+nombre(m.getScore())+" / 10",galerie);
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
    detailsPersonnage->setText(QString("%1\nÂge : %2 • Taille : %3 cm\nRôle : %4\n%5\nCapacités : %6")
        .arg(q(p->getNom()),nombre(p->getAge()),nombre(p->getTaille()),connu(p->getRole()),connu(p->getDescription()),joindre(p->getCapacites())));
    auto chemin=cheminMedia(p->getImage(),TypeMedia::Image);
    if(!chemin.isEmpty()) imagePortrait.load(chemin);
    redimensionnerImages();
}
void InterfaceGraphique::redimensionnerImages() {
    if(imageCouverture.isNull()) {
        const auto* m=bibliotheque.rechercherParId(idSelection);
        if(!m) { couverture->setPixmap(QPixmap()); couverture->setText("Couverture non disponible"); }
        else couverture->setPixmap(vignetteOriginale(*m).scaled(qMax(60,couverture->width()-10),qMax(100,couverture->height()-6),Qt::KeepAspectRatio,Qt::SmoothTransformation));
    }
    else couverture->setPixmap(imageCouverture.scaled(qMax(60,couverture->width()-10),qMax(100,couverture->height()-6),Qt::KeepAspectRatio,Qt::SmoothTransformation));
    if(imagePortrait.isNull()) { portrait->setPixmap(QPixmap()); portrait->setText("Sans portrait"); }
    else portrait->setPixmap(imagePortrait.scaled(86,110,Qt::KeepAspectRatio,Qt::SmoothTransformation));
}
void InterfaceGraphique::resizeEvent(QResizeEvent* event) { QMainWindow::resizeEvent(event); if(couverture && portrait) redimensionnerImages(); }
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
    auto* age=new QSpinBox; age->setRange(-1,10000); age->setSpecialValueText("Inconnu"); age->setValue(ancien?ancien->getAge().value_or(-1):-1);
    auto* taille=new QDoubleSpinBox; taille->setRange(-1,100000); taille->setSpecialValueText("Inconnue"); taille->setValue(ancien?ancien->getTaille().value_or(-1):-1);
    auto* role=new QLineEdit(ancien?q(ancien->getRole()):QString{});
    auto* description=new QTextEdit; description->setFixedHeight(75); description->setPlainText(ancien?q(ancien->getDescription()):QString{});
    auto* capacites=new QLineEdit(ancien?joindre(ancien->getCapacites()):QString{});
    auto* image=new QLineEdit(ancien?q(ancien->getImage()):QString{});
    f->addRow("Identifiant",id); f->addRow("Nom *",nom); f->addRow("Âge",age); f->addRow("Taille (cm)",taille);
    f->addRow("Rôle",role); f->addRow("Description",description); f->addRow("Capacités (virgules)",capacites); f->addRow("Image relative",image);
    auto* boutons=new QDialogButtonBox(QDialogButtonBox::Save|QDialogButtonBox::Cancel); l->addWidget(boutons);
    connect(boutons,&QDialogButtonBox::rejected,&d,&QDialog::reject);
    connect(boutons,&QDialogButtonBox::accepted,&d,[&]{
        if(nom->text().trimmed().isEmpty() || (ajout && m->rechercherPersonnageParId(id->value()))) { QMessageBox::warning(&d,"Données invalides","Nom obligatoire et identifiant unique dans ce manga."); return; }
        if(taille->value()<0 && taille->value()!=-1) { QMessageBox::warning(&d,"Taille","Saisir -1 ou une valeur positive."); return; }
        d.accept();
    });
    if(d.exec()!=QDialog::Accepted) return;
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
    addToolBar(zones[index],navigation); auto pref=preferences(); pref.setValue("position",index);
}
void InterfaceGraphique::basculerPleinEcran() {
    if(isFullScreen()) showNormal(); else showFullScreen();
    pleinEcran->setChecked(isFullScreen());
}
void InterfaceGraphique::statistiques() {
    auto mangas=bibliotheque.rechercherParTitre("");
    double somme=0; int notes=0, nbPers=0; std::map<std::string,int> genres;
    for(const auto& m:mangas) { if(m.getScore()) { somme+=*m.getScore(); ++notes; } nbPers+=int(m.getPersonnages().size()); for(const auto& g:m.getGenres()) ++genres[g]; }
    std::vector<std::pair<std::string,int>> classement(genres.begin(),genres.end());
    std::sort(classement.begin(),classement.end(),[](const auto& a,const auto& b){ return a.second==b.second?a.first<b.first:a.second>b.second; });
    QString contenu=QString("Mangas : %1\nPersonnages : %2\nScore moyen : %3\n\nGenres les plus présents :\n").arg(qulonglong(mangas.size())).arg(nbPers).arg(notes?QString::number(somme/notes,'f',2):"Inconnu");
    for(size_t i=0;i<std::min(size_t(5),classement.size());++i) contenu+=q(classement[i].first)+" : "+QString::number(classement[i].second)+"\n";
    if(classement.empty()) contenu+="Aucun genre renseigné.";
    QMessageBox::information(this,"Statistiques du catalogue",contenu);
}
