// main.cpp
#include "Kazino.h"
#include <iostream>

int main() {
    std::srand(static_cast<unsigned int>(std::time(0)));


    Kazino kazino(1000);

    std::string imeIgraca;
    int balansIgraca;

    std::cout << "Unesite ime igraca: ";
    std::cin >> imeIgraca;

    std::cout << "Unesite pocetni balans za " << imeIgraca << ": ";
    std::cin >> balansIgraca;

    Igrac igrac(1, imeIgraca, balansIgraca);

    Igra ruletIgra("Rulet");
    Igra blekdzekIgra("Blekdzek");

    kazino.dodajIgru(ruletIgra);
    kazino.dodajIgru(blekdzekIgra);

    int izbor;

    while (true) {
        std::cout << "\nMeni Kazina:\n";
        std::cout << "1. Prikazi informacije o igracu\n";
        std::cout << "2. Dodaj novu igru\n";
        std::cout << "3. Prikazi dostupne igre\n";
        std::cout << "4. Pokreni igru\n";
        std::cout << "5. Napusti Kazino\n";
        std::cout << "6. Povecaj balans igraca\n";
        std::cout << "Izaberite opciju: ";
        std::cin >> izbor;

        switch (izbor) {
        case 1:
            kazino.prikaziInformacijeOIgracu(igrac);
            break;
        case 2:
            kazino.dodajNovuIgru();
            break;
        case 3:
            kazino.prikaziIgre(std::cout);
            break;
        case 4:
            std::cout << "Izaberite igru (1 - Rulet, 2 - Blekdzek): ";
            int izborIgre;
            std::cin >> izborIgre;

            try {
                if (izborIgre == 1) {
                    kazino.startujIgru(igrac, ruletIgra);
                }
                else if (izborIgre == 2) {
                    kazino.startujIgru(igrac, blekdzekIgra);
                }
                else {
                    std::cerr << "Nevazeca opcija za igru.\n";
                }
            }
            catch (const std::logic_error& e) {
                std::cerr << "Greska: " << e.what() << "\n";
            }
            break;
        case 5:
            std::cout << "Napustili ste Kazino. Hvala na poseti!\n";
            return 0;
        case 6:
            int iznosPovecanja;
            std::cout << "Unesite iznos za povecanje balansa: ";
            std::cin >> iznosPovecanja;
            kazino.povecajIgracevBalans(igrac, iznosPovecanja);
            break;
        default:
            std::cerr << "Nevazeca opcija. Pokusajte ponovo.\n";
            break;
        }
    }

    return 0;
}