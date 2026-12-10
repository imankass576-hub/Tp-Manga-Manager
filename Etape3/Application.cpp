#include <iostream>
#include "Application.h"

using namespace std;

// Execution de l'application.
void Application::executer()
{
    cout << "===== MANGA MANAGER =====" << endl;

    // Chargement des mangas depuis le fichier JSON.
    if (!bibliotheque.charger("mangas.json"))
    {
        cerr << "Erreur de chargement des mangas." << endl;
        return;
    }

    // Tri des mangas par identifiant.
    bibliotheque.trierParId();

    // Affichage de la collection.
    bibliotheque.afficher();

    
}