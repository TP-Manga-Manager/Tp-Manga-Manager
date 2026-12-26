#include "JsonManager.h"
#include "json.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <chrono>
#include <stdexcept>
#include <system_error>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace fs = std::filesystem;
using namespace std;
using json = nlohmann::json;

static string lire(const fs::path& chemin)
{
    ifstream f(chemin, ios::binary);
    if (!f) throw runtime_error("Lecture impossible : " + chemin.u8string());
    ostringstream contenu;
    contenu << f.rdbuf();
    if (f.bad() || contenu.bad()) throw runtime_error("Lecture incomplete.");
    return contenu.str();
}

static void ecrire(const fs::path& chemin, const string& contenu)
{
    ofstream f(chemin, ios::binary | ios::trunc);
    if (!f) throw runtime_error("Ouverture en ecriture impossible : " + chemin.u8string());
    f.write(contenu.data(), static_cast<streamsize>(contenu.size()));
    f.flush();
    f.close();
    if (!f) throw runtime_error("Ecriture incomplete (permissions ou espace disque).");
}

static void remplacer(const fs::path& source, const fs::path& cible)
{
#ifdef _WIN32
    // Pas de suppression de la cible : Windows assure le remplacement.
    if (!MoveFileExW(source.c_str(), cible.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        throw system_error(static_cast<int>(GetLastError()), system_category(),
                           "Remplacement impossible");
#else
    // Meme dossier => meme systeme de fichiers. rename remplace atomiquement.
    fs::rename(source, cible);
#endif
}

bool JsonManager::enregistrer(const string& fichier, const string& sourceAttendue,
                              const string& nouveauJson, string& erreur)
{
    // Temporaire dans le dossier de la cible. Un dossier reserve son nom
    // sans ecraser de temporaire cree par une autre instance.
    fs::path travail;
    bool reserve = false;
    try
    {
        fs::path cible = fs::u8path(fichier);
        if (!fs::is_regular_file(cible) || fs::is_symlink(cible))
            throw runtime_error("Le fichier cible doit etre un fichier normal.");
        if (lire(cible) != sourceAttendue)
            throw runtime_error("Le JSON a change depuis son chargement. Rechargez-le.");
        fs::path sauvegarde = cible;
        sauvegarde += ".bak";
        auto instant = chrono::steady_clock::now().time_since_epoch().count();
        for (int i = 0; i < 64; ++i)
        {
            travail = cible.parent_path() /
                      (".manga-sauvegarde-" + to_string(instant) + "-" + to_string(i));
            if (fs::create_directory(travail))
            {
                reserve = true;
                break;
            }
        }
        if (!reserve) throw runtime_error("Impossible de reserver un dossier temporaire.");

        fs::path temporaire = travail / "catalogue.tmp";
        fs::path copie = travail / "precedent.tmp";
        ecrire(temporaire, nouveauJson);
        // Relire sur disque, comparer les octets et verifier le JSON.
        string verification = lire(temporaire);
        if (verification != nouveauJson || json::parse(verification) != json::parse(nouveauJson))
            throw runtime_error("Verification du fichier temporaire echouee.");
        ecrire(copie, sourceAttendue);
        if (lire(copie) != sourceAttendue)
            throw runtime_error("Verification de la copie de secours echouee.");

        // Ne remplacer ni sauvegarde ni fichier principal si une modification
        // externe est deja visible. Ne pas utiliser deux instances en parallele.
        if (lire(cible) != sourceAttendue)
            throw runtime_error("Le JSON a change pendant la sauvegarde. Rechargez-le.");

        remplacer(copie, sauvegarde);
        remplacer(temporaire, cible);
        error_code ec;
        fs::remove(travail, ec);
        return true;
    }
    catch (const exception& e)
    {
        erreur = e.what();
        if (reserve)
        {
            error_code ec;
            fs::remove_all(travail, ec);
        }
        return false;
    }
}
