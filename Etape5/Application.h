#ifndef APPLICATION_H
#define APPLICATION_H

#include "Bibliotheque.h"

class Application
{
private:
    Bibliotheque bibliotheque;

    void afficherMenu() const;
    void traiterChoixUtilisateur(int choix);

    void menuRecherche();
    void menuTri();
    void menuGestion();
    void menuParametres();

    // Nouvelle fonctionnalite de l'etape 5.
    void filtrerScore();

    void consulterDetails();
    void ajouter();
    void modifier();
    void supprimer();

    int lireEntier();
    double lireScore();

public:
    void executer();
};

#endif