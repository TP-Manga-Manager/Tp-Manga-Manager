#ifndef API_MANGA_H
#define API_MANGA_H
#include "Manga.h"
#include <string>
#include <optional>
#include <vector>

// Liste blanche des métadonnées : pas d'images, de synopsis ni de pistes distantes.
struct DonneesApi {
    int id=0;
    std::string titre;
    std::string original;
    std::vector<std::string> alternatives;
    std::string auteur;
    std::string date;
    std::string statut;
    std::vector<std::string> genres;
    std::optional<int> chapitres;
    std::optional<double> score;
};
class ApiManga {
public:
    static bool lire(const std::string& reponse,int idAttendu,DonneesApi& sortie,std::string& erreur);
    static std::string serialiser(const DonneesApi& data);
    static bool lireCache(const std::string& contenu,int idAttendu,DonneesApi& sortie,std::string& erreur);
    static bool titreCorrespond(const Manga& manga,const DonneesApi& data);
    // Ne remplit que les informations manquantes ; renvoie le nombre de champs ajoutés.
    static int enrichir(Manga& manga,const DonneesApi& data);
};
#endif
