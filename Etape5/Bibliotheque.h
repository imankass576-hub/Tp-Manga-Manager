#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H

#include <vector>
#include <string>
#include "Manga.h"

using namespace std;

class Bibliotheque
{
private:
    vector<Manga> mangas;

public:
    bool charger(const string& nomFichier);

    void ajouterManga(const Manga& manga);
    bool supprimerManga(int id);

    // Recherche.
    vector<Manga> rechercherParTitre(const string& titre) const;
    Manga* rechercherParId(int id);

    // Methodes de tri.
    void trierParId();
    void trierParTitre();
    void trierParChapitres();
    void trierParScore();
    void trierMultiCriteres();

    // Filtrage par score minimal.
    vector<Manga> filtrerParScore(double scoreMinimal) const;

    // Affichage.
    void afficher() const;
    void afficherTop5() const;

    int nombreMangas() const;
};

#endif