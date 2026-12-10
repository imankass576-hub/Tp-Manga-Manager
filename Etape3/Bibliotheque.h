#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H
#include <vector>
#include <string>
#include "Manga.h"

using namespace std;

// Classe permettant de gerer une collection de mangas.
class Bibliotheque
{
private:
    // Vecteur contenant les objets Manga.
    vector<Manga> mangas;

public:
    // Chargement des mangas depuis un fichier JSON.
    bool charger(const string& nomFichier);

    // Ajout d'un manga.
    void ajouterManga(const Manga& manga);

    // Suppression d'un manga par son identifiant.
    bool supprimerManga(int id);

    // Recherche des mangas par titre.
    vector<Manga> rechercherParTitre(const string& titre) const;

    // Methodes de tri.
    void trierParId();
    void trierParTitre();
    void trierParChapitres();
    void trierParScore();

    // Affichage de la collection.
    void afficher() const;

    // Nombre de mangas dans la collection.
    int nombreMangas() const;
};

#endif