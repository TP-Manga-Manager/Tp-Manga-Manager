#ifndef JSON_MANAGER_H
#define JSON_MANAGER_H

#include <string>

// Ecriture transactionnelle : valider un temporaire, sauvegarder la version
// precedente, puis remplacer la cible sans la supprimer au prealable.
class JsonManager
{
public:
    static bool enregistrer(const std::string& fichier,
                            const std::string& sourceAttendue,
                            const std::string& nouveauJson,
                            std::string& erreur);
};

#endif
