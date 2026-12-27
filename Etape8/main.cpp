#include "Application.h"
#include <iostream>

int main(int argc, char* argv[])
{
    // Sans argument, le programme utilise mangas.json.
    // Un autre fichier peut etre fourni pour les tests.
    if (argc > 2)
    {
        std::cerr << "Usage : manga_etape8 [fichier.json]\n";
        return 1;
    }
    Application application;
    try { return application.executer(argc == 2 ? argv[1] : "mangas.json"); }
    catch (const std::ios_base::failure&) { return 0; }
}
