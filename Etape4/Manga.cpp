#include "Manga.h"
#include <iostream>
#include <iomanip>

// Constructeur par defaut.
Manga::Manga()
    : id(0), titre(""), chapitres(nullopt), score(0.0)
{
}

// Constructeur avec parametres.
Manga::Manga(int id, string titre,
             optional<int> chapitres, double score)
    : id(id), titre(titre),
      chapitres(chapitres), score(score)
{
}

// Recuperation de l'identifiant.
int Manga::getId() const
{
    return id;
}

// Recuperation du titre.
string Manga::getTitre() const
{
    return titre;
}

// Recuperation du nombre de chapitres.
optional<int> Manga::getChapitres() const
{
    return chapitres;
}

// Recuperation du score.
double Manga::getScore() const
{
    return score;
}

// Modification du titre.
void Manga::setTitre(string titre)
{
    this->titre = titre;
}

// Modification du nombre de chapitres.
void Manga::setChapitres(optional<int> chapitres)
{
    this->chapitres = chapitres;
}

// Modification du score.
void Manga::setScore(double score)
{
    this->score = score;
}

// Affichage des informations du manga.
void Manga::afficherInformations() const
{
    cout << left << setw(10) << id
         << setw(45) << titre;

    if (chapitres.has_value())
        cout << setw(10) << chapitres.value();
    else
        cout << setw(10) << "?";

    cout << fixed << setprecision(2)
         << score << endl;
}