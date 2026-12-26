#include "InterfaceGraphique.h"
#include <QApplication>
#include <QDir>
#include <QFileInfo>
#include <QTimer>
#include <iostream>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setStyle("Fusion");
    QApplication::setApplicationName("Manga Manager");
    QApplication::setOrganizationName("TP Manga Manager");
    const auto args = app.arguments();
    const bool test = args.contains("--smoke-test");
    QString fichier = "mangas.json";
    for (int i = 1; i < args.size(); ++i)
        if (args[i] != "--smoke-test") fichier = args[i];

    InterfaceGraphique fenetre;
    if (!fenetre.ouvrirCatalogue(fichier, test) && test) return 1;
    fenetre.show();
    if (test) QTimer::singleShot(150, &app, &QApplication::quit);
    return app.exec();
}
