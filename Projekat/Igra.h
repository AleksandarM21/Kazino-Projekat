
// Igra.h
#ifndef IGRA_H
#define IGRA_H

#include <iostream>
#include <vector>
#include <algorithm>
#include "Rezultat.h"

class Igra {
private:
    std::string ime;
    std::vector<Rezultat> rezultati;

public:
    Igra(const std::string& ime);

    const std::string& getIme() const;
    const std::vector<Rezultat>& getRezultati() const;

    void dodajRezultat(const Rezultat& rezultat);
    void sortirajRezultate();
    void prikazi(std::ostream& os) const;
};

#endif // IGRA_H