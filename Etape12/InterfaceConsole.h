#ifndef INTERFACE_CONSOLE_H
#define INTERFACE_CONSOLE_H

#include <string>

enum class Disposition { Haut = 1, Bas = 2, Gauche = 3, Droite = 4 };

// Disposition responsive du menu console, separee des classes metier.
class InterfaceConsole
{
private:
    Disposition position = Disposition::Haut;
    std::string derniereAction = "Aucune operation";

public:
    void chargerConfig();
    bool modifierDisposition(int choix);
    std::string nomDisposition() const;
    void memoriserAction(const std::string& action);
    void afficherAccueil(int nombreMangas, int largeur = 0) const;
    void afficherNavigation(const std::string& action) const;
    static std::string nomAction(int choix);
};

#endif
