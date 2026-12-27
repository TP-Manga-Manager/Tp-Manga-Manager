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
#include <sstream>
#include <filesystem>
#include <map>
#include "JsonManager.h"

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
static vector<Personnage> lirePersonnages(const json& tableau, int& ignores)
{
    vector<Personnage> personnages;
    set<int> identifiants;
    if (!tableau.is_array())
    {
        if (!tableau.is_null()) ++ignores;
        return personnages;
    }

    for (const auto& element : tableau)
    {
        auto id = lireEntierPositifOuNul(champ(element, "id"));
        string nom = lireTexte(champ(element, "name"));
        if (!id || *id == 0 || nom.find_first_not_of(" \t\r\n") == string::npos ||
            !identifiants.insert(*id).second)
        {
            ++ignores;
            continue;
        }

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
    ifstream fichier(nomFichier, ios::binary);
    if (!fichier.is_open())
    {
        cerr << "Erreur : impossible d'ouvrir " << nomFichier << ".\n";
        return false;
    }

    try
    {
        stringstream tampon;
        tampon << fichier.rdbuf();
        if (fichier.bad() || tampon.bad())
        {
            cerr << "Erreur : lecture incomplete.\n";
            return false;
        }
        string source = tampon.str();
        json document = json::parse(source);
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
        int personnagesIgnores = 0;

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
            manga.setPersonnages(lirePersonnages(champ(element, "characters"), personnagesIgnores));
            nouvelleListe.push_back(manga);
        }

        // Un tableau vide est valide, mais si tous les enregistrements
        // d'un fichier non vide sont mauvais, conserver la collection precedente.
        if (nouvelleListe.empty() && !document["data"].empty())
        {
            cerr << "Erreur : aucun manga valide.\n";
            return false;
        }
        string chemin = filesystem::absolute(filesystem::u8path(nomFichier)).u8string();
        mangas.swap(nouvelleListe);
        sourceJson = std::move(source);
        fichierCharge = std::move(chemin);
        enregistrementsIgnores = ignores > 0 || personnagesIgnores > 0;
        if (personnagesIgnores)
            cerr << personnagesIgnores << " personnages invalides ou dupliques ignores.\n";
        if (enregistrementsIgnores)
            cerr << "Lecture seule : corriger les enregistrements ignores avant sauvegarde.\n";
        cout << nombreMangas() << " mangas charges, " << ignores << " ignores.\n";
        return true;
    }
    catch (const std::exception& e)
    {
        cerr << "Erreur JSON : " << e.what() << '\n';
        return false;
    }
}

// Fonctions de l'etape 5 conservees.
bool Bibliotheque::ajouterManga(const Manga& manga)
{
    if (manga.getId() <= 0 || manga.getTitre().find_first_not_of(" \t\r\n") == string::npos ||
        rechercherParId(manga.getId()))
        return false;
    mangas.push_back(manga);
    return true;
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

// Une valeur non renseignee est ecrite en null dans le catalogue JSON.
static json texteJson(const string& texte)
{
    return texte.empty() ? json(nullptr) : json(texte);
}

template<typename T>
static json valeurJson(const optional<T>& valeur)
{
    return valeur ? json(*valeur) : json(nullptr);
}

static json serialiserPersonnage(const Personnage& p, json objet)
{
    if (!objet.is_object()) objet = json::object();
    objet["id"] = p.getId();
    objet["name"] = p.getNom();
    objet["age"] = valeurJson(p.getAge());
    objet["height"] = valeurJson(p.getTaille());
    objet["role"] = texteJson(p.getRole());
    objet["description"] = texteJson(p.getDescription());
    objet["abilities"] = p.getCapacites();
    objet["image"] = texteJson(p.getImage());
    return objet;
}

static json serialiserManga(const Manga& m, json objet)
{
    if (!objet.is_object()) objet = json::object();
    objet["mal_id"] = m.getId();
    objet["title"] = m.getTitre();
    objet["chapters"] = valeurJson(m.getChapitres());
    objet["score"] = valeurJson(m.getScore());
    objet["original_title"] = texteJson(m.getTitreOriginal());
    objet["alternative_titles"] = m.getTitresAlternatifs();
    objet["author"] = texteJson(m.getAuteur());
    objet["date"] = texteJson(m.getDatePublication());
    objet["status"] = texteJson(m.getStatut());
    objet["synopsis"] = texteJson(m.getSynopsis());
    // Conserver les objets genre d'origine quand leur liste n'a pas change.
    if (lireListe(champ(objet, "genres")) != m.getGenres() || !objet.contains("genres"))
        objet["genres"] = m.getGenres();

    // Si une ancienne cle aurait reactive une valeur effacee, la vider aussi.
    if (m.getTitreOriginal().empty() && objet.contains("title_japanese"))
        objet["title_japanese"] = nullptr;
    if (m.getTitresAlternatifs().empty() && objet.contains("title_synonyms"))
        objet["title_synonyms"] = json::array();
    if (m.getAuteur().empty() && objet.contains("authors"))
        objet["authors"] = json::array();
    if (m.getDatePublication().empty())
    {
        if (objet.contains("publication_date")) objet["publication_date"] = nullptr;
        if (objet.contains("published") && objet["published"].is_object())
            objet["published"]["from"] = nullptr;
    }

    json media = champ(objet, "media");
    if (!media.is_object()) media = json::object();
    media["cover"] = texteJson(m.getMedia().couverture);
    media["trailer"] = texteJson(m.getMedia().bandeAnnonce);
    json audio = champ(media, "audio");
    if (!audio.is_object()) audio = json::object();
    audio["file"] = texteJson(m.getMedia().audio);
    audio["enabled"] = m.getMedia().audioActif;
    audio["volume"] = m.getMedia().volume;
    media["audio"] = audio;
    objet["media"] = media;

    // Reutiliser les objets d'origine pour ne pas perdre les cles supplementaires.
    map<int, json> anciens;
    json liste = champ(objet, "characters");
    if (liste.is_array())
        for (const auto& p : liste)
        {
            auto id = lireEntierPositifOuNul(champ(p, "id"));
            if (id) anciens.emplace(*id, p);
        }
    objet["characters"] = json::array();
    for (const Personnage& p : m.getPersonnages())
        objet["characters"].push_back(serialiserPersonnage(p, anciens[p.getId()]));
    return objet;
}

bool Bibliotheque::sauvegarder()
{
    if (fichierCharge.empty() || enregistrementsIgnores)
    {
        cerr << "Sauvegarde refusee : corriger les donnees ignorees dans le JSON "
                "et recharger pour ne perdre aucun enregistrement.\n";
        return false;
    }
    try
    {
        json document = json::parse(sourceJson);
        map<int, json> anciens;
        for (const auto& element : document["data"])
        {
            auto id = lireEntierPositifOuNul(champ(element, "mal_id"));
            if (id) anciens.emplace(*id, element);
        }
        document["data"] = json::array();
        set<int> identifiants;
        for (const Manga& m : mangas)
        {
            if (m.getId() <= 0 || !identifiants.insert(m.getId()).second ||
                m.getTitre().find_first_not_of(" \t\r\n") == string::npos)
                throw std::runtime_error("ID ou titre de manga invalide.");
            set<int> idsPersonnages;
            for (const Personnage& p : m.getPersonnages())
            {
                if (p.getId() <= 0 || !idsPersonnages.insert(p.getId()).second ||
                    p.getNom().find_first_not_of(" \t\r\n") == string::npos)
                    throw std::runtime_error("ID ou nom de personnage invalide.");
            }
            document["data"].push_back(serialiserManga(m, anciens[m.getId()]));
        }
        string nouveau = document.dump(4) + "\n";
        string erreur;
        if (!JsonManager::enregistrer(fichierCharge, sourceJson, nouveau, erreur))
        {
            cerr << "Erreur de sauvegarde : " << erreur << '\n';
            return false;
        }
        sourceJson.swap(nouveau); // La prochaine operation utilisera la version ecrite.
        enregistrementsIgnores = false;
        cout << "Sauvegarde reussie dans le fichier JSON. Copie de secours : .bak\n";
        return true;
    }
    catch (const std::exception& e)
    {
        cerr << "Erreur de serialisation : " << e.what() << '\n';
        return false;
    }
}
