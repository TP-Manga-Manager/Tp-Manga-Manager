#ifndef MANGA_H
#define MANGA_H

#include <string>
#include <vector>
#include <optional>
#include "Personnage.h"

using namespace std;

// Ressources de l'etape 6 : uniquement leurs chemins et parametres.
struct Media
{
    string couverture;
    string bandeAnnonce;
    string audio;
    bool audioActif = true;
    int volume = 70;
};

class Manga
{
private:
    int id;
    string titre;
    optional<int> chapitres;
    optional<double> score;

    string titreOriginal;
    vector<string> titresAlternatifs;
    string auteur;
    string datePublication;
    string statut;
    string synopsis;
    vector<string> genres;
    Media media;
    vector<Personnage> personnages;

public:
    Manga();
    Manga(int id, string titre, optional<int> chapitres,
          optional<double> score);

    int getId() const;
    string getTitre() const;
    optional<int> getChapitres() const;
    optional<double> getScore() const;

    void setTitre(string titre);
    void setChapitres(optional<int> chapitres);
    void setScore(optional<double> score);

    void setInformationsComplementaires(
        string titreOriginal, vector<string> titresAlternatifs,
        string auteur, string datePublication, string statut,
        string synopsis, vector<string> genres);
    void setMedia(const Media& media);
    void setPersonnages(const vector<Personnage>& personnages);

    const string& getTitreOriginal() const;
    const vector<string>& getTitresAlternatifs() const;
    const string& getAuteur() const;
    const string& getDatePublication() const;
    const string& getStatut() const;
    const string& getSynopsis() const;
    const vector<string>& getGenres() const;
    const Media& getMedia() const;
    bool ajouterPersonnage(const Personnage& personnage);
    bool modifierPersonnage(const Personnage& personnage);
    bool supprimerPersonnage(int idPerso);
    const vector<Personnage>& getPersonnages() const;
    const Personnage* rechercherPersonnageParId(int idPerso) const;
    void afficherPersonnages() const;

    void afficherInformations() const;
    void afficherFicheComplete() const;
};
#endif
