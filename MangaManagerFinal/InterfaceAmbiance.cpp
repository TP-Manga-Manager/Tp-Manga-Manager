#include "InterfaceGraphique.h"
#include "MediaService.h"
#include <QtWidgets>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QSettings>
#include <QUrl>
#include <filesystem>

void InterfaceGraphique::actualiserAmbiance() {
    if(!sortieAmbiance) return;
    sortieAmbiance->setMuted(!sonActif->isChecked());
    sortieAmbiance->setVolume(float(volumeGlobal->value()*volumeAmbiance)/10000.f);
}
void InterfaceGraphique::ouvrirAmbiance() {
    QDialog d(this); d.setWindowTitle("Musique de fond");
    auto* l=new QVBoxLayout(&d);
    auto* titre=new QLabel("Ambiance de lecture · piste originale");
    titre->setWordWrap(true); l->addWidget(titre);
    auto* info=new QLabel("Indépendante des médias du manga. Continue en parcourant le catalogue.");
    info->setWordWrap(true); l->addWidget(info);
    auto* etat=new QLabel; l->addWidget(etat);
    auto* ligne=new QHBoxLayout;
    auto* lecture=new QPushButton("Lecture / reprise");
    auto* pause=new QPushButton("Pause");
    auto* arret=new QPushButton("Arrêt");
    ligne->addWidget(lecture); ligne->addWidget(pause); ligne->addWidget(arret);
    l->addLayout(ligne);
    auto* volume=new QSpinBox; volume->setRange(0,100); volume->setSuffix(" %"); volume->setValue(volumeAmbiance);
    auto* f=new QFormLayout; f->addRow("Volume de l'ambiance",volume); l->addLayout(f);
    auto* fermer=new QPushButton("Fermer"); l->addWidget(fermer);
    auto afficher=[&]{
        etat->setText(lecteurAmbiance->playbackState()==QMediaPlayer::PlayingState?"En lecture (en boucle)":
            lecteurAmbiance->playbackState()==QMediaPlayer::PausedState?"En pause":"À l'arrêt");
        if(!sonActif->isChecked()) etat->setText(etat->text()+" · son global coupé");
    };
    connect(lecture,&QPushButton::clicked,&d,[&]{
        std::filesystem::path chemin;
        if(!MediaService::verifier("assets/audio/ambiance_lecture.mp3",TypeMedia::Audio,chemin)) {
            etat->setText("Piste d'ambiance introuvable."); return;
        }
        auto url=QUrl::fromLocalFile(QString::fromStdString(chemin.u8string()));
        if(lecteurAmbiance->source()!=url) lecteurAmbiance->setSource(url);
        lecteurAmbiance->play(); afficher();
    });
    connect(pause,&QPushButton::clicked,lecteurAmbiance,&QMediaPlayer::pause);
    connect(arret,&QPushButton::clicked,lecteurAmbiance,&QMediaPlayer::stop);
    connect(lecteurAmbiance,&QMediaPlayer::playbackStateChanged,&d,[&](auto){afficher();});
    connect(lecteurAmbiance,&QMediaPlayer::errorOccurred,&d,[&](QMediaPlayer::Error,const QString& e){etat->setText("Audio indisponible : "+e);});
    connect(volume,&QSpinBox::valueChanged,&d,[&](int v){
        volumeAmbiance=v; actualiserAmbiance();
        QSettings p("interface_graphique.ini",QSettings::IniFormat); p.setValue("volumeAmbiance",v);
    });
    connect(fermer,&QPushButton::clicked,&d,&QDialog::accept);
    afficher(); d.exec();
}
