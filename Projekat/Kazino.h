
// Kazino.h
#ifndef KAZINO_H
#define KAZINO_H

#include <vector>
#include "Igra.h"
#include <stdexcept>

class Kazino {
private:
    std::vector<Igra> igre;
    int budzet;

public:
    Kazino(int pocetniBudzet);

    int getBudzet() const;
    const std::vector<Igra>& getIgre() const;

    void dodajNovuIgru();
    void dodajIgru(const Igra& igra);
    void prikaziIgre(std::ostream& os) const;
    void povecajIgracevBalans(Igrac& igrac, int iznos);
    void startujIgru(Igrac& igrac, Igra& igra);
    void prikaziInformacijeOIgracu(const Igrac& igrac) const;

private:
    void proveriBalansIgraca(int iznos) const;
};

#endif // KAZINO_H