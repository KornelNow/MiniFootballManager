#include "Obronca.h"
#include <iostream>

using namespace std;

Obronca::Obronca() : Zawodnik(), defensywa(0) {}

Obronca::Obronca(const string& imie, const string& nazwisko,
                 int wiek, int numer, int ocena, int defensywa)
    : Zawodnik(imie, nazwisko, wiek, numer, ocena), defensywa(defensywa) {}

int Obronca::getDefensywa() const { return defensywa; }
void Obronca::setDefensywa(int d) { defensywa = d; }

double Obronca::obliczWartoscRynkowa() const {
    return getOcena() * 45000.0 + defensywa * 15000.0;
}

double Obronca::obliczOceneMeczowa() const {
    return 0.5 * getOcena() + 0.5 * defensywa;
}

void Obronca::wypisz() const {
    Zawodnik::wypisz();
    cout << "   Pozycja: obronca, defensywa: " << defensywa << "\n";
}