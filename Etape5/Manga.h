#ifndef MANGA_H
#define MANGA_H

#include <string>
#include <optional>

using namespace std;

// Declaration de la classe Manga.
class Manga
{
private:
    int id;
    string titre;
    optional<int> chapitres;
    double score;

public:
    // Constructeurs.
    Manga();
    Manga(int id, string titre,
          optional<int> chapitres, double score);

    // Getters.
    int getId() const;
    string getTitre() const;
    optional<int> getChapitres() const;
    double getScore() const;

    // Setters.
    void setTitre(string titre);
    void setChapitres(optional<int> chapitres);
    void setScore(double score);

    // Affichage des informations.
    void afficherInformations() const;
};

#endif