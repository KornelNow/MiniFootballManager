#ifndef OBRONCA_H
#define OBRONCA_H

#include "Zawodnik.h"
using namespace std;

class Obronca : public Zawodnik {
private:
    int defensywa;

public:
    Obronca();
    Obronca(const string& imie, const string& nazwisko,
            int wiek, int numer, int ocena, int defensywa);

    int getDefensywa() const;
    void setDefensywa(int defensywa);

    double obliczWartoscRynkowa() const override;
    double obliczOceneMeczowa() const override;
    void wypisz() const override;
};

#endif