#ifndef APPLICATION_H
#define APPLICATION_H

#include "Bibliotheque.h"

class Application {
private:
    Bibliotheque bibliotheque;

public:
    Application(const Bibliotheque& b);
    void lancer();
};

#endif