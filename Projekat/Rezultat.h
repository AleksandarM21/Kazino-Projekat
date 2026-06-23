
// Rezultat.h
#ifndef REZULTAT_H
#define REZULTAT_H

#include "Igrac.h"

class Rezultat {
private:
    double rezultat;
    Igrac igrac;

public:
    Rezultat(double rezultat, const Igrac& igrac);

    double getRezultat() const;
    const Igrac& getIgrac() const;

    void postaviRezultat(double noviRezultat);
    void prikazi(std::ostream& os) const;
};

#endif // REZULTAT_H