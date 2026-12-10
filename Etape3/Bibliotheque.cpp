#include "Bibliotheque.h"
#include "json.hpp"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <optional>

using namespace std;
using json = nlohmann::json;

// ============================================
// 1. CHARGEMENT DES MANGAS DEPUIS LE JSON
// ============================================

bool Bibliotheque::charger(const string &nomFichier)
{
    // Ouverture du fichier JSON.
    ifstream fichier(nomFichier);

    // Verification de l'ouverture du fichier.
    if (!fichier.is_open())
    {
        cerr << "Erreur : impossible d'ouvrir le fichier." << endl;
        return false;
    }

    json document;

    // Analyse du contenu JSON.
    try
    {
        document = json::parse(fichier);
    }
    catch (const json::exception &e)
    {
        cerr << "Erreur de parsing JSON : " << e.what() << endl;
        return false;
    }

    // Verification de la presence du tableau data.
    if (!document.contains("data") || !document["data"].is_array())
    {
        cerr << "Erreur : tableau data absent ou invalide." << endl;
        return false;
    }

    // Vidage de l'ancienne collection.
    mangas.clear();

    // Parcours des mangas du fichier JSON.
    for (const auto &element : document["data"])
    {
        // Verification des champs obligatoires.
        if (!element.contains("mal_id") ||
            !element["mal_id"].is_number_integer() ||
            !element.contains("title") ||
            !element["title"].is_string() ||
            !element.contains("score") ||
            !element["score"].is_number())
        {
            cerr << "Manga invalide ignore." << endl;
            continue;
        }

        // Extraction des informations du manga.
        int id = element["mal_id"].get<int>();
        string titre = element["title"].get<string>();
        double score = element["score"].get<double>();

        // Gestion du nombre de chapitres inconnu.
        optional<int> chapitres = nullopt;

        // Verification du champ facultatif chapters.
        if (element.contains("chapters") &&
            element["chapters"].is_number_integer())
        {
            chapitres = element["chapters"].get<int>();
        }

        // Creation d'un objet Manga.
        Manga manga(id, titre, chapitres, score);

        // Ajout du manga dans la collection.
        ajouterManga(manga);
    }

    return true;
}

// ============================================
// 2. AJOUT D'UN MANGA
// ============================================

void Bibliotheque::ajouterManga(const Manga &manga)
{
    // Ajout du manga a la fin du vecteur.
    mangas.push_back(manga);
}

// ============================================
// 3. SUPPRESSION D'UN MANGA
// ============================================

bool Bibliotheque::supprimerManga(int id)
{
    // Recherche du manga par son identifiant.
    for (auto it = mangas.begin(); it != mangas.end(); ++it)
    {
        if (it->getId() == id)
        {
            // Suppression du manga trouve.
            mangas.erase(it);
            return true;
        }
    }

    // Aucun manga correspondant.
    return false;
}

// ============================================
// 4. RECHERCHE PAR TITRE
// ============================================

vector<Manga> Bibliotheque::rechercherParTitre(
    const string &titre) const
{
    // Vecteur contenant les resultats.
    vector<Manga> resultats;

    // Parcours de la collection.
    for (const Manga &manga : mangas)
    {
        // Recherche du texte dans le titre.
        if (manga.getTitre().find(titre) != string::npos)
        {
            resultats.push_back(manga);
        }
    }

    return resultats;
}

// ============================================
// 5. TRI PAR IDENTIFIANT
// ============================================

void Bibliotheque::trierParId()
{
    // Tri par identifiant croissant.
    sort(mangas.begin(), mangas.end(),
         [](const Manga &a, const Manga &b)
         {
             return a.getId() < b.getId();
         });
}

// ============================================
// 6. TRI PAR TITRE
// ============================================

void Bibliotheque::trierParTitre()
{
    // Tri par ordre alphabetique.
    sort(mangas.begin(), mangas.end(),
         [](const Manga &a, const Manga &b)
         {
             return a.getTitre() < b.getTitre();
         });
}

// ============================================
// 7. TRI PAR NOMBRE DE CHAPITRES
// ============================================

void Bibliotheque::trierParChapitres()
{
    // Tri decroissant avec les valeurs inconnues a la fin.
    sort(mangas.begin(), mangas.end(),
         [](const Manga &a, const Manga &b)
         {
             return a.getChapitres().value_or(-1) >
                    b.getChapitres().value_or(-1);
         });
}

// ============================================
// 8. TRI PAR SCORE
// ============================================

void Bibliotheque::trierParScore()
{
    // Tri du meilleur score au plus faible.
    sort(mangas.begin(), mangas.end(),
         [](const Manga &a, const Manga &b)
         {
             return a.getScore() > b.getScore();
         });
}

// ============================================
// 9. AFFICHAGE DES MANGAS
// ============================================

void Bibliotheque::afficher() const
{
    // Affichage des titres des colonnes.
    cout << left
         << setw(8) << "ID"
         << setw(40) << "Titre"
         << setw(10) << "Chap."
         << setw(8) << "Score" << endl;

    cout << string(66, '-') << endl;

    // Affichage de chaque objet Manga.
    for (const Manga &manga : mangas)
    {
        manga.afficherInformations();
    }

    // Affichage du nombre total de mangas.
    cout << endl;
    cout << "Total charge : "
         << nombreMangas() << " mangas." << endl;
}

// ============================================
// 10. NOMBRE TOTAL DE MANGAS
// ============================================

int Bibliotheque::nombreMangas() const
{
    // Retourne la taille du vecteur.
    return static_cast<int>(mangas.size());
}