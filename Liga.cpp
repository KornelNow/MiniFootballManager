#include "liga.h"
#include "wyjatki.h"
#include <iostream>

using namespace std;

Liga::Liga() {}

Liga::~Liga() {
    for (int i = 0; i < getLiczbaKlubow(); i++) {
        delete kluby[i];
    }
    for (int i = 0; i < getLiczbaWolnych(); i++) {
        delete wolniZawodnicy[i];
    }
}

void Liga::dodajKlub(Klub* klub) {
    kluby.push_back(klub);
}

Klub* Liga::znajdzKlub(const string& nazwa) const {
    for (int i = 0; i < getLiczbaKlubow(); i++) {
        if (kluby[i]->getNazwa() == nazwa) {
            return kluby[i];
        }
    }
    return nullptr;
}

int Liga::getLiczbaKlubow() const { return (int)kluby.size(); }
Klub* Liga::getKlub(int indeks) const { return kluby[indeks]; }

void Liga::dodajWolnegoZawodnika(Zawodnik* z) {
    wolniZawodnicy.push_back(z);
}

int Liga::getLiczbaWolnych() const { return (int)wolniZawodnicy.size(); }

void Liga::wypiszWolnych() const {
    cout << "=== Wolni zawodnicy ===\n";
    if (wolniZawodnicy.empty()) {
        cout << "Brak wolnych zawodnikow.\n";
    }
    for (int i = 0; i < getLiczbaWolnych(); i++) {
        wolniZawodnicy[i]->wypisz();
        cout << "\n";
    }
}

void Liga::kupOdWolnych(Klub& kupujacy, const string& nazwisko, int nowyNumer) {
    int indeks = -1;
    for (int i = 0; i < getLiczbaWolnych(); i++) {
        if (wolniZawodnicy[i]->getNazwisko() == nazwisko) {
            indeks = i;
            break;
        }
    }
    if (indeks == -1) {
        throw BrakZawodnikaException(nazwisko + " (wolni zawodnicy)");
    }
    Zawodnik* z = wolniZawodnicy[indeks];
    double cena = z->obliczWartoscRynkowa() * MNOZNIK_WOLNY;

    if (kupujacy.getBudzet() < cena) {
        throw NiewystarczajaceSrodkiException(cena, kupujacy.getBudzet());
    }
    if (nowyNumer < 1 || nowyNumer > 99) {
        throw NieprawidlowaWartoscException("numer", nowyNumer);
    }
    if (kupujacy.znajdzPoNumerze(nowyNumer) != nullptr) {
        throw ZajetyNumerException(nowyNumer);
    }
    if (kupujacy.maZawodnika(*z)) {
    throw ZawodnikJuzWKlubieException(z->getNazwisko());
    }
    wolniZawodnicy.erase(wolniZawodnicy.begin() + indeks);
    z->setNumer(nowyNumer);
    kupujacy.setBudzet(kupujacy.getBudzet() - cena);
    kupujacy.dodajZawodnika(z);
}

void Liga::kupOdKlubu(Klub& kupujacy, Klub& sprzedajacy, int numer, int nowyNumer) {
    przenies(sprzedajacy, kupujacy, numer, nowyNumer, MNOZNIK_KLUB);
}

void Liga::sprzedajKlubowi(Klub& sprzedajacy, Klub& kupujacy, int numer, int nowyNumer) {
    przenies(sprzedajacy, kupujacy, numer, nowyNumer, 1.0);
}

void Liga::przenies(Klub& zrodlo, Klub& cel, int numer, int nowyNumer, double mnoznik) {
    Zawodnik* z = zrodlo.znajdzPoNumerze(numer);
    if (z == nullptr) {
        throw BrakZawodnikaException("numer " + to_string(numer) + " w klubie " + zrodlo.getNazwa());
    }

    double cena = z->obliczWartoscRynkowa() * mnoznik;

    if (cel.getBudzet() < cena) {
        throw NiewystarczajaceSrodkiException(cena, cel.getBudzet());
    }
    if (zrodlo.getLiczbaZawodnikow() <= MIN_ZAWODNIKOW) {
        throw ZaMalySkladException(zrodlo.getNazwa(), MIN_ZAWODNIKOW);
    }
    if (nowyNumer < 1 || nowyNumer > 99) {
        throw NieprawidlowaWartoscException("numer", nowyNumer);
    }
    if (cel.znajdzPoNumerze(nowyNumer) != nullptr) {
        throw ZajetyNumerException(nowyNumer);
    }
    if (cel.maZawodnika(*z)) {                                  
    throw ZawodnikJuzWKlubieException(z->getNazwisko());
    }
    zrodlo.wyjmijZawodnika(numer);
    z->setNumer(nowyNumer);
    cel.setBudzet(cel.getBudzet() - cena);
    zrodlo.setBudzet(zrodlo.getBudzet() + cena);
    cel.dodajZawodnika(z);
}