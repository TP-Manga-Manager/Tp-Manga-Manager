#include "Personnage.h"
#include <iostream>
#include <utility>
#include <iomanip>

using namespace std;

Personnage::Personnage(int id, string nom, optional<int> age,
                       optional<double> taille, string role,
                       string description, vector<string> capacites, string image)
    : id(id), nom(move(nom)), age(age), taille(taille), role(move(role)),
      description(move(description)), capacites(move(capacites)), image(move(image))
{
}

int Personnage::getId() const { return id; }
const string& Personnage::getNom() const { return nom; }
optional<int> Personnage::getAge() const { return age; }
optional<double> Personnage::getTaille() const { return taille; }
const string& Personnage::getRole() const { return role; }
const string& Personnage::getDescription() const { return description; }
const vector<string>& Personnage::getCapacites() const { return capacites; }
const string& Personnage::getImage() const { return image; }

static string connu(const string& valeur)
{
    return valeur.empty() ? "Non renseigne" : valeur;
}

void Personnage::afficherResume() const
{
    cout << id << " - " << nom << " (" << connu(role) << ")\n";
}

void Personnage::afficherFiche() const
{
    cout << "\n===== FICHE PERSONNAGE =====\n"
         << "ID : " << id << '\n'
         << "Nom : " << nom << '\n'
         << "Age : ";
    if (age) cout << *age << " ans\n";
    else cout << "Inconnu\n";
    cout << "Taille : ";
    if (taille) cout << fixed << setprecision(1) << *taille << " cm\n";
    else cout << "Inconnue\n";
    cout << "Role : " << connu(role) << '\n'
         << "Description : " << connu(description) << '\n'
         << "Capacites : ";
    if (capacites.empty()) cout << "Non renseigne";
    for (size_t i = 0; i < capacites.size(); ++i)
    {
        if (i != 0) cout << ", ";
        cout << capacites[i];
    }
    cout << "\nImage : " << connu(image) << '\n';
}
