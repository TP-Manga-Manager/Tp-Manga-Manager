#include "Bibliotheque.h"
#include "json.hpp"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <cctype>
#include <limits>
#include <cmath>
#include <set>

using json = nlohmann::json;

// Fonctions auxiliaires pour lire un JSON sans supposer son type.
static string minuscules(string texte)
{
    transform(texte.begin(), texte.end(), texte.begin(),
              [](unsigned char c) { return tolower(c); });
    return texte;
}

static json champ(const json& objet, const string& cle)
{
    if (!objet.is_object())
        return nullptr;
    auto it = objet.find(cle);
    return it != objet.end() ? *it : json(nullptr);
}

static string lireTexte(const json& valeur)
{
    return valeur.is_string() ? valeur.get<string>() : "";
}

static optional<int> lireEntierPositifOuNul(const json& valeur)
{
    if (!valeur.is_number_integer())
        return nullopt;
    if (valeur.is_number_unsigned())
    {
        auto n = valeur.get<unsigned long long>();
        if (n <= static_cast<unsigned long long>(numeric_limits<int>::max()))
            return static_cast<int>(n);
        return nullopt;
    }
    auto n = valeur.get<long long>();
    if (n >= 0 && n <= numeric_limits<int>::max())
        return static_cast<int>(n);
    return nullopt;
}

static optional<double> lireNombre(const json& valeur, double minimum)
{
    if (!valeur.is_number())
        return nullopt;
    double n = valeur.get<double>();
    return isfinite(n) && n >= minimum ? optional<double>(n) : nullopt;
}

// Une liste peut contenir des chaines ou des objets {"name": "..."}.
static vector<string> lireListe(const json& valeur)
{
    vector<string> liste;
    if (valeur.is_array())
    {
        for (const auto& element : valeur)
        {
            string texte = element.is_string()
                ? element.get<string>() : lireTexte(champ(element, "name"));
            if (!texte.empty())
                liste.push_back(texte);
        }
    }
    return liste;
}

static string premierTexte(const json& objet,
                           const string& cle1, const string& cle2)
{
    string texte = lireTexte(champ(objet, cle1));
    return texte.empty() ? lireTexte(champ(objet, cle2)) : texte;
}

static bool comparerScoreTitre(const Manga& a, const Manga& b)
{
    // Une note inconnue est toujours placee apres une note connue.
    if (a.getScore() != b.getScore())
        return a.getScore().value_or(-1.0) > b.getScore().value_or(-1.0);

    string titreA = minuscules(a.getTitre());
    string titreB = minuscules(b.getTitre());
    if (titreA != titreB)
        return titreA < titreB;
    return a.getId() < b.getId();
}

// Lecture de l'objet imbrique media.
static Media lireMedia(const json& objet)
{
    Media media;
    media.couverture = lireTexte(champ(objet, "cover"));
    media.bandeAnnonce = lireTexte(champ(objet, "trailer"));
    json audio = champ(objet, "audio");

    if (audio.is_string())
        media.audio = audio.get<string>();
    else if (audio.is_object())
    {
        media.audio = lireTexte(champ(audio, "file"));
        json actif = champ(audio, "enabled");
        if (actif.is_boolean())
            media.audioActif = actif.get<bool>();
        auto volume = lireEntierPositifOuNul(champ(audio, "volume"));
        if (volume)
            media.volume = min(100, *volume);
    }
    return media;
}

// Lecture du tableau imbrique characters. Les champs inconnus restent absents.
static vector<Personnage> lirePersonnages(const json& tableau)
{
    vector<Personnage> personnages;
    set<int> identifiants;
    if (!tableau.is_array())
        return personnages;

    for (const auto& element : tableau)
    {
        auto id = lireEntierPositifOuNul(champ(element, "id"));
        string nom = lireTexte(champ(element, "name"));
        if (!id || *id == 0 || nom.empty() || !identifiants.insert(*id).second)
            continue;

        personnages.emplace_back(
            *id, nom, lireEntierPositifOuNul(champ(element, "age")),
            lireNombre(champ(element, "height"), 0),
            lireTexte(champ(element, "role")),
            lireTexte(champ(element, "description")),
            lireListe(champ(element, "abilities")),
            lireTexte(champ(element, "image")));
    }
    return personnages;
}

// Etape 6 : modele enrichi et compatibilite avec les anciens enregistrements.
bool Bibliotheque::charger(const string& nomFichier)
{
    ifstream fichier(nomFichier);
    if (!fichier.is_open())
    {
        cerr << "Erreur : impossible d'ouvrir " << nomFichier << ".\n";
        return false;
    }

    try
    {
        json document = json::parse(fichier);
        if (!document.is_object() || !document.contains("data") ||
            !document["data"].is_array())
        {
            cerr << "Erreur : tableau data absent ou invalide.\n";
            return false;
        }

        // Construire une collection temporaire : un echec ne detruit pas l'ancienne.
        vector<Manga> nouvelleListe;
        set<int> identifiants;
        int ignores = 0;

        for (const auto& element : document["data"])
        {
            auto id = lireEntierPositifOuNul(champ(element, "mal_id"));
            string titre = lireTexte(champ(element, "title"));
            if (!id || *id == 0 ||
                titre.find_first_not_of(" \t\r\n") == string::npos ||
                !identifiants.insert(*id).second)
            {
                ++ignores;
                cerr << "Manga ignore : ID invalide/duplique ou titre absent.\n";
                continue;
            }

            // null, absent ou invalide -> nullopt, jamais un faux zero.
            auto chapitres = lireEntierPositifOuNul(champ(element, "chapters"));
            auto score = lireNombre(champ(element, "score"), 0);
            if (score && *score > 10)
                score = nullopt;

            json ch = champ(element, "chapters");
            json sc = champ(element, "score");
            if ((!ch.is_null() && !chapitres) || (!sc.is_null() && !score))
                cerr << "Donnee facultative invalide pour ID " << *id
                     << " : conservee comme inconnue.\n";

            Manga manga(*id, titre, chapitres, score);

            string titreOriginal = premierTexte(element, "original_title", "title_japanese");
            auto titresAlternatifs = lireListe(champ(element, "alternative_titles"));
            if (titresAlternatifs.empty())
                titresAlternatifs = lireListe(champ(element, "title_synonyms"));

            string auteur = lireTexte(champ(element, "author"));
            if (auteur.empty())
            {
                auto auteurs = lireListe(champ(element, "authors"));
                for (const string& nom : auteurs)
                {
                    if (!auteur.empty())
                        auteur += ", ";
                    auteur += nom;
                }
            }

            string date = premierTexte(element, "date", "publication_date");
            if (date.empty())
                date = lireTexte(champ(champ(element, "published"), "from"));

            manga.setInformationsComplementaires(
                titreOriginal, titresAlternatifs, auteur, date,
                lireTexte(champ(element, "status")),
                lireTexte(champ(element, "synopsis")),
                lireListe(champ(element, "genres")));

            manga.setMedia(lireMedia(champ(element, "media")));
            manga.setPersonnages(lirePersonnages(champ(element, "characters")));
            nouvelleListe.push_back(manga);
        }

        // Un tableau vide est valide, mais si tous les enregistrements
        // d'un fichier non vide sont mauvais, conserver la collection precedente.
        if (nouvelleListe.empty() && !document["data"].empty())
        {
            cerr << "Erreur : aucun manga valide.\n";
            return false;
        }
        mangas.swap(nouvelleListe);
        cout << nombreMangas() << " mangas charges, " << ignores << " ignores.\n";
        return true;
    }
    catch (const json::exception& e)
    {
        cerr << "Erreur JSON : " << e.what() << '\n';
        return false;
    }
}

// Fonctions de l'etape 5 conservees.
void Bibliotheque::ajouterManga(const Manga& manga)
{
    mangas.push_back(manga);
}

bool Bibliotheque::supprimerManga(int id)
{
    auto fin = remove_if(mangas.begin(), mangas.end(),
                        [id](const Manga& m) { return m.getId() == id; });
    if (fin == mangas.end())
        return false;
    mangas.erase(fin, mangas.end());
    return true;
}

vector<Manga> Bibliotheque::rechercherParMotCle(const string& titre) const
{
    vector<Manga> resultats;
    string recherche = minuscules(titre);
    // Une fiche peut correspondre a plusieurs champs. On ne la renvoie qu'une fois.
    for (const Manga& m : mangas)
    {
        bool trouve = minuscules(m.getTitre()).find(recherche) != string::npos
                   || minuscules(m.getTitreOriginal()).find(recherche) != string::npos
                   || minuscules(m.getAuteur()).find(recherche) != string::npos;
        for (const string& alias : m.getTitresAlternatifs())
            if (minuscules(alias).find(recherche) != string::npos) trouve = true;
        for (const string& genre : m.getGenres())
            if (minuscules(genre).find(recherche) != string::npos) trouve = true;
        if (trouve) resultats.push_back(m);
    }
    return resultats;
}

Manga* Bibliotheque::rechercherParId(int id)
{
    auto it = find_if(mangas.begin(), mangas.end(),
                      [id](const Manga& m) { return m.getId() == id; });
    return it != mangas.end() ? &(*it) : nullptr;
}

void Bibliotheque::trierParId()
{
    sort(mangas.begin(), mangas.end(),
         [](const Manga& a, const Manga& b) { return a.getId() < b.getId(); });
}

void Bibliotheque::trierParTitre()
{
    sort(mangas.begin(), mangas.end(), [](const Manga& a, const Manga& b)
    {
        if (minuscules(a.getTitre()) != minuscules(b.getTitre()))
            return minuscules(a.getTitre()) < minuscules(b.getTitre());
        return a.getId() < b.getId();
    });
}

void Bibliotheque::trierParChapitres()
{
    sort(mangas.begin(), mangas.end(), [](const Manga& a, const Manga& b)
    {
        int ca = a.getChapitres().value_or(-1);
        int cb = b.getChapitres().value_or(-1);
        if (ca != cb)
            return ca > cb;
        return minuscules(a.getTitre()) < minuscules(b.getTitre());
    });
}

void Bibliotheque::trierParScore()
{
    sort(mangas.begin(), mangas.end(), [](const Manga& a, const Manga& b)
    {
        return a.getScore().value_or(-1.0) > b.getScore().value_or(-1.0);
    });
}

void Bibliotheque::trierMultiCriteres()
{
    sort(mangas.begin(), mangas.end(), comparerScoreTitre);
}

vector<Manga> Bibliotheque::filtrerParScore(double minimum) const
{
    vector<Manga> resultats;
    for (const Manga& m : mangas)
        if (m.getScore() && *m.getScore() >= minimum)
            resultats.push_back(m);
    sort(resultats.begin(), resultats.end(), comparerScoreTitre);
    return resultats;
}

void Bibliotheque::afficher() const
{
    cout << left << setw(8) << "ID" << setw(40) << "Titre"
         << setw(10) << "Chap." << "Score\n";
    cout << string(66, '-') << '\n';
    for (const Manga& m : mangas)
        m.afficherInformations();
    cout << "\nTotal : " << nombreMangas() << " mangas.\n";
}

void Bibliotheque::afficherTop5() const
{
    vector<Manga> classement = filtrerParScore(0.0);
    cout << "\n===== TOP 5 MANGAS =====\n";
    if (classement.empty())
        cout << "Aucun manga avec un score connu.\n";
    for (size_t i = 0; i < min(size_t(5), classement.size()); ++i)
        classement[i].afficherInformations();
}

int Bibliotheque::nombreMangas() const
{
    return static_cast<int>(mangas.size());
}


// Recherche globale : les IDs des personnages sont locaux a chaque manga.
void Bibliotheque::rechercherPersonnageGlobal(const string& nom) const
{
    string recherche = minuscules(nom);
    int total = 0;
    for (const Manga& manga : mangas)
    {
        for (const Personnage& p : manga.getPersonnages())
        {
            if (minuscules(p.getNom()).find(recherche) != string::npos)
            {
                cout << "\nManga : " << manga.getTitre()
                     << " (ID manga : " << manga.getId() << ")\n";
                p.afficherFiche();
                ++total;
            }
        }
    }
    cout << "\nPersonnages trouves : " << total << '\n';
}
