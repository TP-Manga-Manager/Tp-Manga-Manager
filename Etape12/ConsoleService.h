#ifndef CONSOLE_SERVICE_H
#define CONSOLE_SERVICE_H

// Interface minimale dependante du terminal, sans toucher aux mangas.
class ConsoleService
{
public:
    static int largeur();
    static int hauteur();
    static void dimensions();
    static void basculerPleinEcran();
    static void modeFenetre();
    static void effacer();
};

#endif
