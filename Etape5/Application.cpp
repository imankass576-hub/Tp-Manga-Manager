#include "Application.h"
#include <iostream>
#include <sstream>
#include <optional>
#include <cstdlib>
#include <iomanip>

using namespace std;

// 1. Validation d'un entier.
int Application::lireEntier()
{
    string ligne;
    int valeur;
    char reste;

    while (true)
    {
        if (!getline(cin, ligne))
        {
            exit(0);
        }

        stringstream flux(ligne);

        if (flux >> valeur && !(flux >> reste))
        {
            return valeur;
        }

        cout << "Saisie invalide. Entrez un entier : ";
    }
}

// 2. Validation du score.
double Application::lireScore()
{
    string ligne;
    double score;
    char reste;

    while (true)
    {
        if (!getline(cin, ligne))
        {
            exit(0);
        }

        stringstream flux(ligne);

        if (flux >> score && !(flux >> reste) &&
            score >= 0 && score <= 10)
        {
            return score;
        }

        cout << "Entrez un score entre 0 et 10 : ";
    }
}

// 3. Menu principal.
void Application::afficherMenu() const
{
    cout << "\n================================\n";
    cout << "          MANGA MANAGER\n";
    cout << "================================\n";
    cout << "1. Afficher tous les mangas\n";
    cout << "2. Rechercher un manga\n";
    cout << "3. Top 5\n";
    cout << "4. Trier les mangas\n";
    cout << "5. Consulter les details\n";
    cout << "6. Ajouter / modifier / supprimer\n";
    cout << "7. Filtrer par score minimal\n";
    cout << "9. Parametres\n";
    cout << "0. Quitter\n";
    cout << "================================\n";
    cout << "Votre choix : ";
}

// 4. Sous-menu de recherche.
void Application::menuRecherche()
{
    cout << "\n===== RECHERCHE =====\n";
    cout << "1. Rechercher par titre\n";
    cout << "2. Rechercher par ID\n";
    cout << "0. Retour\n";
    cout << "Votre choix : ";

    int choix = lireEntier();

    switch (choix)
    {
        case 1:
        {
            string titre;

            cout << "Entrez le titre : ";
            getline(cin, titre);

            if (titre.empty())
            {
                cout << "Titre vide.\n";
                break;
            }

            vector<Manga> resultats =
                bibliotheque.rechercherParTitre(titre);

            if (resultats.empty())
            {
                cout << "Aucun manga trouve.\n";
            }
            else
            {
                for (const Manga& manga : resultats)
                {
                    manga.afficherInformations();
                }

                cout << "Resultats : "
                     << resultats.size() << endl;
            }

            break;
        }

        case 2:
            consulterDetails();
            break;

        case 0:
            break;

        default:
            cout << "Choix invalide.\n";
    }
}

// 5. Sous-menu de tri.
void Application::menuTri()
{
    cout << "\n===== TRI DES MANGAS =====\n";
    cout << "1. Trier par ID\n";
    cout << "2. Trier par titre\n";
    cout << "3. Trier par chapitres\n";
    cout << "4. Trier par score\n";
    cout << "5. Trier par score puis par titre\n";
    cout << "0. Retour\n";
    cout << "Votre choix : ";

    int choix = lireEntier();

    switch (choix)
    {
        case 1:
            bibliotheque.trierParId();
            break;

        case 2:
            bibliotheque.trierParTitre();
            break;

        case 3:
            bibliotheque.trierParChapitres();
            cout << "Chapitres inconnus places a la fin.\n";
            break;

        case 4:
            bibliotheque.trierParScore();
            break;

        case 5:
            bibliotheque.trierMultiCriteres();
            break;

        case 0:
            return;

        default:
            cout << "Choix invalide.\n";
            return;
    }

    cout << "Tri effectue avec succes.\n";
    bibliotheque.afficher();
}

// 6. Filtrage par score minimal.
void Application::filtrerScore()
{
    cout << "\n===== FILTRAGE PAR SCORE =====\n";
    cout << "Entrez le score minimal : ";

    double minimum = lireScore();

    vector<Manga> resultats =
        bibliotheque.filtrerParScore(minimum);

    if (resultats.empty())
    {
        cout << "Aucun manga ne correspond au filtre.\n";
        return;
    }

    cout << left
         << setw(8) << "ID"
         << setw(40) << "Titre"
         << setw(10) << "Chap."
         << setw(8) << "Score" << endl;

    cout << string(66, '-') << endl;

    for (const Manga& manga : resultats)
    {
        manga.afficherInformations();
    }

    cout << "\nScore minimal : " << minimum << endl;
    cout << "Nombre de resultats : "
         << resultats.size() << endl;
}

// 7. Consultation des details.
void Application::consulterDetails()
{
    cout << "Entrez l'identifiant du manga : ";
    int id = lireEntier();

    Manga* manga = bibliotheque.rechercherParId(id);

    if (manga == nullptr)
    {
        cout << "Manga introuvable.\n";
        return;
    }

    cout << "\n===== DETAILS DU MANGA =====\n";
    cout << "ID : " << manga->getId() << endl;
    cout << "Titre : " << manga->getTitre() << endl;

    cout << "Chapitres : ";

    if (manga->getChapitres().has_value())
    {
        cout << manga->getChapitres().value() << endl;
    }
    else
    {
        cout << "Inconnu\n";
    }

    cout << "Score : " << manga->getScore() << endl;
}

// 8. Ajout d'un manga.
void Application::ajouter()
{
    cout << "\n===== AJOUT =====\n";
    cout << "ID : ";

    int id = lireEntier();

    if (id <= 0 ||
        bibliotheque.rechercherParId(id) != nullptr)
    {
        cout << "ID invalide ou deja utilise.\n";
        return;
    }

    string titre;

    cout << "Titre : ";
    getline(cin, titre);

    if (titre.empty())
    {
        cout << "Titre invalide.\n";
        return;
    }

    cout << "Chapitres (-1 si inconnu) : ";
    int nombre = lireEntier();

    if (nombre < -1)
    {
        cout << "Nombre de chapitres invalide.\n";
        return;
    }

    optional<int> chapitres = nullopt;

    if (nombre >= 0)
    {
        chapitres = nombre;
    }

    cout << "Score : ";
    double score = lireScore();

    bibliotheque.ajouterManga(
        Manga(id, titre, chapitres, score));

    cout << "Manga ajoute avec succes.\n";
}

// 9. Modification d'un manga.
void Application::modifier()
{
    cout << "\n===== MODIFICATION =====\n";
    cout << "ID du manga : ";

    int id = lireEntier();

    Manga* manga = bibliotheque.rechercherParId(id);

    if (manga == nullptr)
    {
        cout << "Manga introuvable.\n";
        return;
    }

    string titre;

    cout << "Nouveau titre : ";
    getline(cin, titre);

    if (titre.empty())
    {
        cout << "Titre invalide.\n";
        return;
    }

    cout << "Nouveau nombre de chapitres (-1 si inconnu) : ";
    int nombre = lireEntier();

    if (nombre < -1)
    {
        cout << "Nombre invalide.\n";
        return;
    }

    optional<int> chapitres = nullopt;

    if (nombre >= 0)
    {
        chapitres = nombre;
    }

    cout << "Nouveau score : ";
    double score = lireScore();

    manga->setTitre(titre);
    manga->setChapitres(chapitres);
    manga->setScore(score);

    cout << "Manga modifie avec succes.\n";
}

// 10. Suppression d'un manga.
void Application::supprimer()
{
    cout << "\n===== SUPPRESSION =====\n";
    cout << "ID du manga : ";

    int id = lireEntier();

    if (bibliotheque.supprimerManga(id))
    {
        cout << "Manga supprime avec succes.\n";
    }
    else
    {
        cout << "Manga introuvable.\n";
    }
}

// 11. Sous-menu de gestion.
void Application::menuGestion()
{
    cout << "\n===== GESTION DES MANGAS =====\n";
    cout << "1. Ajouter un manga\n";
    cout << "2. Modifier un manga\n";
    cout << "3. Supprimer un manga\n";
    cout << "0. Retour\n";
    cout << "Votre choix : ";

    int choix = lireEntier();

    switch (choix)
    {
        case 1:
            ajouter();
            break;

        case 2:
            modifier();
            break;

        case 3:
            supprimer();
            break;

        case 0:
            break;

        default:
            cout << "Choix invalide.\n";
    }
}

// 12. Sous-menu des parametres.
void Application::menuParametres()
{
    cout << "\n===== PARAMETRES =====\n";
    cout << "1. Nombre total de mangas\n";
    cout << "2. Recharger le fichier JSON\n";
    cout << "0. Retour\n";
    cout << "Votre choix : ";

    int choix = lireEntier();

    switch (choix)
    {
        case 1:
            cout << "Total : "
                 << bibliotheque.nombreMangas()
                 << " mangas.\n";
            break;

        case 2:
        {
            cout << "Les modifications non sauvegardees "
                 << "seront perdues.\n";

            cout << "Confirmer ? (1 = Oui, 0 = Non) : ";

            if (lireEntier() == 1)
            {
                if (bibliotheque.charger("mangas.json"))
                {
                    cout << "Chargement reussi.\n";
                }
                else
                {
                    cout << "Erreur de chargement.\n";
                }
            }

            break;
        }

        case 0:
            break;

        default:
            cout << "Choix invalide.\n";
    }
}

// 13. Traitement du choix utilisateur.
void Application::traiterChoixUtilisateur(int choix)
{
    switch (choix)
    {
        case 1:
            bibliotheque.afficher();
            break;

        case 2:
            menuRecherche();
            break;

        case 3:
            bibliotheque.afficherTop5();
            break;

        case 4:
            menuTri();
            break;

        case 5:
            consulterDetails();
            break;

        case 6:
            menuGestion();
            break;

        case 7:
            filtrerScore();
            break;

        case 9:
            menuParametres();
            break;

        case 0:
            cout << "Au revoir !\n";
            break;

        default:
            cout << "Choix invalide. Reessayez.\n";
    }
}

// 14. Execution principale.
void Application::executer()
{
    if (!bibliotheque.charger("mangas.json"))
    {
        cerr << "Erreur de chargement des mangas.\n";
        return;
    }

    bibliotheque.trierParId();

    cout << bibliotheque.nombreMangas()
         << " mangas charges avec succes.\n";

    int choix;

    do
    {
        afficherMenu();
        choix = lireEntier();
        traiterChoixUtilisateur(choix);

    } while (choix != 0);
}