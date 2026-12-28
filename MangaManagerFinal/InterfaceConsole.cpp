#include "InterfaceConsole.h"
#include "ConsoleService.h"
#include "json.hpp"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <vector>

using namespace std;
using json = nlohmann::json;

static const vector<string> options = {
    "1. Catalogue", "2. Recherche", "3. Top 5", "4. Trier",
    "5. Fiche manga", "6. Gestion", "7. Filtre score", "8. Parametres",
    "9. Personnages", "10. Affichage", "11. Disposition", "12. Galerie", "13. Ambiance", "14. Demonstration", "0. Quitter"
};

string InterfaceConsole::nomDisposition() const
{
    switch (position)
    {
        case Disposition::Haut: return "HAUT";
        case Disposition::Bas: return "BAS";
        case Disposition::Gauche: return "GAUCHE";
        case Disposition::Droite: return "DROITE";
    }
    return "HAUT";
}

void InterfaceConsole::chargerConfig()
{
    ifstream fichier("config.json");
    if (!fichier) return;
    try
    {
        json j = json::parse(fichier);
        if (!j.is_object()) return;
        string valeur = j.value("position_menu", "HAUT");
        if (valeur == "BAS") position = Disposition::Bas;
        else if (valeur == "GAUCHE") position = Disposition::Gauche;
        else if (valeur == "DROITE") position = Disposition::Droite;
        else position = Disposition::Haut;
    }
    catch (const json::exception&)
    {
        position = Disposition::Haut;
        cerr << "Configuration invalide : disposition par defaut.\n";
    }
}

bool InterfaceConsole::modifierDisposition(int choix)
{
    if (choix < 1 || choix > 4)
    {
        cout << "Choix invalide.\n";
        return false;
    }
    position = static_cast<Disposition>(choix);
    // Seule une preference d'interface est sauvegardee, pas les mangas.
    ofstream fichier("config.json");
    if (fichier)
    {
        json j = {{"position_menu", nomDisposition()}};
        fichier << j.dump(4) << '\n';
        fichier.close();
    }
    if (!fichier)
        cout << "Disposition appliquee pour cette session ; sauvegarde impossible.\n";
    else
        cout << "Disposition memorisee : " << nomDisposition() << '\n';
    return true;
}

void InterfaceConsole::memoriserAction(const string& action)
{
    derniereAction = action;
}

// Ces textes d'interface ASCII s'adaptent a la largeur disponible.
static vector<string> lignesOptions(int largeur)
{
    vector<string> lignes;
    string ligne;
    for (const auto& option : options)
    {
        if (!ligne.empty() && static_cast<int>(ligne.size() + 3 + option.size()) > largeur)
        {
            lignes.push_back(ligne);
            ligne.clear();
        }
        if (!ligne.empty()) ligne += " | ";
        ligne += option;
    }
    if (!ligne.empty()) lignes.push_back(ligne);
    return lignes;
}

static vector<string> decouper(const vector<string>& textes, int largeur)
{
    vector<string> lignes;
    for (const string& texte : textes)
    {
        stringstream flux(texte);
        string mot, ligne;
        while (flux >> mot)
        {
            if (!ligne.empty() && static_cast<int>(ligne.size() + 1 + mot.size()) > largeur)
            {
                lignes.push_back(ligne);
                ligne.clear();
            }
            if (!ligne.empty()) ligne += ' ';
            ligne += mot;
            while (static_cast<int>(ligne.size()) > largeur)
            {
                lignes.push_back(ligne.substr(0, largeur));
                ligne.erase(0, largeur);
            }
        }
        lignes.push_back(ligne);
    }
    return lignes;
}

void InterfaceConsole::afficherAccueil(int nombreMangas, int largeur) const
{
    int mesure = largeur > 0 ? largeur : ConsoleService::largeur();
    int w = max(24, min(120, mesure));
    string separateur(w, '=');
    vector<string> contenu = {
        "ZONE PRINCIPALE",
        "Catalogue : " + to_string(nombreMangas) + " mangas en memoire",
        "Disposition : " + nomDisposition(),
        "Derniere operation : " + derniereAction,
        "Choisissez une action pour consulter le contenu.",
        "F11 / ESC / Q : commandes texte."
    };

    cout << '\n' << separateur << "\nMANGA MANAGER\n" << separateur << '\n';

    bool vertical = position == Disposition::Gauche || position == Disposition::Droite;
    if (vertical && mesure >= 58)
    {
        // Deux panneaux separes, sans coordonnees absolues.
        int largeurMenu = 21;
        int largeurContenu = w - largeurMenu - 3;
        auto lignesContenu = decouper(contenu, largeurContenu);
        vector<string> lignesMenu = {"NAVIGATION"};
        lignesMenu.insert(lignesMenu.end(), options.begin(), options.end());

        size_t n = max(lignesMenu.size(), lignesContenu.size());
        for (size_t i = 0; i < n; ++i)
        {
            string menu = i < lignesMenu.size() ? lignesMenu[i] : "";
            string zone = i < lignesContenu.size() ? lignesContenu[i] : "";
            if (position == Disposition::Gauche)
                cout << left << setw(largeurMenu) << menu << " | " << zone << '\n';
            else
                cout << left << setw(largeurContenu) << zone << " | " << menu << '\n';
        }
    }
    else
    {
        if (vertical)
            cout << "Terminal etroit : menu horizontal de repli.\n";
        auto menu = lignesOptions(w);
        auto zone = decouper(contenu, w);
        bool enBas = position == Disposition::Bas;
        if (!enBas)
        {
            cout << "NAVIGATION\n";
            for (const string& l : menu) cout << l << '\n';
            cout << string(w, '-') << '\n';
        }
        for (const string& l : zone) cout << l << '\n';
        if (enBas)
        {
            cout << string(w, '-') << "\nNAVIGATION\n";
            for (const string& l : menu) cout << l << '\n';
        }
    }
    cout << separateur << "\nVotre choix : ";
}

string InterfaceConsole::nomAction(int choix)
{
    switch (choix)
    {
        case 1: return "Catalogue";
        case 2: return "Recherche de manga";
        case 3: return "Top 5";
        case 4: return "Tri des mangas";
        case 5: return "Fiche / multimedia / personnages";
        case 6: return "Gestion des mangas";
        case 7: return "Filtre par score";
        case 8: return "Parametres";
        case 9: return "Recherche de personnage";
        case 10: return "Affichage console";
        case 11: return "Disposition";
        case 12: return "Galerie";
        case 13: return "Ambiance";
        case 14: return "Demonstration";
        default: return "Choix invalide";
    }
}

void InterfaceConsole::afficherNavigation(const string& action) const
{
    cout << "\nMANGA MANAGER > " << action << "\n"
         << string(max(24, min(120, ConsoleService::largeur())), '-') << '\n'
         << "ZONE PRINCIPALE\n";
}
