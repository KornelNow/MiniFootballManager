#ifndef LIGA_H
#define LIGA_H

#include <string>
#include <vector>
#include "Klub.h"
#include "Zawodnik.h"

using namespace std;

const double MNOZNIK_WOLNY = 0.8;
const double MNOZNIK_KLUB = 1.2;   
const int MIN_ZAWODNIKOW = 11;

class Liga {
private:
    vector<Klub*> kluby;
    vector<Zawodnik*> wolniZawodnicy;

    void przenies(Klub& zrodlo, Klub& cel, int numer, int nowyNumer, double mnoznik);

public:
    Liga();
    ~Liga();
    Liga(const Liga&) = delete;
    Liga& operator=(const Liga&) = delete;

    void dodajKlub(Klub* klub);
    Klub* znajdzKlub(const string& nazwa) const;
    int getLiczbaKlubow() const;
    Klub* getKlub(int indeks) const;

    void dodajWolnegoZawodnika(Zawodnik* z);
    int getLiczbaWolnych() const;
    void wypiszWolnych() const;

    void kupOdWolnych(Klub& kupujacy, const string& nazwisko, int nowyNumer);
    void kupOdKlubu(Klub& kupujacy, Klub& sprzedajacy, int numer, int nowyNumer);
    void sprzedajKlubowi(Klub& sprzedajacy, Klub& kupujacy, int numer, int nowyNumer);

    void symulujMecz(Klub& gospodarz, Klub& gosc);
};

#endif