
// Blekdzek.h
#ifndef BLEKDZEK_H
#define BLEKDZEK_H

#include <iostream>
#include <algorithm>

class Blekdzek {
private:
    int spil[52];
    int ruka[9];
    int trenutniRezultat;
    int trenutniIndeks;
    int brojAsova;

public:
    Blekdzek();

    void resetujSpil();
    void resetujRuku();
    int izvuciKartu();
    int getRezultat() const;
    void prikazi(std::ostream& os) const;
    int getBrojAsova() const;
};

#endif // BLEKDZEK_H