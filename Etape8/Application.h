#ifndef APPLICATION_H
#define APPLICATION_H

#include "Bibliotheque.h"
#include "AudioService.h"

class Application
{
private:
    Bibliotheque bibliotheque;
    AudioService piste;
    AudioService ambiance{true};
    void menuAudio(AudioService& lecteur);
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
    void galerie();
    void demonstration();
    void ajouter();
    void modifier();
    void supprimer();
    int lireEntier();
    double lireScore();

public:
    int executer(const string& nomFichier = "mangas.json");
};
#endif
