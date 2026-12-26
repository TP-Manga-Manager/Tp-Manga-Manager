#include "MediaService.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <system_error>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#else
#include <cstdlib>
#include <spawn.h>
#include <sys/wait.h>
extern char** environ;
#endif

using namespace std;
namespace fs = std::filesystem;

static bool extensionAutorisee(string ext, TypeMedia type)
{
    transform(ext.begin(), ext.end(), ext.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    switch (type)
    {
        case TypeMedia::Image:
            return ext == ".png" || ext == ".jpg" || ext == ".jpeg" ||
                   ext == ".bmp" || ext == ".webp" || ext == ".gif";
        case TypeMedia::Video:
            return ext == ".mp4" || ext == ".avi" || ext == ".mkv" ||
                   ext == ".mov" || ext == ".webm";
        case TypeMedia::Audio:
            return ext == ".mp3" || ext == ".wav" || ext == ".wma";
    }
    return false;
}

bool MediaService::verifier(const string& chemin, TypeMedia type, fs::path& resultat)
{
    resultat.clear();
    if (chemin.empty())
    {
        cout << "Aucun fichier media renseigne pour ce manga.\n";
        return false;
    }
    try
    {
        fs::path relatif = fs::u8path(chemin);
        if (relatif.is_absolute() || relatif.has_root_name() ||
            relatif.has_root_directory() || chemin.find('"') != string::npos ||
            chemin.find('\0') != string::npos)
        {
            cout << "Chemin refuse : utiliser un chemin relatif au projet.\n";
            return false;
        }

        // Ne pas permettre de sortir du dossier de travail, meme via un lien.
        fs::path racine = fs::canonical(fs::current_path());
        fs::path cible = fs::weakly_canonical(racine / relatif);
        fs::path dansProjet = cible.lexically_relative(racine);
        if (dansProjet.empty() || dansProjet == "." ||
            *dansProjet.begin() == ".." || dansProjet.is_absolute())
        {
            cout << "Chemin refuse : le media doit rester dans le projet.\n";
            return false;
        }

        if (!extensionAutorisee(cible.extension().u8string(), type))
        {
            cout << "Format de media non pris en charge.\n";
            return false;
        }
        if (!fs::is_regular_file(cible))
        {
            cout << "Fichier media introuvable : " << chemin
                 << "\nRetour au menu possible.\n";
            return false;
        }
        resultat = cible;
        return true;
    }
    catch (const fs::filesystem_error& e)
    {
        cout << "Impossible d'acceder au media : " << e.code().message() << '\n';
        return false;
    }
}

bool MediaService::ouvrir(const string& chemin, TypeMedia type)
{
    fs::path fichier;
    if (!verifier(chemin, type, fichier))
        return false;

#ifdef _WIN32
    // Pas de system() ni de commande construite depuis le JSON.
    // Windows choisit le lecteur associe au format.
    HINSTANCE retour = ShellExecuteW(nullptr, L"open", fichier.c_str(),
                                     nullptr, nullptr, SW_SHOWNORMAL);
    if (reinterpret_cast<INT_PTR>(retour) <= 32)
    {
        cout << "Impossible d'ouvrir le fichier. Verifiez le lecteur par defaut.\n";
        return false;
    }
    cout << "Media ouvert dans le lecteur externe : " << chemin << '\n';
    return true;
#else
#ifndef __APPLE__
    if (!getenv("DISPLAY") && !getenv("WAYLAND_DISPLAY"))
    {
        cout << "Fichier media disponible : " << chemin
             << "\nOuverture graphique indisponible dans ce terminal.\n";
        return false;
    }
#endif
#ifdef __APPLE__
    string lecteur = "open";
#else
    string lecteur = "xdg-open";
#endif
    string nom = fichier.u8string();
    char* argv[] = {lecteur.data(), nom.data(), nullptr};
    pid_t pid;
    if (posix_spawnp(&pid, lecteur.c_str(), nullptr, nullptr, argv, environ) != 0)
    {
        cout << "Lecteur externe indisponible.\n";
        return false;
    }
    int statut = 0;
    if (waitpid(pid, &statut, 0) < 0 || !WIFEXITED(statut) || WEXITSTATUS(statut) != 0)
    {
        cout << "Le lecteur externe n'a pas pu ouvrir ce fichier.\n";
        return false;
    }
    cout << "Media transmis au lecteur externe : " << chemin << '\n';
    return true;
#endif
}
