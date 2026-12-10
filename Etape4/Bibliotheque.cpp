#include "Bibliotheque.h"
#include "json.hpp"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <optional>
#include <cctype>

using namespace std;
using json = nlohmann::json;

// 1. Chargement des mangas depuis le JSON.
bool Bibliotheque::charger(const string& nomFichier)
{
    ifstream fichier(nomFichier);

    if (!fichier.is_open())
    {
        cerr << "Erreur : impossible d'ouvrir le fichier." << endl;
        return false;
    }

    json document;

    try
    {
        document = json::parse(fichier);
    }
    catch (const json::exception& e)
    {
        cerr << "Erreur JSON : " << e.what() << endl;
        return false;
    }

    if (!document.contains("data") ||
        !document["data"].is_array())
    {
        cerr << "Tableau data absent ou invalide." << endl;
        return false;
    }

    mangas.clear();

    for (const auto& element : document["data"])
    {
        if (!element.contains("mal_id") ||
            !element["mal_id"].is_number_integer() ||
            !element.contains("title") ||
            !element["title"].is_string() ||
            !element.contains("score") ||
            !element["score"].is_number())
        {
            continue;
        }

        int id = element["mal_id"].get<int>();
        string titre = element["title"].get<string>();
        double score = element["score"].get<double>();

        optional<int> chapitres = nullopt;

        if (element.contains("chapters") &&
            element["chapters"].is_number_integer())
        {
            chapitres = element["chapters"].get<int>();
        }

        ajouterManga(Manga(id, titre, chapitres, score));
    }

    return true;
}

// 2. Ajout d'un manga.
void Bibliotheque::ajouterManga(const Manga& manga)
{
    mangas.push_back(manga);
}

// 3. Suppression d'un manga.
bool Bibliotheque::supprimerManga(int id)
{
    for (auto it = mangas.begin(); it != mangas.end(); ++it)
    {
        if (it->getId() == id)
        {
            mangas.erase(it);
            return true;
        }
    }

    return false;
}

// 4. Recherche par titre.
vector<Manga> Bibliotheque::rechercherParTitre(
    const string& titre) const
{
    vector<Manga> resultats;
    string recherche = titre;

    transform(recherche.begin(), recherche.end(),
              recherche.begin(),
              [](unsigned char c)
              {
                  return tolower(c);
              });

    for (const Manga& manga : mangas)
    {
        string nom = manga.getTitre();

        transform(nom.begin(), nom.end(), nom.begin(),
                  [](unsigned char c)
                  {
                      return tolower(c);
                  });

        if (nom.find(recherche) != string::npos)
        {
            resultats.push_back(manga);
        }
    }

    return resultats;
}

// 5. Recherche par identifiant.
Manga* Bibliotheque::rechercherParId(int id)
{
    for (Manga& manga : mangas)
    {
        if (manga.getId() == id)
        {
            return &manga;
        }
    }

    return nullptr;
}

// 6. Tri par identifiant.
void Bibliotheque::trierParId()
{
    sort(mangas.begin(), mangas.end(),
         [](const Manga& a, const Manga& b)
         {
             return a.getId() < b.getId();
         });
}

// 7. Tri par titre.
void Bibliotheque::trierParTitre()
{
    sort(mangas.begin(), mangas.end(),
         [](const Manga& a, const Manga& b)
         {
             return a.getTitre() < b.getTitre();
         });
}

// 8. Tri par nombre de chapitres.
void Bibliotheque::trierParChapitres()
{
    sort(mangas.begin(), mangas.end(),
         [](const Manga& a, const Manga& b)
         {
             return a.getChapitres().value_or(-1) >
                    b.getChapitres().value_or(-1);
         });
}

// 9. Tri par score.
void Bibliotheque::trierParScore()
{
    sort(mangas.begin(), mangas.end(),
         [](const Manga& a, const Manga& b)
         {
             return a.getScore() > b.getScore();
         });
}

// 10. Affichage de la collection.
void Bibliotheque::afficher() const
{
    cout << left
         << setw(8) << "ID"
         << setw(40) << "Titre"
         << setw(10) << "Chap."
         << setw(8) << "Score" << endl;

    cout << string(66, '-') << endl;

    for (const Manga& manga : mangas)
    {
        manga.afficherInformations();
    }

    cout << "\nTotal : "
         << nombreMangas() << " mangas." << endl;
}

// 11. Affichage des cinq meilleurs mangas.
void Bibliotheque::afficherTop5() const
{
    vector<Manga> classement = mangas;

    sort(classement.begin(), classement.end(),
         [](const Manga& a, const Manga& b)
         {
             return a.getScore() > b.getScore();
         });

    cout << "\n===== TOP 5 MANGAS =====\n";

    for (size_t i = 0; i < classement.size() && i < 5; i++)
    {
        classement[i].afficherInformations();
    }
}

// 12. Nombre total de mangas.
int Bibliotheque::nombreMangas() const
{
    return static_cast<int>(mangas.size());
}