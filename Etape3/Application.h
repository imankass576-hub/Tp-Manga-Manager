#ifndef APPLICATION_H
#define APPLICATION_H

#include "Bibliotheque.h"

// Classe qui pilote le programme.
class Application
{
private:
    // Collection de mangas geree par l'application.
    Bibliotheque bibliotheque;

public:
    // Methode principale de l'application.
    void executer();
};

#endif