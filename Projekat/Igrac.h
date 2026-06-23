
// Igrac.h
#ifndef IGRAC_H
#define IGRAC_H

#include <iostream>
#include <string>

class Igrac {
private:
    int id;
    std::string ime;
    int balans;
    int rezultat;

public:
    Igrac(int id, const std::string& ime, int balans);

    int getId() const;
    const std::string& getIme() const;
    int getBalans() const;
    int getRezultat() const;

    void prikazi(std::ostream& os) const;
    void povecajBalans(int iznos);
    void povecajRezultat(int iznos);
};

#endif // IGRAC_H