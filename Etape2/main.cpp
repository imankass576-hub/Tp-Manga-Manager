#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

// Structure representant un manga.
struct Manga
{
    int id;
    string titre;
    int chapitres;
    double score;
};

int main()
{
    // Vecteur contenant les mangas.
    vector<Manga> liste;

    // Ouverture du fichier JSON.
    ifstream fichier("mangas.json");

    if (!fichier.is_open())
    {
        cerr << "Erreur : impossible d'ouvrir mangas.json."
             << endl;
        return 1;
    }

    // Lecture complete du fichier.
    stringstream buffer;
    buffer << fichier.rdbuf();

    string contenu = buffer.str();

    fichier.close();

    json document;

    // Analyse du contenu JSON.
    try
    {
        document = json::parse(contenu);
    }
    catch (const json::parse_error& e)
    {
        cerr << "Erreur de parsing JSON : "
             << e.what() << endl;
        return 1;
    }

    // Verification du tableau data.
    if (!document.is_object() ||
        !document.contains("data") ||
        !document["data"].is_array())
    {
        cerr << "Erreur : tableau data absent ou invalide."
             << endl;
        return 1;
    }

    int mangasIgnores = 0;

    // Parcours du tableau data.
    for (const auto& obj : document["data"])
    {
        try
        {
            Manga m;

            // Verification de l'objet JSON.
            if (!obj.is_object())
            {
                throw runtime_error("Objet manga invalide.");
            }

            // Verification de l'identifiant.
            if (!obj.contains("mal_id") ||
                !obj["mal_id"].is_number_integer())
            {
                throw runtime_error("Identifiant absent ou invalide.");
            }

            m.id = obj["mal_id"].get<int>();

            // Verification du titre.
            if (!obj.contains("title") ||
                !obj["title"].is_string())
            {
                throw runtime_error("Titre absent ou invalide.");
            }

            m.titre = obj["title"].get<string>();

            // Gestion du champ facultatif chapters.
            if (!obj.contains("chapters") ||
                obj["chapters"].is_null())
            {
                m.chapitres = -1;
            }
            else if (obj["chapters"].is_number_integer())
            {
                m.chapitres = obj["chapters"].get<int>();
            }
            else
            {
                throw runtime_error("Nombre de chapitres invalide.");
            }

            // Gestion du champ facultatif score.
            if (!obj.contains("score") ||
                obj["score"].is_null())
            {
                m.score = -1.0;
            }
            else if (obj["score"].is_number())
            {
                m.score = obj["score"].get<double>();
            }
            else
            {
                throw runtime_error("Score invalide.");
            }

            // Ajout du manga valide dans le vecteur.
            liste.push_back(m);
        }
        catch (const exception& e)
        {
            cerr << "Manga ignore : "
                 << e.what() << endl;

            mangasIgnores++;
        }
    }

    // Tri des mangas par identifiant croissant.
    sort(liste.begin(), liste.end(),
         [](const Manga& a, const Manga& b)
         {
             return a.id < b.id;
         });

    // Affichage de l'en-tete du tableau.
    cout << left
         << setw(8) << "ID"
         << setw(38) << "Titre"
         << setw(10) << "Chap."
         << "Score\n";

    cout << string(66, '-') << "\n";

    // Affichage des mangas.
    for (const auto& m : liste)
    {
        string titreAffiche = (m.titre.size() > 35)
                             ? m.titre.substr(0, 32) + "..."
                             : m.titre;

        cout << left
             << setw(8) << m.id
             << setw(38) << titreAffiche
             << setw(10)
             << (m.chapitres < 0
                 ? string("?")
                 : to_string(m.chapitres));

        // Affichage du score.
        if (m.score < 0)
        {
            cout << "?";
        }
        else
        {
            cout << fixed << setprecision(2)
                 << m.score;
        }

        cout << "\n";
    }

    // Affichage du nombre total de mangas charges.
    cout << "\nTotal charge : "
         << liste.size()
         << " mangas.\n";

    // Rapport de validation.
    cout << "Mangas ignores : "
         << mangasIgnores << endl;

    return 0;
}