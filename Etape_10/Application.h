#ifndef APPLICATION_H
#define APPLICATION_H

#include "Bibliotheque.h"
#include "AudioService.h"

class Application
{
private:
    Bibliotheque bibliotheque;
    AudioService audio;
    AudioService ambiance{true};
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
    int lireEntier();
    int lireChoixPrincipal();
    void menuAffichage();
    double lireScore();

public:
    int executer(const string& nomFichier = "mangas.json");
};
#endif
