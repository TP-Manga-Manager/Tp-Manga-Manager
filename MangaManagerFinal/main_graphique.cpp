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
    QString fichier = "mangas.json", demo, rapport;
    for (int i = 1; i < args.size(); ++i) {
        if(args[i]=="--demo-frames" && i+1<args.size()) demo=QFileInfo(args[++i]).absoluteFilePath();
        else if(args[i]=="--test-interface" && i+1<args.size()) rapport=QFileInfo(args[++i]).absoluteFilePath();
        else if(args[i]!="--smoke-test") fichier=args[i];
    }
    if(!QFileInfo::exists(fichier) && QFileInfo::exists(QCoreApplication::applicationDirPath()+"/mangas.json"))
        fichier=QCoreApplication::applicationDirPath()+"/mangas.json";

    InterfaceGraphique fenetre;
    if (!fenetre.ouvrirCatalogue(fichier, test || !demo.isEmpty() || !rapport.isEmpty()) && (test || !demo.isEmpty() || !rapport.isEmpty())) return 1;
    fenetre.show();
    if(!demo.isEmpty()) { QTimer::singleShot(300,&app,[&]{app.exit(fenetre.capturerDemonstration(demo)?0:2);}); }
    else if(!rapport.isEmpty()) QTimer::singleShot(300,&app,[&]{app.exit(fenetre.testerInterface(rapport)?0:3);});
    else if (test) QTimer::singleShot(150, &app, &QApplication::quit);
    return app.exec();
}
