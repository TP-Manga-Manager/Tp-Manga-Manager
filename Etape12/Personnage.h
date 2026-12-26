#ifndef PERSONNAGE_H
#define PERSONNAGE_H

#include <string>
#include <optional>
#include <vector>

class Personnage
{
private:
    int id;
    std::string nom;
    std::optional<int> age;
    std::optional<double> taille;
    std::string role;
    std::string description;
    std::vector<std::string> capacites;
    std::string image;

public:
    Personnage(int id, std::string nom, std::optional<int> age,
               std::optional<double> taille, std::string role,
               std::string description, std::vector<std::string> capacites,
               std::string image);

    int getId() const;
    const std::string& getNom() const;
    std::optional<int> getAge() const;
    std::optional<double> getTaille() const;
    const std::string& getRole() const;
    const std::string& getDescription() const;
    const std::vector<std::string>& getCapacites() const;
    const std::string& getImage() const;

    void afficherResume() const;
    void afficherFiche() const;
};

#endif
