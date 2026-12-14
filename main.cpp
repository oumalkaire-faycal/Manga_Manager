
#include "Bibliotheque.h"
#include "Application.h"

int main() {

    Bibliotheque bibliotheque;

    bibliotheque.chargerDepuisJSON("mangas.json");
    
    Application app(bibliotheque);
    app.lancer();

    return 0;
}
