// Igrac.cpp
#include "Igrac.h"

Igrac::Igrac(int id, const std::string& ime, int balans)
    : id(id), ime(ime), balans(balans), rezultat(0) {}

int Igrac::getId() const { return id; }
const std::string& Igrac::getIme() const { return ime; }
int Igrac::getBalans() const { return balans; }
int Igrac::getRezultat() const { return rezultat; }

void Igrac::prikazi(std::ostream& os) const {
    os << "ID igraca: " << id << "\nIme: " << ime << "\nBalans: " << balans << "\nRezultat: " << rezultat << "\n";
}

void Igrac::povecajBalans(int iznos) {
    balans += iznos;
}

void Igrac::povecajRezultat(int iznos) {
    rezultat += iznos;
}

// Rezultat.cpp
#include "Rezultat.h"

Rezultat::Rezultat(double rezultat, const Igrac& igrac)
    : rezultat(rezultat), igrac(igrac) {}

double Rezultat::getRezultat() const { return rezultat; }

const Igrac& Rezultat::getIgrac() const { return igrac; }

void Rezultat::postaviRezultat(double noviRezultat) {
    rezultat = noviRezultat;
}

void Rezultat::prikazi(std::ostream& os) const {
    os << "Igrac: ";
    igrac.prikazi(os);
    os << "Rezultat: " << rezultat << "\n";
}

// Igra.cpp
#include "Igra.h"

Igra::Igra(const std::string& ime) : ime(ime) {}

const std::string& Igra::getIme() const { return ime; }

const std::vector<Rezultat>& Igra::getRezultati() const { return rezultati; }

void Igra::dodajRezultat(const Rezultat& rezultat) { rezultati.push_back(rezultat); }

void Igra::sortirajRezultate() {
    std::sort(rezultati.begin(), rezultati.end(),
        [](const Rezultat& a, const Rezultat& b) {
            return a.getRezultat() > b.getRezultat();
        });
}

void Igra::prikazi(std::ostream& os) const {
    os << "**************************\n";
    os << "Igra: " << ime << "\n";
    for (const auto& rezultat : rezultati) {
        rezultat.prikazi(os);
    }
    os << "**************************\n";
}

// Rulet.cpp
#include "Rulet.h"
#include <cstdlib>

Rulet::Rulet() : izabraniBroj(0), ishod(0) {}

void Rulet::postaviIzabraniBroj(int broj) {
    if (broj < 0 || broj > 36) {
        throw std::out_of_range("Nevazeci izabrani broj za Rulet. Unesite broj izmedju 0 i 36.");
    }
    izabraniBroj = broj;
}

int Rulet::okreniTocak() {
    ishod = std::rand() % 37;
    return ishod;
}

bool Rulet::jeCrveno() const {
    return (ishod >= 1 && ishod <= 10 && ishod % 2 != 0) ||
        (ishod >= 11 && ishod <= 18 && ishod % 2 == 0) ||
        (ishod >= 19 && ishod <= 28 && ishod % 2 != 0) ||
        (ishod >= 29 && ishod <= 36 && ishod % 2 == 0);
}

bool Rulet::jeParno() const {
    return ishod % 2 == 0;
}

void Rulet::prikazi(std::ostream& os) const {
    os << "Ishod Ruleta: " << ishod << "\n";
}

int Rulet::getIzabraniBroj() const {
    return izabraniBroj;
}

// Blekdzek.cpp
#include "Blekdzek.h"

Blekdzek::Blekdzek() {
    resetujSpil();
    resetujRuku();
}

void Blekdzek::resetujSpil() {
    for (int i = 0; i < 52; ++i) {
        spil[i] = i % 13 + 1;
    }
    std::random_shuffle(std::begin(spil), std::end(spil));
}

void Blekdzek::resetujRuku() {
    std::fill(std::begin(ruka), std::end(ruka), 0);
    trenutniRezultat = 0;
    trenutniIndeks = 0;
    brojAsova = 0;
}

int Blekdzek::izvuciKartu() {
    int karta = spil[trenutniIndeks++];
    ruka[trenutniIndeks - 1] = karta;

    if (karta >= 2 && karta <= 10) {
        trenutniRezultat += karta;
    }
    else if (karta >= 11 && karta <= 13) {
        trenutniRezultat += 10;
    }
    else if (karta == 1) {
        brojAsova++;
        trenutniRezultat += (trenutniRezultat + 10 <= 21) ? 10 : 1;
    }

    return karta;
}

int Blekdzek::getRezultat() const {
    return trenutniRezultat;
}

void Blekdzek::prikazi(std::ostream& os) const {
    os << "Blekdzek Ruka: ";
    for (int i = 0; i < 9 && ruka[i] != 0; ++i) {
        os << ruka[i] << " ";
    }
    os << "\n";
    os << "Trenutni Rezultat: " << trenutniRezultat << "\n";
}

int Blekdzek::getBrojAsova() const {
    return brojAsova;
}

// Kazino.cpp
#include "Kazino.h"
#include <ctime>
#include <cstdlib>
#include <iostream>

Kazino::Kazino(int pocetniBudzet) : budzet(pocetniBudzet) {}

int Kazino::getBudzet() const { return budzet; }

const std::vector<Igra>& Kazino::getIgre() const { return igre; }

void Kazino::dodajNovuIgru() {
    std::string imeNoveIgre;
    std::cout << "Unesite naziv nove igre: ";
    std::cin >> imeNoveIgre;

    Igra novaIgra(imeNoveIgre);
    dodajIgru(novaIgra);

    std::cout << "Nova igra dodata: " << imeNoveIgre << "\n";
}

void Kazino::dodajIgru(const Igra& igra) { igre.push_back(igra); }

void Kazino::prikaziIgre(std::ostream& os) const {
    os << "Dostupne Igre:\n";
    for (const auto& igra : igre) {
        igra.prikazi(os);

        const auto& rezultati = igra.getRezultati();
        if (!rezultati.empty()) {
            os << "Rezultati Igraca:\n";
            for (const auto& rezultat : rezultati) {
                os << "  ";
                rezultat.prikazi(os);
            }
            os << "------------------------\n";
        }
    }
}

void Kazino::povecajIgracevBalans(Igrac& igrac, int iznos) {
    proveriBalansIgraca(iznos);
    proveriBalansIgraca(igrac.getBalans() + iznos);
    proveriBalansIgraca(budzet - iznos);
    proveriBalansIgraca(budzet + iznos);
    proveriBalansIgraca(budzet);
    budzet += iznos;
    proveriBalansIgraca(budzet);
    proveriBalansIgraca(igrac.getBalans());
    igrac.povecajBalans(iznos);
    proveriBalansIgraca(igrac.getBalans());
}

void Kazino::startujIgru(Igrac& igrac, Igra& igra) {
    proveriBalansIgraca(igrac.getBalans());
    proveriBalansIgraca(budzet);

    if (budzet < 500 || igrac.getBalans() < 10) {
        throw std::logic_error("Nedovoljan budzet ili balans igraca za pokretanje igre.");
    }
    std::cout << "Unesite iznos koji zelite da ulozite: ";
    int ulog;
    std::cin >> ulog;

    if (ulog > igrac.getBalans() || ulog <= 0) {
        throw std::logic_error("Nevazeci iznos uloga.");
    }
    std::cout << "Pokrecem " << igra.getIme() << " igru...\n";

    if (igra.getIme() == "Rulet") {
        try {
            Rulet rulet;
            int izabraniBroj;
            std::cout << "Unesite broj na koji zelite da ulozite (izmedju 0 i 36): ";
            std::cin >> izabraniBroj;
            rulet.postaviIzabraniBroj(izabraniBroj);

            int ishod = rulet.okreniTocak();
            std::cout << "Ishod Ruleta: " << ishod << "\n";

            if (rulet.jeCrveno()) {
                std::cout << "Crveno!\n";
            }
            else {
                std::cout << "Crno!\n";
            }

            if (ishod == rulet.getIzabraniBroj()) {
                std::cout << "Pobedili ste! ";
                igrac.povecajBalans(ulog * 36);
                igrac.povecajRezultat(1);
            }
            else {
                std::cout << "Izgubili ste! ";
                igrac.povecajBalans(-ulog);
            }
        }
        catch (const std::out_of_range& e) {
            std::cerr << "Greska: " << e.what() << "\n";
        }
    }
    else if (igra.getIme() == "Blekdzek") {
        try {
            Blekdzek blekdzek;
            int rezultat = 0;

            while (rezultat <= 21) {
                int karta = blekdzek.izvuciKartu();
                std::cout << "Izvucena karta: " << karta << "\n";

                rezultat = blekdzek.getRezultat();
                std::cout << "Trenutni Rezultat: " << rezultat << "\n";

                std::cout << "Da li zelite da izvucete jos jednu kartu? (d/n): ";
                char izbor;
                std::cin >> izbor;

                if (izbor != 'd') {
                    break;
                }
            }

            if (rezultat > 21) {
                std::cout << "Prekoracenje! ";
                igrac.povecajBalans(-ulog);
            }
            else {
                std::cout << "Pobedili ste! ";
                igrac.povecajBalans(ulog);
                igrac.povecajRezultat(1);
            }
        }
        catch (const std::out_of_range& e) {
            std::cerr << "Greska: " << e.what() << "\n";
        }
    }
    std::cout << "Azuriran Balans: " << igrac.getBalans() << "\n";
    std::cout << "Rezultat Igraca: " << igrac.getRezultat() << "\n";

    proveriBalansIgraca(igrac.getBalans());
    proveriBalansIgraca(budzet);
}

void Kazino::prikaziInformacijeOIgracu(const Igrac& igrac) const {
    std::cout << "************************\n";
    std::cout << "\nInformacije o Igracu:\n";
    igrac.prikazi(std::cout);
    std::cout << "************************\n";
}

void Kazino::proveriBalansIgraca(int iznos) const {
    if (iznos < 0) {
        throw std::logic_error("Balans igraca ne moze biti negativan.");
    }
}

