
#ifndef MANGA_H
#define MANGA_H

#include <string>
using namespace std;

class Manga {
private:
    int id;
    string titre;
    int chapitres;
    double score;

public:
    Manga(int i, string t, int c, double s);

    int getId() const;
    string getTitre() const;
    int getChapitres() const;
    double getScore() const;
};

#endif
