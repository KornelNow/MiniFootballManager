#include <iostream>
#include "Klub.h"
#include "Bramkarz.h"
#include "Obronca.h"
#include "Napastnik.h"
#include "Wyjatki.h"

using namespace std;

int main() {
    Klub klub("FC Mini", 10000000);

    try {
        klub.dodajZawodnika(new Bramkarz("Wojciech", "Szczesny", 36, 1, 85, 90));
        klub.dodajZawodnika(new Obronca("Jan", "Bednarek", 30, 5, 78, 82));
        klub.dodajZawodnika(new Napastnik("Robert", "Lewandowski", 36, 9, 88, 92));
    } catch (const BladProgramu& e) {
        cout << "Blad: " << e.what() << "\n";
    }
    klub.wypiszSklad();

    try {
        klub.dodajZawodnika(new Napastnik("Adam", "Nowak", 25, 9, 70, 75));
    } catch (const ZajetyNumerException& e) {
        cout << "Blad: " << e.what() << "\n";
    }

    try {
        klub.zmienNumer(5, 4);
        cout << "Zmieniono numer z 5 na 4\n";
        klub.zmienNumer(4, 9);
    } catch (const BladProgramu& e) {
        cout << "Blad: " << e.what() << "\n";
    }

    try {
        klub.dodajZawodnika(new Obronca("Piotr", "Kowal", 28, 3, -10, 60));
    } catch (const NieprawidlowaWartoscException& e) {
        cout << "Blad: " << e.what() << "\n";
    }

    try {
        klub.usunZawodnika(77);
    } catch (const BrakZawodnikaException& e) {
        cout << "Blad: " << e.what() << "\n";
    }

    klub.wypiszSklad();
    return 0;
}