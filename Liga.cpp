#include "liga.h"
#include "wyjatki.h"
#include <iostream>
#include <cstdlib>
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

void Liga::symulujMecz(Klub& gospodarz, Klub& gosc) {
    if (gospodarz.getLiczbaZawodnikow() == 0) {
        throw ZaMalySkladException(gospodarz.getNazwa(), 1);
    }
    if (gosc.getLiczbaZawodnikow() == 0) {
        throw ZaMalySkladException(gosc.getNazwa(), 1);
    }

    double silaGosp = gospodarz.obliczSileDruzyny();
    double silaGosc = gosc.obliczSileDruzyny();
    double sumaSil = silaGosp + silaGosc;

    int goleGosp = 0;
    int goleGosc = 0;
    int liczbaAkcji = 5 + (rand() % 4); // od 5 do 8 akcji w meczu

    for (int i = 0; i < liczbaAkcji; i++) {
        double losAtaku = ((double)rand() / RAND_MAX) * sumaSil;
        bool atakujeGosp = (losAtaku < silaGosp);

        double roznica = atakujeGosp ? (silaGosp - silaGosc) : (silaGosc - silaGosp);
        int szansaNaGola = 25 + (int)(roznica * 1.5);
        if (szansaNaGola < 8) szansaNaGola = 8;
        if (szansaNaGola > 65) szansaNaGola = 65;

        if ((rand() % 100) < szansaNaGola) {
            if (atakujeGosp) goleGosp++;
            else goleGosc++;
        }
    }

    cout << "\n=== WYNIK MECZU ===\n";
    cout << gospodarz.getNazwa() << " " << goleGosp << " : " << goleGosc << " " << gosc.getNazwa() << "\n";
    cout << "(Sila: " << (int)silaGosp << " vs " << (int)silaGosc << ")\n";

    if (goleGosp > goleGosc) {
        gospodarz.setBudzet(gospodarz.getBudzet() + 500000);
        cout << "Wygral " << gospodarz.getNazwa() << " (+500 000 EUR)\n";
    } else if (goleGosc > goleGosp) {
        gosc.setBudzet(gosc.getBudzet() + 500000);
        cout << "Wygral " << gosc.getNazwa() << " (+500 000 EUR)\n";
    } else {
        gospodarz.setBudzet(gospodarz.getBudzet() + 200000);
        gosc.setBudzet(gosc.getBudzet() + 200000);
        cout << "Remis! Oba kluby dostaja po +200 000 EUR.\n";
    }
}