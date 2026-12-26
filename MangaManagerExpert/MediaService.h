#ifndef MEDIA_SERVICE_H
#define MEDIA_SERVICE_H

#include <string>
#include <filesystem>

enum class TypeMedia { Image, Video, Audio };

// Service independant du modele : verifier le chemin, puis ouvrir.
class MediaService
{
public:
    static bool verifier(const std::string& chemin, TypeMedia type,
                         std::filesystem::path& resultat);
    static bool ouvrir(const std::string& chemin, TypeMedia type);
};

#endif
