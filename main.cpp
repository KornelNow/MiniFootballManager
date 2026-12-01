#include <iostream>
#include "Klub.h"
#include "Bramkarz.h"
#include "Obronca.h"
#include "Napastnik.h"
#include "Wyjatki.h"

using namespace std;

int main() {
    Klub klub("FC Mini", 10000000);
    klub.dodajZawodnika(new Bramkarz("Wojciech", "Szczesny", 36, 1, 85, 90));
    klub.dodajZawodnika(new Obronca("Jan", "Bednarek", 30, 5, 78, 82));
    klub.dodajZawodnika(new Napastnik("Robert", "Lewandowski", 36, 9, 88, 92));

    Zawodnik* bednarek = klub.znajdzPoNazwisku("Bednarek");
    Zawodnik* lewy = klub.znajdzPoNazwisku("Lewandowski");
    cout << "Znaleziono: " << *bednarek << "\n";

    cout << "Czy Bednarek ma nizsza ocene meczowa niz Lewandowski? ";
    cout << (*bednarek < *lewy ? "tak" : "nie") << "\n\n";

    klub.sortujPoOcenie();
    cout << "Ranking skladu:\n";
    for (int i = 0; i < klub.getLiczbaZawodnikow(); i++) {
        cout << i + 1 << ". " << *klub.getZawodnik(i) << "\n";
    }

    try {
        klub.dodajZawodnika(new Napastnik("Robert", "Lewandowski", 36, 10, 88, 92));
    } catch (const ZawodnikJuzWKlubieException& e) {
        cout << "\nBlad: " << e.what() << "\n";
    }

    return 0;
}