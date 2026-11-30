#ifndef NAPASTNIK_H
#define NAPASTNIK_H

#include "Zawodnik.h"

using namespace std;

class Napastnik : public Zawodnik {
private:
    int skutecznosc;

public:
    Napastnik();
    Napastnik(const string& imie, const string& nazwisko,
              int wiek, int numer, int ocena, int skutecznosc);

    int getSkutecznosc() const;
    void setSkutecznosc(int skutecznosc);

    double obliczWartoscRynkowa() const override;
    double obliczOceneMeczowa() const override;
    void wypisz() const override;
};

#endif