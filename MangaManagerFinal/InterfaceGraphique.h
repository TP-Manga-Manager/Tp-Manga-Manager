#ifndef INTERFACE_GRAPHIQUE_H
#define INTERFACE_GRAPHIQUE_H

#include <QMainWindow>
#include <QPixmap>
#include <QString>
#include <QByteArray>
#include "ProfilLecture.h"
#include <vector>
#include "Bibliotheque.h"

class QAudioOutput;
class QFrame;
class QScrollArea;
class QHBoxLayout;
class QMediaPlayer;
class QVideoWidget;
class QTableWidget;
class QListWidget;
class QStackedWidget;
class QLabel;
class QLineEdit;
class QComboBox;
class QDoubleSpinBox;
class QSpinBox;
class QCheckBox;
class QPushButton;
class QTabWidget;
class QToolBar;
class QAction;
class QResizeEvent;

// Le modele et la sauvegarde de l'etape 12 sont reutilises sans changement.
class InterfaceGraphique : public QMainWindow {
public:
    explicit InterfaceGraphique(QWidget* parent = nullptr);
    bool ouvrirCatalogue(const QString& fichier, bool silencieux = false);
    void actualiser();
    bool capturerDemonstration(const QString& dossier);
    bool testerInterface(const QString& rapport);
protected:
    void resizeEvent(QResizeEvent* event) override;
private:
    Bibliotheque bibliotheque;
    QString fichier;
    int idSelection = -1;
    int idAudio = -1;
    int page = 0;
    int taillePage = 12;
    bool top5 = false;
    bool modePersonnages = false;
    bool chargement = false;

    QToolBar* navigation = nullptr;
    QLabel *titrePage, *compteur, *indicateurPage, *titreFiche, *couverture = nullptr, *resume;
    QLabel *detailsPersonnage, *portrait = nullptr, *etatAudio, *etatVideo;
    QLineEdit* recherche;
    QComboBox* tri;
    QComboBox* genre = nullptr;
    QFrame* banniere = nullptr;
    QLabel *heroTitre = nullptr, *heroMeta = nullptr, *heroResume = nullptr, *heroImage = nullptr;
    QPushButton* sourceAffiche = nullptr;
    QHBoxLayout* cartesPersonnages = nullptr;
    QScrollArea* defilement = nullptr;
    void actualiserBanniere(const Manga* manga);
    void importerAffiches();
    QDoubleSpinBox* scoreMinimum;
    QCheckBox *filtre, *sonActif, *pisteActive;
    QSpinBox *volumeGlobal, *volumePiste;
    QTableWidget *table, *personnages;
    QListWidget* galerie = nullptr;
    QStackedWidget* vuesCatalogue = nullptr;
    QPushButton *precedent, *suivant, *modifier, *supprimer;
    QTabWidget* onglets;
    QPixmap imageCouverture, imagePortrait;
    QMediaPlayer *lecteurAudio, *lecteurVideo;
    QAudioOutput *sortieAudio, *sortieVideo;
    QVideoWidget* video;
    QAction* pleinEcran;
    std::vector<Manga> resultats;

    void construire();
    void afficherFiche(int id);
    void afficherPersonnage();
    void redimensionnerImages();
    void arreterMedias();
    void actualiserVolume();
    void jouerAudio();
    void jouerVideo();
    void enregistrer(Bibliotheque& proposition, int id, const QString& message);
    void editerManga(bool ajout);
    void supprimerManga();
    void editerPersonnage(bool ajout);
    void supprimerPersonnage();
    void changerDisposition(int index);
    void statistiques();
    void enrichirCatalogue();
    void ouvrirAmbiance();
    void actualiserAmbiance();
    QMediaPlayer* lecteurAmbiance = nullptr;
    QAudioOutput* sortieAmbiance = nullptr;
    int volumeAmbiance = 25;

    // Extension : stockage séparé pour chaque fichier catalogue.
    GestionProfils gestionProfils;
    QString fichierProfils;
    QByteArray sourceProfils;
    bool sourceProfilsExiste = false;
    bool profilsDisponibles = false;
    QPushButton *boutonFavori = nullptr, *boutonLecture = nullptr;
    QLabel* etiquetteProfil = nullptr;
    void chargerProfils();
    bool sauverProfils(const GestionProfils& proposition);
    void actualiserLecture();
    void basculerFavori();
    void saisirLecture();
    void espaceLecture();
    void basculerPleinEcran();
    void appliquerTheme(bool sombre);
};

#endif
