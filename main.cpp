#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
#include "Liga.h"
#include "Bramkarz.h"
#include "Obronca.h"
#include "Napastnik.h"
#include "Wyjatki.h"
#include "pomocnik.h"

using namespace std;

void wyczyscBufor() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void przygotujDaneStartowe(Liga& liga) {
    Klub* mojKlub = new Klub("Lech Poznan", 15000000);
    mojKlub->dodajZawodnika(new Bramkarz("Mateusz", "Lis", 29, 1, 74, 75));
    mojKlub->dodajZawodnika(new Obronca("Robert", "Gumny", 28, 20, 69, 68));
    mojKlub->dodajZawodnika(new Obronca("Wojciech", "Mońka", 19, 27, 72, 73));
    mojKlub->dodajZawodnika(new Obronca("Joel", "Pereira", 30, 2, 72, 70));
    mojKlub->dodajZawodnika(new Obronca("Terry", "Yegbe", 25, 59, 69, 66));
    mojKlub->dodajZawodnika(new Pomocnik("Patrik", "Walemark", 25, 10, 70, 76));
    mojKlub->dodajZawodnika(new Pomocnik("Antoni", "Kozubal", 22, 43, 72, 70));
    mojKlub->dodajZawodnika(new Pomocnik("Ali", "Gholizadeh", 30, 8, 74, 75));
    mojKlub->dodajZawodnika(new Napastnik("Allahyar", "Sayyadmanesh", 25, 17, 74, 78));
    mojKlub->dodajZawodnika(new Napastnik("Luis", "Palma", 26, 77, 73, 74));
    mojKlub->dodajZawodnika(new Napastnik("Mikael", "Ishak", 33, 9, 75, 80));

    liga.dodajKlub(mojKlub);

    Klub* rywal = new Klub("Legia Warszawa", 12000000);
    rywal->dodajZawodnika(new Bramkarz("Otto", "Hindrich", 24, 89, 70, 70));
    rywal->dodajZawodnika(new Obronca("Kamil", "Piatkowski", 26, 91, 70, 71));
    rywal->dodajZawodnika(new Napastnik("Jan", "Kuchta", 29, 7, 74, 75));
    rywal->dodajZawodnika(new Obronca("Pawel", "Wszolek", 34, 22, 69, 67));
    rywal->dodajZawodnika(new Obronca("Ruben", "Vinagre", 32, 2, 69, 66));
    rywal->dodajZawodnika(new Obronca("Rafal", "Augustyniak", 25, 15, 69, 67));
    rywal->dodajZawodnika(new Pomocnik("Damian", "Szymanski", 31, 4, 70, 71));
    rywal->dodajZawodnika(new Pomocnik("Bartosz", "Kapustka", 29, 67, 70, 72));
    rywal->dodajZawodnika(new Napastnik("Mileta", "Rajovic", 27, 29, 67, 69));
    rywal->dodajZawodnika(new Pomocnik("Michal", "Sevcik", 24, 23, 69, 70));
    rywal->dodajZawodnika(new Napastnik("Antonio", "Colak", 33, 14, 67, 67));
    liga.dodajKlub(rywal);

    liga.dodajWolnegoZawodnika(new Bramkarz("Wojciech", "Szczesny", 36, 1, 85, 90));
    liga.dodajWolnegoZawodnika(new Obronca("Jan", "Bednarek", 30, 5, 78, 82));
    liga.dodajWolnegoZawodnika(new Napastnik("Robert", "Lewandowski", 37, 9, 88, 92));
}

int main() {
    srand((unsigned int)time(0));

    Liga liga;
    przygotujDaneStartowe(liga);

    Klub* mojKlub = liga.getKlub(0);
    Klub* rywal = liga.getKlub(1);

    int wybor = -1;
    while (wybor != 0) {
        cout << "\n========================================\n";
        cout << " MINI FOOTBALL MANAGER - " << mojKlub->getNazwa() << "\n";
        cout << " Budzet: " << (long long)mojKlub->getBudzet() << " EUR | Sila: "
             << (int)mojKlub->obliczSileDruzyny() << "\n";
        cout << "========================================\n";
        cout << "1. Wyswietl sklad mojego klubu\n";
        cout << "2. Ranking skladu (sortowanie po ocenie)\n";
        cout << "3. Wyszukaj zawodnika po nazwisku\n";
        cout << "4. Zmien numer zawodnika\n";
        cout << "5. Zwolnij zawodnika z klubu\n";
        cout << "6. Kup wolnego zawodnika\n";
        cout << "7. Kup zawodnika od rywala (" << rywal->getNazwa() << ")\n";
        cout << "8. Symuluj mecz z " << rywal->getNazwa() << "\n";
        cout << "0. Wyjscie\n";
        cout << "Wybor: ";

        if (!(cin >> wybor)) {
            wyczyscBufor();
            cout << "Podaj poprawna liczbe!\n";
            continue;
        }

        try {
            switch (wybor) {
                case 1:
                    mojKlub->wypiszSklad();
                    break;

                case 2:
                    mojKlub->sortujPoOcenie();
                    cout << "\n=== Ranking skladu (od najslabszego do najlepszego) ===\n";
                    for (int i = 0; i < mojKlub->getLiczbaZawodnikow(); i++) {
                        cout << i + 1 << ". " << *mojKlub->getZawodnik(i) << "\n";
                    }
                    break;

                case 3: {
                    string nazwisko;
                    cout << "Podaj nazwisko: ";
                    cin >> nazwisko;
                    Zawodnik* z = mojKlub->znajdzPoNazwisku(nazwisko);
                    if (z == nullptr) {
                        throw BrakZawodnikaException(nazwisko);
                    }
                    cout << "Znaleziono: " << *z << "\n";
                    z->wypisz();
                    break;
                }

                case 4: {
                    int staryNr, nowyNr;
                    cout << "Obecny numer zawodnika: ";
                    cin >> staryNr;
                    cout << "Nowy numer (1-99): ";
                    cin >> nowyNr;
                    mojKlub->zmienNumer(staryNr, nowyNr);
                    cout << "Numer zostal zmieniony.\n";
                    break;
                }

                case 5: {
                    int nr;
                    cout << "Podaj numer zawodnika do zwolnienia: ";
                    cin >> nr;
                    mojKlub->usunZawodnika(nr);
                    cout << "Zawodnik zostal usuniety ze skladu.\n";
                    break;
                }

                case 6: {
                    liga.wypiszWolnych();
                    string nazwisko;
                    int nowyNr;
                    cout << "Nazwisko zawodnika do kupienia: ";
                    cin >> nazwisko;
                    cout << "Przydziel numer na koszulce (1-99): ";
                    cin >> nowyNr;
                    liga.kupOdWolnych(*mojKlub, nazwisko, nowyNr);
                    cout << "Transfer zakonczony sukcesem!\n";
                    break;
                }

                case 7: {
                    rywal->wypiszSklad();
                    int nrRywala, nowyNr;
                    cout << "Numer zawodnika rywala do kupienia: ";
                    cin >> nrRywala;
                    cout << "Nowy numer w Twoim klubie (1-99): ";
                    cin >> nowyNr;
                    liga.kupOdKlubu(*mojKlub, *rywal, nrRywala, nowyNr);
                    cout << "Transfer miedzy klubami zakonczony sukcesem!\n";
                    break;
                }

                case 8:
                    liga.symulujMecz(*mojKlub, *rywal);
                    break;

                case 0:
                    cout << "Zamykanie programu...\n";
                    break;

                default:
                    cout << "Nieznana opcja.\n";
            }
        } catch (const BladProgramu& e) {
            cout << "\n[BLAD] " << e.what() << "\n";
        }
    }

    return 0;
}