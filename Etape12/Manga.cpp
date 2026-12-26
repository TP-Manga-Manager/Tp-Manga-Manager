#include "Manga.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

Manga::Manga() : id(0), chapitres(nullopt), score(nullopt) {}

Manga::Manga(int id, string titre, optional<int> chapitres,
             optional<double> score)
    : id(id), titre(titre), chapitres(chapitres), score(score) {}

int Manga::getId() const { return id; }
string Manga::getTitre() const { return titre; }
optional<int> Manga::getChapitres() const { return chapitres; }
optional<double> Manga::getScore() const { return score; }
void Manga::setTitre(string titre) { this->titre = titre; }
void Manga::setChapitres(optional<int> chapitres) { this->chapitres = chapitres; }
void Manga::setScore(optional<double> score) { this->score = score; }

void Manga::setInformationsComplementaires(
    string titreOriginal, vector<string> titresAlternatifs,
    string auteur, string datePublication, string statut,
    string synopsis, vector<string> genres)
{
    this->titreOriginal = titreOriginal;
    this->titresAlternatifs = titresAlternatifs;
    this->auteur = auteur;
    this->datePublication = datePublication;
    this->statut = statut;
    this->synopsis = synopsis;
    this->genres = genres;
}

void Manga::setMedia(const Media& media)
{
    this->media = media;
}

void Manga::setPersonnages(const vector<Personnage>& personnages)
{
    this->personnages = personnages;
}

const Media& Manga::getMedia() const { return media; }
const vector<Personnage>& Manga::getPersonnages() const { return personnages; }

// Tableau de l'etape 5, avec ? pour les valeurs inconnues.
void Manga::afficherInformations() const
{
    string titreAffiche = titre;
    if (titreAffiche.size() > 38)
    {
        size_t fin = 35;
        // Ne pas couper au milieu d'un caractere UTF-8.
        while (fin > 0 &&
               (static_cast<unsigned char>(titreAffiche[fin]) & 0xC0) == 0x80)
            --fin;
        titreAffiche = titreAffiche.substr(0, fin) + "...";
    }

    cout << left << setw(8) << id
         << setw(40) << titreAffiche
         << setw(10) << (chapitres ? to_string(*chapitres) : "?");

    if (score)
        cout << fixed << setprecision(2) << *score;
    else
        cout << "?";
    cout << '\n';
}

// Affichage de valeurs facultatives sans en inventer.
static string texteConnu(const string& texte)
{
    return texte.empty() ? "Non renseigne" : texte;
}

static void afficherListe(const vector<string>& liste)
{
    if (liste.empty())
        cout << "Non renseigne";
    for (size_t i = 0; i < liste.size(); ++i)
    {
        if (i != 0)
            cout << ", ";
        cout << liste[i];
    }
    cout << '\n';
}

void Manga::afficherFicheComplete() const
{
    cout << "\n===== FICHE DETAILLEE =====\n";
    cout << "ID : " << id << '\n';
    cout << "Titre : " << titre << '\n';
    cout << "Titre original : " << texteConnu(titreOriginal) << '\n';
    cout << "Titres alternatifs : ";
    afficherListe(titresAlternatifs);
    cout << "Auteur : " << texteConnu(auteur) << '\n';
    cout << "Date de publication : " << texteConnu(datePublication) << '\n';
    cout << "Statut : " << texteConnu(statut) << '\n';
    cout << "Genres : ";
    afficherListe(genres);
    cout << "Chapitres : " << (chapitres ? to_string(*chapitres) : "Inconnu") << '\n';
    cout << "Score : ";
    if (score)
        cout << fixed << setprecision(2) << *score;
    else
        cout << "Inconnu";
    cout << "\nSynopsis : " << texteConnu(synopsis) << '\n';
    cout << "\n--- Media (chemins uniquement) ---\n";
    cout << "Couverture : " << texteConnu(media.couverture) << '\n';
    cout << "Bande-annonce : " << texteConnu(media.bandeAnnonce) << '\n';
    cout << "Audio : " << texteConnu(media.audio) << '\n';
    afficherPersonnages();
}

void Manga::afficherPersonnages() const
{
    cout << "\n--- Personnages enregistres : " << personnages.size() << " ---\n";
    if (personnages.empty())
        cout << "Aucun personnage renseigne.\n";
    for (const Personnage& p : personnages)
        p.afficherResume();
}

const Personnage* Manga::rechercherPersonnageParId(int idPerso) const
{
    auto it = find_if(personnages.begin(), personnages.end(),
        [idPerso](const Personnage& p) { return p.getId() == idPerso; });
    return it != personnages.end() ? &(*it) : nullptr;
}

// Getters necessaires a la serialisation JSON.
const string& Manga::getTitreOriginal() const { return titreOriginal; }
const vector<string>& Manga::getTitresAlternatifs() const { return titresAlternatifs; }
const string& Manga::getAuteur() const { return auteur; }
const string& Manga::getDatePublication() const { return datePublication; }
const string& Manga::getStatut() const { return statut; }
const string& Manga::getSynopsis() const { return synopsis; }
const vector<string>& Manga::getGenres() const { return genres; }

// Un identifiant de personnage doit etre unique au sein de son manga.
bool Manga::ajouterPersonnage(const Personnage& p)
{
    if (p.getId() <= 0 || p.getNom().find_first_not_of(" \t\r\n") == string::npos ||
        rechercherPersonnageParId(p.getId()))
        return false;
    personnages.push_back(p);
    return true;
}

bool Manga::modifierPersonnage(const Personnage& p)
{
    if (p.getNom().find_first_not_of(" \t\r\n") == string::npos)
        return false;
    auto it = find_if(personnages.begin(), personnages.end(),
                      [&p](const Personnage& ancien) { return ancien.getId() == p.getId(); });
    if (it == personnages.end())
        return false;
    *it = p;  // L'identifiant ne change pas.
    return true;
}

bool Manga::supprimerPersonnage(int idPerso)
{
    auto it = find_if(personnages.begin(), personnages.end(),
                      [idPerso](const Personnage& p) { return p.getId() == idPerso; });
    if (it == personnages.end())
        return false;
    personnages.erase(it);
    return true;
}
