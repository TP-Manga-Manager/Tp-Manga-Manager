#include "AudioService.h"
#include "MediaService.h"
#include <iostream>
#include <algorithm>
#include <filesystem>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>

// Deux alias fixes permettent de piloter les deux lecteurs separement.
// Les seuls chemins transmis ont ete valides par MediaService.
static bool commandeMCI(const std::wstring& commande)
{
    MCIERROR erreur = mciSendStringW(commande.c_str(), nullptr, 0, nullptr);
    if (erreur != 0)
    {
        std::cerr << "Erreur du lecteur audio Windows (code " << erreur << ").\n";
        return false;
    }
    return true;
}
#endif

using namespace std;

AudioService::~AudioService()
{
    fermer();
}

void AudioService::fermer()
{
#ifdef _WIN32
    if (ouverte)
    {
        mciSendStringW((L"stop " + alias).c_str(), nullptr, 0, nullptr);
        mciSendStringW((L"close " + alias).c_str(), nullptr, 0, nullptr);
    }
#endif
    ouverte = false;
    enPause = false;
}

// Detecter la fin naturelle de lecture, et liberer le fichier.
void AudioService::actualiserEtat()
{
#ifdef _WIN32
    if (ouverte)
    {
        wchar_t mode[64] = {};
        MCIERROR erreur = mciSendStringW((L"status " + alias + L" mode").c_str(), mode, 64, nullptr);
        if (erreur != 0)
        {
            cout << "Le lecteur n'est plus disponible.\n";
            fermer();
        }
        else if (std::wstring(mode) == L"stopped" && !enPause)
            fermer();
    }
#endif
}

void AudioService::selectionner(int id, const Media& media)
{
    if (idManga == id && chemin == media.audio)
        return; // Garder les reglages de la piste pendant la session.
    fermer();
    idManga = id;
    chemin = media.audio;
    pisteActive = media.audioActif;
    volumePiste = clamp(media.volume, 0, 100);
}

bool AudioService::appliquerVolume()
{
    if (!ouverte)
        return true;

#ifdef _WIN32
    // Echelle MCI : 0..1000. Les volumes de l'application sont 0..100.
    int effectif = sonGlobalActif && pisteActive ? volumeGlobal * volumePiste / 10 : 0;
    return commandeMCI(L"setaudio " + alias + L" volume to " + to_wstring(effectif));
#else
    return false;
#endif
}

void AudioService::jouer()
{
    actualiserEtat();
    if (!sonGlobalActif || !pisteActive)
    {
        cout << "Son desactive. Activez le son global et la piste.\n";
        return;
    }
    if (ouverte)
    {
        if (enPause)
            reprendre();
        else
            cout << "Cette piste est deja en lecture.\n";
        return;
    }

    filesystem::path fichier;
    if (!MediaService::verifier(chemin, TypeMedia::Audio, fichier))
        return;

#ifdef _WIN32
    // Le pilote MPEGVideo accepte les formats que le systeme sait decoder.
    // Un codec ou fichier illisible declenche une erreur explicite.
    if (!commandeMCI(L"open \"" + fichier.wstring() + L"\" type mpegvideo alias " + alias))
    {
        cout << "Piste illisible ou format non pris en charge par Windows.\n";
        return;
    }
    ouverte = true;
    if (!appliquerVolume() || !commandeMCI(L"play " + alias))
    {
        cout << "Impossible de demarrer la lecture audio.\n";
        fermer();
        return;
    }
    enPause = false;
    cout << "Lecture en cours : " << chemin << '\n';
#else
    cout << "Piste presente : " << chemin
         << "\nLecture audio native disponible dans la version Windows uniquement.\n";
#endif
}

void AudioService::pause()
{
    actualiserEtat();
    if (!ouverte || enPause)
    {
        cout << "Aucune piste en cours de lecture.\n";
        return;
    }
#ifdef _WIN32
    if (commandeMCI(L"pause " + alias))
    {
        enPause = true;
        cout << "Lecture en pause.\n";
    }
#endif
}

void AudioService::reprendre()
{
    actualiserEtat();
    if (!ouverte || !enPause)
    {
        cout << "Aucune piste en pause.\n";
        return;
    }
    if (!sonGlobalActif || !pisteActive)
    {
        cout << "Son desactive.\n";
        return;
    }
#ifdef _WIN32
    if (appliquerVolume() && commandeMCI(L"play " + alias))
    {
        enPause = false;
        cout << "Lecture reprise.\n";
    }
#endif
}

void AudioService::arreter()
{
    actualiserEtat();
    if (!ouverte)
    {
        cout << "Aucune piste active.\n";
        return;
    }
    fermer();
    cout << "Lecture arretee.\n";
}

void AudioService::basculerSonGlobal()
{
    sonGlobalActif = !sonGlobalActif;
    if (!sonGlobalActif)
        fermer();
    cout << "Son global : " << (sonGlobalActif ? "actif" : "desactive") << '\n';
}

void AudioService::basculerPiste()
{
    pisteActive = !pisteActive;
    if (!pisteActive)
        fermer();
    cout << "Piste : " << (pisteActive ? "active" : "desactivee") << '\n';
}

bool AudioService::setVolumeGlobal(int volume)
{
    if (volume < 0 || volume > 100)
    {
        cout << "Volume invalide : valeur attendue de 0 a 100.\n";
        return false;
    }
    int ancien = volumeGlobal;
    volumeGlobal = volume;
    if (!appliquerVolume())
    {
        volumeGlobal = ancien;
        cout << "Volume global inchange : le pilote a refuse le reglage.\n";
        return false;
    }
    return true;
}

bool AudioService::setVolumePiste(int volume)
{
    if (volume < 0 || volume > 100)
    {
        cout << "Volume invalide : valeur attendue de 0 a 100.\n";
        return false;
    }
    int ancien = volumePiste;
    volumePiste = volume;
    if (!appliquerVolume())
    {
        volumePiste = ancien;
        cout << "Volume de piste inchange : le pilote a refuse le reglage.\n";
        return false;
    }
    return true;
}

void AudioService::afficherEtat()
{
    actualiserEtat();
    cout << "\nPiste : " << (chemin.empty() ? "Non renseignee" : chemin) << '\n'
         << "Etat : " << (!ouverte ? "Arrete" : enPause ? "En pause" : "En lecture") << '\n'
         << "Son global : " << (sonGlobalActif ? "Actif" : "Desactive") << '\n'
         << "Piste : " << (pisteActive ? "Active" : "Desactivee") << '\n'
         << "Volume global : " << volumeGlobal << " %\n"
         << "Volume piste : " << volumePiste << " %\n"
         << "Volume effectif : "
         << (sonGlobalActif && pisteActive ? volumeGlobal * volumePiste / 100.0 : 0.0)
         << " %\n";
}
