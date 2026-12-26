// Outil independant de l'application, utilise une seule fois pour l'etape 6.
// L'ancien fichier mangas.json reste intact.
#include "json.hpp"
#include <fstream>
#include <iostream>
#include <filesystem>

using json = nlohmann::json;
using namespace std;

static void ajouterSiAbsent(json& objet, const string& cle, const json& valeur)
{
    if (!objet.contains(cle))
        objet[cle] = valeur;
}

static void completerSiInconnu(json& objet, const string& cle, const json& valeur)
{
    if (!objet.contains(cle) || objet[cle].is_null() ||
        (objet[cle].is_string() && objet[cle].get<string>().empty()) ||
        (objet[cle].is_array() && objet[cle].empty()))
        objet[cle] = valeur;
}

int main()
{
    const string source = "mangas.json";
    const string destination = "mangas_enrichis.json";
    if (filesystem::exists(destination))
    {
        cerr << "Le fichier " << destination
             << " existe deja. Il n'a pas ete modifie.\n";
        return 1;
    }

    try
    {
        ifstream fichier(source);
        if (!fichier)
        {
            cerr << "Impossible d'ouvrir " << source << '\n';
            return 1;
        }
        json document = json::parse(fichier);
        if (!document.is_object() || !document.contains("data") ||
            !document["data"].is_array())
        {
            cerr << "Tableau data absent ou invalide.\n";
            return 1;
        }

        int nombre = 0;
        for (auto& m : document["data"])
        {
            if (!m.is_object())
                continue;

            // Conserver les donnees existantes, y compris les clefs supplementaires.
            ajouterSiAbsent(m, "original_title",
                            m.contains("title_japanese") ? m["title_japanese"] : json(nullptr));
            ajouterSiAbsent(m, "alternative_titles",
                            m.contains("title_synonyms") ? m["title_synonyms"] : json::array());
            ajouterSiAbsent(m, "author", nullptr);
            ajouterSiAbsent(m, "date", nullptr);
            ajouterSiAbsent(m, "status", nullptr);
            ajouterSiAbsent(m, "synopsis", nullptr);
            ajouterSiAbsent(m, "genres", json::array());
            ajouterSiAbsent(m, "chapters", nullptr);
            ajouterSiAbsent(m, "score", nullptr);

            if (!m.contains("media") || m["media"].is_null())
                m["media"] = json::object();
            if (m["media"].is_object())
            {
                ajouterSiAbsent(m["media"], "cover", nullptr);
                ajouterSiAbsent(m["media"], "trailer", nullptr);
                ajouterSiAbsent(m["media"], "audio",
                                {{"file", nullptr}, {"enabled", true}, {"volume", 70}});
            }
            ajouterSiAbsent(m, "characters", json::array());
            // Exemple concret issu du guide fourni par l'enseignant.
            // Les informations non fournies restent nulles, sans invention.
            if (m.contains("mal_id") && m["mal_id"] == 2 &&
                m.contains("title") && m["title"] == "Berserk")
            {
                if (!m.contains("authors") || m["authors"].empty())
                    completerSiInconnu(m, "author", "Kentaro Miura");
                completerSiInconnu(m, "genres", json::array({"Dark Fantasy", "Action"}));
                completerSiInconnu(m, "status", "Publishing");
                // ID 1 est local au manga, comme dans l'exemple pedagogique.
                completerSiInconnu(m, "characters", json::array({
                    {{"id", 1}, {"name", "Guts"}, {"age", nullptr},
                     {"height", nullptr}, {"role", "Protagoniste"},
                     {"description", nullptr}, {"abilities", json::array()},
                     {"image", nullptr}}
                }));
            }
            ++nombre;
        }

        // Ecriture d'une nouvelle copie, jamais ecrasement de mangas.json.
        ofstream sortie(destination);
        if (!sortie)
        {
            cerr << "Impossible de creer la copie enrichie.\n";
            return 1;
        }
        sortie << document.dump(4) << '\n';
        sortie.close();
        if (!sortie)
        {
            cerr << "Echec d'ecriture. L'original est intact.\n";
            return 1;
        }
        cout << nombre << " enregistrements enrichis dans " << destination << ".\n"
             << "Le fichier original n'a pas ete modifie.\n";
        return 0;
    }
    catch (const exception& e)
    {
        cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }
}
