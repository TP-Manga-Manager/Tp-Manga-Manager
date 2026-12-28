#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H

#include <vector>
#include <string>
#include "Manga.h"

using namespace std;

class Bibliotheque
{
private:
    vector<Manga> mangas;
    // Conserver la source pour verifier les conflits et les champs non modelises.
    string sourceJson;
    string fichierCharge;
    bool enregistrementsIgnores = false;

public:
    const vector<Manga>& catalogue() const { return mangas; }
    bool charger(const string& nomFichier);

    bool sauvegarder();
    bool ajouterManga(const Manga& manga);
    bool supprimerManga(int id);

    vector<Manga> rechercherParMotCle(const string& titre) const;
    Manga* rechercherParId(int id);
    void rechercherPersonnageGlobal(const string& nom) const;

    void trierParId();
    void trierParTitre();
    void trierParChapitres();
    void trierParScore();
    void trierMultiCriteres();
    vector<Manga> filtrerParScore(double scoreMinimal) const;

    void afficher() const;
    void afficherTop5() const;
    int nombreMangas() const;
};
#endif
