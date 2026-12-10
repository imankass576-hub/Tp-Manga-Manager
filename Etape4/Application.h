#ifndef APPLICATION_H
#define APPLICATION_H

#include "Bibliotheque.h"

// Classe qui pilote le programme.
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