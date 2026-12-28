#include "Application.h"
#include "MediaService.h"
#include "ConsoleService.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <cmath>
#include <utility>

int Application::lireEntier()
{
    string ligne;
    int valeur;
    char reste;
    while (true)
    {
        if (!getline(cin, ligne))
            throw ios_base::failure("Fin de saisie");
        stringstream flux(ligne);
        if (flux >> valeur && !(flux >> reste))
            return valeur;
        cout << "Saisie invalide. Entrez un entier : ";
    }
}

double Application::lireScore()
{
    string ligne;
    double score;
    char reste;
    while (true)
    {
        if (!getline(cin, ligne))
            throw ios_base::failure("Fin de saisie");
        stringstream flux(ligne);
        // -1 permet de signaler un score inconnu sans lui donner une fausse note.
        if (flux >> score && !(flux >> reste) &&
            (score == -1 || (score >= 0 && score <= 10)))
            return score;
        cout << "Entrez un score entre 0 et 10 (-1 si inconnu) : ";
    }
}

void Application::afficherMenu() const
{
    interface.afficherAccueil(bibliotheque.nombreMangas());
}

void Application::menuRecherche()
{
    cout << "\n===== RECHERCHE =====\n"
         << "1. Titre, alias, auteur ou genre\n2. Rechercher par ID\n0. Retour\nVotre choix : ";
    switch (lireEntier())
    {
        case 1:
        {
            string titre;
            cout << "Mot cle : ";
            getline(cin, titre);
            if (titre.empty())
            {
                cout << "Recherche vide.\n";
                break;
            }
            auto resultats = bibliotheque.rechercherParMotCle(titre);
            for (const Manga& m : resultats)
                m.afficherInformations();
            if (resultats.empty())
                cout << "Aucun manga trouve.\n";
            cout << "Resultats : " << resultats.size() << '\n';
            break;
        }
        case 2: consulterDetails(); break;
        case 0: break;
        default: cout << "Choix invalide.\n";
    }
}

void Application::menuTri()
{
    cout << "\n===== TRI DES MANGAS =====\n"
         << "1. Trier par ID\n2. Trier par titre\n"
         << "3. Trier par chapitres\n4. Trier par score\n"
         << "5. Trier par score puis par titre\n0. Retour\nVotre choix : ";
    switch (lireEntier())
    {
        case 1: bibliotheque.trierParId(); break;
        case 2: bibliotheque.trierParTitre(); break;
        case 3:
            bibliotheque.trierParChapitres();
            cout << "Chapitres inconnus places a la fin.\n";
            break;
        case 4: bibliotheque.trierParScore(); break;
        case 5: bibliotheque.trierMultiCriteres(); break;
        case 0: return;
        default: cout << "Choix invalide.\n"; return;
    }
    cout << "Tri effectue avec succes.\n";
    bibliotheque.afficher();
}

void Application::filtrerScore()
{
    cout << "\n===== FILTRAGE PAR SCORE =====\nEntrez le score minimal : ";
    double minimum = lireScore();
    while (minimum < 0)
    {
        cout << "Le minimum doit etre entre 0 et 10 : ";
        minimum = lireScore();
    }
    auto resultats = bibliotheque.filtrerParScore(minimum);
    if (resultats.empty())
        cout << "Aucun manga ne correspond au filtre.\n";
    for (const Manga& m : resultats)
        m.afficherInformations();
    cout << "Nombre de resultats : " << resultats.size() << '\n';
}

// Etape 6 : fiche detaillee associee a l'ID choisi.
void Application::consulterDetails()
{
    cout << "Entrez l'identifiant du manga : ";
    int id = lireEntier();
    Manga* manga = bibliotheque.rechercherParId(id);
    if (manga == nullptr)
    {
        cout << "Manga introuvable.\n";
        return;
    }
    manga->afficherFicheComplete();
    menuMedia(*manga);
}

// Etape 7 : ouverture des ressources dans un logiciel externe.
static void ouvrirImage(const Manga& m)
{
    if (!MediaService::ouvrir(m.getMedia().couverture, TypeMedia::Image))
    {
        cout << "Apercu texte de remplacement : ";
        m.afficherInformations();
    }
}

static void ouvrirVideo(const Manga& m)
{
    const string& chemin = m.getMedia().bandeAnnonce;
    if (chemin.empty() || !MediaService::ouvrir(chemin, TypeMedia::Video))
        cout << "Bande-annonce indisponible pour ce titre. "
             << "Pour tester le lecteur, choisissez 14 au menu principal.\n";
}

// La galerie respecte le tri actuel. On parcourt le vecteur sans le copier.
void Application::galerie()
{
    const vector<Manga>& liste = bibliotheque.catalogue();
    if (liste.empty()) { cout << "Catalogue vide.\n"; return; }
    size_t i = 0;
    while (true)
    {
        const Manga& m = liste[i];
        cout << "\nGALERIE  [" << i+1 << "/" << liste.size() << "]  "
             << m.getTitre() << "  (ID " << m.getId() << ")\n"
             << "1. Couverture   2. Bande-annonce   3. Precedent   4. Suivant\n"
             << "5. Fiche        6. Aller au numero   0. Retour\nVotre choix : ";
        switch (lireEntier())
        {
            case 1: ouvrirImage(m); break;
            case 2: ouvrirVideo(m); break;
            case 3: i = (i == 0 ? liste.size()-1 : i-1); break;
            case 4: i = (i+1) % liste.size(); break;
            case 5: m.afficherFicheComplete(); break;
            case 6:
            {
                cout << "Numero de 1 a " << liste.size() << " : ";
                int n = lireEntier();
                if (n >= 1 && n <= bibliotheque.nombreMangas()) i = n-1;
                else cout << "Numero invalide.\n";
                break;
            }
            case 0: return;
            default: cout << "Choix invalide.\n";
        }
    }
}

// Le titre fictif reste separe des 100 fiches du TP.
void Application::demonstration()
{
    Bibliotheque demo;
    if (!demo.charger("demo.json")) return;
    Manga* exemple = demo.rechercherParId(101);
    if (!exemple) { cout << "Demo absente.\n"; return; }
    exemple->afficherFicheComplete();
    menuMedia(*exemple);
}

void Application::menuMedia(const Manga& manga)
{
    audio.selectionner(manga.getId(), manga.getMedia());
    int choix;
    do
    {
        cout << "\n===== MULTIMEDIA =====\n"
             << "1. Ouvrir la couverture\n"
             << "2. Lire la bande-annonce\n"
             << "3. Gestion du son\n"
             << "4. Consulter les personnages\n"
             << "0. Retour au menu principal\nVotre choix : ";
        choix = lireEntier();
        switch (choix)
        {
            case 1:
                ouvrirImage(manga);
                break;
            case 2:
                ouvrirVideo(manga);
                break;
            case 3:
                menuAudio(audio);
                break;
            case 4:
                menuPersonnages(manga);
                break;
            case 0: break;
            default: cout << "Choix invalide.\n";
        }
    } while (choix != 0);
}

// Etape 8 : controles audio lies au manga selectionne.
// Le volume global et la coupure generale s'appliquent aux deux lecteurs.
void Application::menuAudio(AudioService& lecteur)
{
    while (true)
    {
        cout << (&lecteur == &ambiance ? "\n=== AMBIANCE ===" : "\n=== AUDIO DU MANGA ===");
        lecteur.afficherEtat();
        cout << "1. Lecture   2. Pause   3. Reprise   4. Arret\n"
             << "5. Activer/desactiver le son global   6. Volume global\n"
             << "7. Volume de ce lecteur   8. Activer/desactiver cette piste\n"
             << "0. Retour\nVotre choix : ";
        switch (lireEntier())
        {
            case 1: lecteur.jouer(); break;
            case 2: lecteur.pause(); break;
            case 3: lecteur.reprendre(); break;
            case 4: lecteur.arreter(); break;
            case 5: audio.basculerSonGlobal(); ambiance.basculerSonGlobal(); break;
            case 6:
            {
                cout << "Volume general (0-100) : ";
                int v = lireEntier();
                if (audio.setVolumeGlobal(v)) ambiance.setVolumeGlobal(v);
                break;
            }
            case 7:
                cout << "Volume individuel (0-100) : ";
                lecteur.setVolumePiste(lireEntier()); break;
            case 8: lecteur.basculerPiste(); break;
            case 0: return;
            default: cout << "Choix invalide.\n";
        }
    }
}

void Application::menuPersonnages(const Manga& manga)
{
    cout << "\n===== PERSONNAGES : " << manga.getTitre() << " =====\n";
    manga.afficherPersonnages();
    if (manga.getPersonnages().empty())
        return;
    while (true)
    {
        cout << "ID du personnage (0 = Retour) : ";
        int id = lireEntier();
        if (id == 0)
            return;
        const Personnage* p = manga.rechercherPersonnageParId(id);
        if (!p)
        {
            cout << "Personnage introuvable dans ce manga.\n";
            continue;
        }
        p->afficherFiche();
        if (!p->getImage().empty())
        {
            cout << "Ouvrir le portrait ? (1 = Oui, 0 = Non) : ";
            if (lireEntier() == 1)
                MediaService::ouvrir(p->getImage(), TypeMedia::Image);
        }
    }
}

void Application::rechercherPersonnage()
{
    cout << "Nom ou partie du nom du personnage : ";
    string nom;
    getline(cin, nom);
    if (nom.find_first_not_of(" \t\r\n") == string::npos)
    {
        cout << "Nom vide.\n";
        return;
    }
    bibliotheque.rechercherPersonnageGlobal(nom);
}

// Etape 12 : une operation CRUD n'est validee qu'apres sauvegarde.
bool Application::enregistrer(Bibliotheque& brouillon)
{
    if (!brouillon.sauvegarder())
    {
        cout << "Operation annulee. Ancien catalogue conserve en memoire et sur disque.\n";
        return false;
    }
    bibliotheque = std::move(brouillon);
    return true;
}

void Application::ajouter()
{
    cout << "\n===== AJOUT MANGA =====\nID : ";
    int id = lireEntier();
    if (id <= 0 || bibliotheque.rechercherParId(id) != nullptr)
    {
        cout << "ID invalide ou deja utilise.\n";
        return;
    }
    string titre;
    cout << "Titre : ";
    getline(cin, titre);
    if (titre.find_first_not_of(" \t\r\n") == string::npos)
    {
        cout << "Titre invalide.\n";
        return;
    }
    cout << "Chapitres (-1 si inconnu) : ";
    int nombre = lireEntier();
    if (nombre < -1)
    {
        cout << "Nombre de chapitres invalide.\n";
        return;
    }
    cout << "Score (-1 si inconnu) : ";
    double score = lireScore();
    Bibliotheque brouillon = bibliotheque;
    if (brouillon.ajouterManga(Manga(id, titre,
        nombre == -1 ? nullopt : optional<int>(nombre),
        score == -1 ? nullopt : optional<double>(score))) && enregistrer(brouillon))
        cout << "Manga ajoute et sauvegarde.\n";
}

void Application::modifier()
{
    cout << "\n===== MODIFICATION MANGA =====\nID du manga : ";
    int id = lireEntier();
    Bibliotheque brouillon = bibliotheque;
    Manga* manga = brouillon.rechercherParId(id);
    if (!manga)
    {
        cout << "Manga introuvable.\n";
        return;
    }
    string titre;
    cout << "Nouveau titre : ";
    getline(cin, titre);
    if (titre.find_first_not_of(" \t\r\n") == string::npos)
    {
        cout << "Titre invalide.\n";
        return;
    }
    cout << "Nouveau nombre de chapitres (-1 si inconnu) : ";
    int nombre = lireEntier();
    if (nombre < -1)
    {
        cout << "Nombre invalide.\n";
        return;
    }
    cout << "Nouveau score (-1 si inconnu) : ";
    double score = lireScore();
    manga->setTitre(titre);
    manga->setChapitres(nombre == -1 ? nullopt : optional<int>(nombre));
    manga->setScore(score == -1 ? nullopt : optional<double>(score));
    if (enregistrer(brouillon))
        cout << "Manga modifie et sauvegarde.\n";
}

void Application::supprimer()
{
    cout << "\n===== SUPPRESSION MANGA =====\nID du manga : ";
    int id = lireEntier();
    Manga* manga = bibliotheque.rechercherParId(id);
    if (!manga)
    {
        cout << "Manga introuvable.\n";
        return;
    }
    cout << "Supprimer " << manga->getTitre() << " et ses personnages ? (1 = Oui, 0 = Non) : ";
    if (lireEntier() != 1)
    {
        cout << "Suppression annulee.\n";
        return;
    }
    Bibliotheque brouillon = bibliotheque;
    if (brouillon.supprimerManga(id) && enregistrer(brouillon))
        cout << "Manga supprime et sauvegarde.\n";
}

// Lors d'une modification, Entree garde la valeur ; - efface les valeurs facultatives.
static string texteModifiable(const string& etiquette, const string& ancien,
                              bool modification, bool facultatif = true)
{
    while (true)
    {
        cout << etiquette;
        if (modification && !ancien.empty()) cout << " [" << ancien << "]";
        cout << " : ";
        string saisie;
        if (!getline(cin, saisie)) throw ios_base::failure("Fin de saisie");
        if (saisie.empty() && modification && (facultatif || !ancien.empty()))
            return ancien;
        if (saisie == "-" && facultatif) return "";
        if (saisie.find_first_not_of(" \t\r\n") != string::npos)
            return saisie;
        if (facultatif)
            return "";
        cout << "Valeur obligatoire.\n";
    }
}

static string joindreListe(const vector<string>& liste)
{
    string resultat;
    for (size_t i = 0; i < liste.size(); ++i)
    {
        if (i) resultat += ", ";
        resultat += liste[i];
    }
    return resultat;
}

static vector<string> listeModifiable(const string& etiquette, const vector<string>& ancienne,
                                     bool modification)
{
    string texte = texteModifiable(etiquette + " (separer par virgules)",
                                  joindreListe(ancienne), modification);
    // Conserver la liste originale exactement si le champ n'a pas change.
    if (modification && texte == joindreListe(ancienne)) return ancienne;
    vector<string> resultat;
    stringstream flux(texte);
    string mot;
    while (getline(flux, mot, ','))
    {
        size_t debut = mot.find_first_not_of(" \t");
        size_t fin = mot.find_last_not_of(" \t");
        if (debut != string::npos) resultat.push_back(mot.substr(debut, fin - debut + 1));
    }
    return resultat;
}

template<typename T>
static optional<T> nombreModifiable(const string& nom, optional<T> ancien,
                                   bool modification, T minimum, T maximum)
{
    while (true)
    {
        cout << nom << " (-1 si inconnu)";
        if (modification)
        {
            cout << " [";
            if (ancien) cout << *ancien;
            else cout << "Inconnu";
            cout << "]";
        }
        cout << " : ";
        string saisie;
        if (!getline(cin, saisie)) throw ios_base::failure("Fin de saisie");
        if (saisie.empty()) return modification ? ancien : nullopt;
        stringstream flux(saisie);
        T valeur;
        char reste;
        if (flux >> valeur && !(flux >> reste) && std::isfinite(static_cast<double>(valeur)))
        {
            if (valeur == static_cast<T>(-1)) return nullopt;
            if (valeur >= minimum && valeur <= maximum) return valeur;
        }
        cout << "Valeur invalide. Reessayez.\n";
    }
}

static Personnage saisirPersonnage(int id, const Personnage* ancien)
{
    bool mod = ancien != nullptr;
    if (mod) cout << "Entree = garder ; - = effacer un texte ; -1 = valeur numerique inconnue.\n";
    else cout << "Laisser vides les champs facultatifs inconnus.\n";
    string nom = texteModifiable("Nom", mod ? ancien->getNom() : "", mod, false);
    auto age = nombreModifiable<int>("Age en ans", mod ? ancien->getAge() : nullopt, mod, 0, 1000000);
    auto taille = nombreModifiable<double>("Taille en cm", mod ? ancien->getTaille() : nullopt,
                                           mod, 0.01, 1000000000.0);
    string role = texteModifiable("Role", mod ? ancien->getRole() : "", mod);
    string description = texteModifiable("Description", mod ? ancien->getDescription() : "", mod);
    auto capacites = listeModifiable("Capacites", mod ? ancien->getCapacites() : vector<string>{}, mod);
    string image = texteModifiable("Chemin relatif de l'image", mod ? ancien->getImage() : "", mod);
    return Personnage(id, nom, age, taille, role, description, capacites, image);
}

void Application::ajouterPersonnage(int mangaId)
{
    Bibliotheque brouillon = bibliotheque;
    Manga* manga = brouillon.rechercherParId(mangaId);
    if (!manga) return;
    cout << "ID du nouveau personnage : ";
    int id = lireEntier();
    if (id <= 0 || manga->rechercherPersonnageParId(id))
    {
        cout << "ID de personnage invalide ou deja utilise dans ce manga.\n";
        return;
    }
    Personnage perso = saisirPersonnage(id, nullptr);
    if (manga->ajouterPersonnage(perso) && enregistrer(brouillon))
        cout << "Personnage ajoute et sauvegarde.\n";
}

void Application::modifierPersonnage(int mangaId)
{
    Bibliotheque brouillon = bibliotheque;
    Manga* manga = brouillon.rechercherParId(mangaId);
    if (!manga) return;
    cout << "ID du personnage a modifier : ";
    int id = lireEntier();
    const Personnage* ancien = manga->rechercherPersonnageParId(id);
    if (!ancien)
    {
        cout << "Personnage introuvable.\n";
        return;
    }
    Personnage perso = saisirPersonnage(id, ancien);
    if (manga->modifierPersonnage(perso) && enregistrer(brouillon))
        cout << "Personnage modifie et sauvegarde.\n";
}

void Application::supprimerPersonnage(int mangaId)
{
    Bibliotheque brouillon = bibliotheque;
    Manga* manga = brouillon.rechercherParId(mangaId);
    if (!manga) return;
    cout << "ID du personnage a supprimer : ";
    int id = lireEntier();
    const Personnage* ancien = manga->rechercherPersonnageParId(id);
    if (!ancien)
    {
        cout << "Personnage introuvable.\n";
        return;
    }
    cout << "Supprimer " << ancien->getNom() << " ? (1 = Oui, 0 = Non) : ";
    if (lireEntier() != 1)
    {
        cout << "Suppression annulee.\n";
        return;
    }
    if (manga->supprimerPersonnage(id) && enregistrer(brouillon))
        cout << "Personnage supprime et sauvegarde.\n";
}

void Application::menuGestionPersonnages()
{
    cout << "\nID du manga : ";
    int id = lireEntier();
    while (true)
    {
        // Rechercher a nouveau : apres une sauvegarde les pointeurs ont change.
        const Manga* manga = bibliotheque.rechercherParId(id);
        if (!manga)
        {
            cout << "Manga introuvable.\n";
            return;
        }
        cout << "\n===== GESTION DES PERSONNAGES : " << manga->getTitre() << " =====\n";
        manga->afficherPersonnages();
        cout << "1. Ajouter un personnage\n2. Modifier un personnage\n"
             << "3. Supprimer un personnage\n4. Consulter les fiches\n"
             << "0. Retour\nVotre choix : ";
        switch (lireEntier())
        {
            case 1: ajouterPersonnage(id); break;
            case 2: modifierPersonnage(id); break;
            case 3: supprimerPersonnage(id); break;
            case 4: menuPersonnages(*manga); break;
            case 0: return;
            default: cout << "Choix invalide.\n";
        }
    }
}

void Application::modifierInformations()
{
    cout << "\n===== INFORMATIONS COMPLEMENTAIRES =====\nID du manga : ";
    int id = lireEntier();
    Bibliotheque brouillon = bibliotheque;
    Manga* manga = brouillon.rechercherParId(id);
    if (!manga)
    {
        cout << "Manga introuvable.\n";
        return;
    }
    cout << "Entree = garder ; - = effacer.\n";
    string original = texteModifiable("Titre original", manga->getTitreOriginal(), true);
    auto alternatifs = listeModifiable("Titres alternatifs", manga->getTitresAlternatifs(), true);
    string auteur = texteModifiable("Auteur", manga->getAuteur(), true);
    string date = texteModifiable("Date de publication", manga->getDatePublication(), true);
    string statut = texteModifiable("Statut", manga->getStatut(), true);
    string synopsis = texteModifiable("Synopsis", manga->getSynopsis(), true);
    auto genres = listeModifiable("Genres", manga->getGenres(), true);
    Media media = manga->getMedia();
    media.couverture = texteModifiable("Chemin couverture", media.couverture, true);
    media.bandeAnnonce = texteModifiable("Chemin bande-annonce", media.bandeAnnonce, true);
    media.audio = texteModifiable("Chemin audio", media.audio, true);
    manga->setInformationsComplementaires(original, alternatifs, auteur, date, statut, synopsis, genres);
    manga->setMedia(media);
    if (enregistrer(brouillon))
        cout << "Informations complementaires sauvegardees.\n";
}

void Application::menuGestion()
{
    cout << "\n===== GESTION ET SAUVEGARDE =====\n"
         << "1. Ajouter un manga\n2. Modifier un manga\n"
         << "3. Supprimer un manga\n4. Gerer les personnages\n"
         << "5. Modifier les informations complementaires / medias\n"
         << "0. Retour\nVotre choix : ";
    switch (lireEntier())
    {
        case 1: ajouter(); break;
        case 2: modifier(); break;
        case 3: supprimer(); break;
        case 4: menuGestionPersonnages(); break;
        case 5: modifierInformations(); break;
        case 0: break;
        default: cout << "Choix invalide.\n";
    }
}

void Application::menuParametres()
{
    cout << "\n===== PARAMETRES =====\n1. Nombre total de mangas\n"
         << "2. Recharger le fichier JSON\n0. Retour\nVotre choix : ";
    switch (lireEntier())
    {
        case 1: cout << "Total : " << bibliotheque.nombreMangas() << " mangas.\n"; break;
        case 2:
            cout << "Recharger le dernier catalogue sauvegarde sur disque ?\n"
                 << "Confirmer ? (1 = Oui, 0 = Non) : ";
            if (lireEntier() == 1)
            {
                if (bibliotheque.charger(fichierActuel))
                {
                    bibliotheque.trierParId();
                    cout << "Chargement reussi.\n";
                }
                else
                    cout << "Echec : ancienne collection conservee.\n";
            }
            break;
        case 0: break;
        default: cout << "Choix invalide.\n";
    }
}

// Commandes textuelles : n'intercepte pas les touches du logiciel hote.
// Le F11 physique de VS Code appartient a VS Code, pas au programme C++.
int Application::lireChoixPrincipal()
{
    while (true)
    {
        string ligne;
        if (!getline(cin, ligne))
            return 0;

        size_t debut = ligne.find_first_not_of(" \t\r");
        size_t fin = ligne.find_last_not_of(" \t\r");
        string commande = debut == string::npos ? "" : ligne.substr(debut, fin - debut + 1);
        transform(commande.begin(), commande.end(), commande.begin(),
                  [](unsigned char c) { return static_cast<char>(tolower(c)); });

        if (commande == "f11")
            ConsoleService::basculerPleinEcran();
        else if (commande == "esc" || commande == "echap")
            ConsoleService::modeFenetre();
        else if (commande == "q")
        {
            cout << "Confirmer la sortie ? (1 = Oui, 0 = Non) : ";
            if (lireEntier() == 1)
                return 0;
            cout << "Sortie annulee.\n";
        }
        else
        {
            int valeur;
            char reste;
            stringstream flux(commande);
            if (flux >> valeur && !(flux >> reste))
                return valeur;
            cout << "Saisie invalide.\n";
        }
        afficherMenu();
    }
}

void Application::menuAffichage()
{
    int choix;
    do
    {
        cout << "\n===== AFFICHAGE CONSOLE =====\n"
             << "1. Essayer le basculement plein ecran\n"
             << "2. Revenir au mode fenetre\n"
             << "3. Dimensions actuelles\n"
             << "0. Retour au menu principal\nVotre choix : ";
        choix = lireEntier();
        switch (choix)
        {
            case 1: ConsoleService::basculerPleinEcran(); break;
            case 2: ConsoleService::modeFenetre(); break;
            case 3: ConsoleService::dimensions(); break;
            case 0: break;
            default: cout << "Choix invalide.\n";
        }
    } while (choix != 0);
}

void Application::menuDisposition()
{
    cout << "\n===== DISPOSITION DU MENU =====\n"
         << "Position actuelle : " << interface.nomDisposition() << '\n'
         << "1. Horizontal en haut\n"
         << "2. Horizontal en bas\n"
         << "3. Vertical a gauche\n"
         << "4. Vertical a droite\n"
         << "0. Retour\nVotre choix : ";
    int choix = lireEntier();
    if (choix != 0)
        interface.modifierDisposition(choix);
}

void Application::traiterChoixUtilisateur(int choix)
{
    switch (choix)
    {
        case 1: bibliotheque.afficher(); break;
        case 2: menuRecherche(); break;
        case 3: bibliotheque.afficherTop5(); break;
        case 4: menuTri(); break;
        case 5: consulterDetails(); break;
        case 6: audio.arreter(); menuGestion(); break;
        case 7: filtrerScore(); break;
        case 8: audio.arreter(); menuParametres(); break;
        case 9: rechercherPersonnage(); break;
        case 12: galerie(); break;
        case 13: menuAudio(ambiance); break;
        case 14: demonstration(); break;
        case 10: menuAffichage(); break;
        case 11: menuDisposition(); break;
        case 0: cout << "Au revoir !\n"; break;
        default: cout << "Choix invalide. Reessayez.\n";
    }
}

int Application::executer(const string& nomFichier)
{
    Media fond;
    fond.audio = "assets/audio/ambiance_lecture.mp3";
    fond.volume = 35;
    ambiance.selectionner(-2, fond);
    fichierActuel = nomFichier;
    if (!bibliotheque.charger(fichierActuel))
        return 1;
    bibliotheque.trierParId();
    interface.chargerConfig();
    string ligne;

    while (true)
    {
        ConsoleService::effacer();
        afficherMenu();
        int choix = lireChoixPrincipal();

        if (choix == 0)
        {
            traiterChoixUtilisateur(0);
            break;
        }

        ConsoleService::effacer();
        string action = InterfaceConsole::nomAction(choix);
        interface.afficherNavigation(action);
        traiterChoixUtilisateur(choix);
        interface.memoriserAction(action);

        // Les resultats restent visibles jusqu'au retour explicite.
        cout << "\nAppuyez sur Entree pour revenir au menu principal...";
        if (!getline(cin, ligne))
            break;
    }
    return 0;
}
