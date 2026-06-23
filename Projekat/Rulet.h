
// Rulet.h
#ifndef RULET_H
#define RULET_H

#include <iostream>
#include <stdexcept>

class Rulet {
private:
    int izabraniBroj;
    int ishod;

public:
    Rulet();

    void postaviIzabraniBroj(int broj);
    int okreniTocak();
    bool jeCrveno() const;
    bool jeParno() const;
    void prikazi(std::ostream& os) const;
    int getIzabraniBroj() const;
};

#endif // RULET_H