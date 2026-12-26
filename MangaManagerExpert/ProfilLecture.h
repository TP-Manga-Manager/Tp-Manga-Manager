#ifndef PROFIL_LECTURE_H
#define PROFIL_LECTURE_H
#include <map>
#include <set>
#include <string>
#include <vector>
#include <optional>
#include "Manga.h"

// Les données personnelles sont indépendantes du catalogue partagé.
struct ProfilLecture {
    std::string nom;
    std::vector<std::string> genres;
    std::set<int> favoris;
    std::map<int,int> chapitresLus;
};
struct SuggestionLecture {
    int id;
    double pertinence;
    int genresCommuns;
};
class GestionProfils {
public:
    GestionProfils();
    std::vector<ProfilLecture> profils;
    size_t actif = 0;
    ProfilLecture& courant();
    const ProfilLecture& courant() const;
    bool ajouter(const std::string& nom);
    bool suivre(const Manga& manga, int chapitre);
    std::optional<double> progression(const Manga& manga) const;
    std::vector<SuggestionLecture> recommander(const std::vector<Manga>& catalogue) const;
    std::string serialiser() const;
    // En cas d'erreur, conserve l'état actuel.
    bool charger(const std::string& contenu, std::string& erreur);
};
#endif
