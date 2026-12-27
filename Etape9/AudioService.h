#ifndef AUDIO_SERVICE_H
#define AUDIO_SERVICE_H

#include "Manga.h"
#include <string>

// Etape 8 : controles d'une piste, independants des menus et du JSON.
class AudioService
{
private:
    std::wstring alias;
    int idManga = -1;
    std::string chemin;
    bool sonGlobalActif = true;
    bool pisteActive = true;
    int volumeGlobal = 70;
    int volumePiste = 70;
    bool ouverte = false;
    bool enPause = false;

    bool appliquerVolume();
    void fermer();
    void actualiserEtat();

public:
    explicit AudioService(bool fond = false) : alias(fond ? L"ambiance" : L"manga_audio") {}
    ~AudioService();
    AudioService(const AudioService&) = delete;
    AudioService& operator=(const AudioService&) = delete;

    void selectionner(int id, const Media& media);
    void jouer();
    void pause();
    void reprendre();
    void arreter();
    void basculerSonGlobal();
    void basculerPiste();
    bool setVolumeGlobal(int volume);
    bool setVolumePiste(int volume);
    void afficherEtat();
};

#endif
