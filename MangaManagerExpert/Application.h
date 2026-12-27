#ifndef APPLICATION_H
#define APPLICATION_H

#include "Bibliotheque.h"
#include "AudioService.h"
#include "InterfaceConsole.h"

class Application
{
private:
    Bibliotheque bibliotheque;
    AudioService audio;
    AudioService ambiance{true};
    InterfaceConsole interface;
    string fichierActuel;

    void afficherMenu() const;
    void traiterChoixUtilisateur(int choix);
    void menuRecherche();
    void menuTri();
    void menuGestion();
    void menuParametres();
    void filtrerScore();
    void consulterDetails();
    void menuMedia(const Manga& manga);
    void menuAudio(AudioService& lecteur);
    void galerie();
    void demonstration();
    void menuPersonnages(const Manga& manga);
    void rechercherPersonnage();
    void ajouter();
    void modifier();
    void supprimer();
    void modifierInformations();
    void menuGestionPersonnages();
    void ajouterPersonnage(int mangaId);
    void modifierPersonnage(int mangaId);
    void supprimerPersonnage(int mangaId);
    bool enregistrer(Bibliotheque& brouillon);
    int lireEntier();
    int lireChoixPrincipal();
    void menuAffichage();
    void menuDisposition();
    double lireScore();

public:
    int executer(const string& nomFichier = "mangas.json");
};
#endif
