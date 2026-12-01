#ifndef POMOCNIK_H
#define POMOCNIK_H

#include "Zawodnik.h"
using namespace std;

class Pomocnik : public Zawodnik {
private:
    int podania;

public:
    Pomocnik();
    Pomocnik(const string& imie, const string& nazwisko,
             int wiek, int numer, int ocena, int podania);

    int getPodania() const;
    void setPodania(int podania);

    double obliczWartoscRynkowa() const override;
    double obliczOceneMeczowa() const override;
    void wypisz() const override;
};

#endif