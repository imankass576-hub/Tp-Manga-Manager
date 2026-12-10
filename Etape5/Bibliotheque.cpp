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

// Normalisation d'un texte en minuscules.
static string minuscules(string texte)
{
    transform(texte.begin(), texte.end(), texte.begin(),
              [](unsigned char c)
              {
                  return tolower(c);
              });

    return texte;
}

// Comparaison par score puis par titre.
static bool comparerScoreTitre(const Manga& a, const Manga& b)
{
    if (a.getScore() != b.getScore())
    {
        return a.getScore() > b.getScore();
    }

    if (minuscules(a.getTitre()) != minuscules(b.getTitre()))
    {
        return minuscules(a.getTitre()) <
               minuscules(b.getTitre());
    }

    return a.getId() < b.getId();
}

// 1. Chargement des mangas.
bool Bibliotheque::charger(const string& nomFichier)
{
    ifstream fichier(nomFichier);

    if (!fichier.is_open())
    {
        cerr << "Erreur : impossible d'ouvrir le fichier.\n";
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
        cerr << "Tableau data absent ou invalide.\n";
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

// 3. Suppression avec remove_if.
bool Bibliotheque::supprimerManga(int id)
{
    auto nouvelleFin = remove_if(
        mangas.begin(), mangas.end(),
        [id](const Manga& manga)
        {
            return manga.getId() == id;
        });

    if (nouvelleFin == mangas.end())
    {
        return false;
    }

    mangas.erase(nouvelleFin, mangas.end());

    return true;
}

// 4. Recherche partielle par titre.
vector<Manga> Bibliotheque::rechercherParTitre(
    const string& titre) const
{
    vector<Manga> resultats;
    string recherche = minuscules(titre);

    for (const Manga& manga : mangas)
    {
        if (minuscules(manga.getTitre()).find(recherche)
            != string::npos)
        {
            resultats.push_back(manga);
        }
    }

    return resultats;
}

// 5. Recherche par identifiant avec find_if.
Manga* Bibliotheque::rechercherParId(int id)
{
    auto it = find_if(
        mangas.begin(), mangas.end(),
        [id](const Manga& manga)
        {
            return manga.getId() == id;
        });

    if (it != mangas.end())
    {
        return &(*it);
    }

    return nullptr;
}

// 6. Tri par identifiant croissant.
void Bibliotheque::trierParId()
{
    sort(mangas.begin(), mangas.end(),
         [](const Manga& a, const Manga& b)
         {
             return a.getId() < b.getId();
         });
}

// 7. Tri par titre alphabetique.
void Bibliotheque::trierParTitre()
{
    sort(mangas.begin(), mangas.end(),
         [](const Manga& a, const Manga& b)
         {
             return minuscules(a.getTitre()) <
                    minuscules(b.getTitre());
         });
}

// 8. Tri par nombre de chapitres.
void Bibliotheque::trierParChapitres()
{
    sort(mangas.begin(), mangas.end(),
         [](const Manga& a, const Manga& b)
         {
             // Les chapitres inconnus sont places a la fin.
             int chapA = a.getChapitres().value_or(-1);
             int chapB = b.getChapitres().value_or(-1);

             if (chapA != chapB)
             {
                 return chapA > chapB;
             }

             return minuscules(a.getTitre()) <
                    minuscules(b.getTitre());
         });
}

// 9. Tri par score decroissant.
void Bibliotheque::trierParScore()
{
    sort(mangas.begin(), mangas.end(),
         [](const Manga& a, const Manga& b)
         {
             return a.getScore() > b.getScore();
         });
}

// 10. Tri multicriteres.
void Bibliotheque::trierMultiCriteres()
{
    sort(mangas.begin(), mangas.end(),
         comparerScoreTitre);
}

// 11. Filtrage par score minimal.
vector<Manga> Bibliotheque::filtrerParScore(
    double scoreMinimal) const
{
    vector<Manga> resultats;

    for (const Manga& manga : mangas)
    {
        if (manga.getScore() >= scoreMinimal)
        {
            resultats.push_back(manga);
        }
    }

    sort(resultats.begin(), resultats.end(),
         comparerScoreTitre);

    return resultats;
}

// 12. Affichage de la collection.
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
         << nombreMangas() << " mangas.\n";
}

// 13. Affichage des cinq meilleurs mangas.
void Bibliotheque::afficherTop5() const
{
    vector<Manga> classement = mangas;

    sort(classement.begin(), classement.end(),
         comparerScoreTitre);

    cout << "\n===== TOP 5 MANGAS =====\n";

    if (classement.empty())
    {
        cout << "Aucun manga disponible.\n";
        return;
    }

    size_t nombre = min(size_t(5), classement.size());

    for (size_t i = 0; i < nombre; i++)
    {
        classement[i].afficherInformations();
    }
}

// 14. Nombre total de mangas.
int Bibliotheque::nombreMangas() const
{
    return static_cast<int>(mangas.size());
}