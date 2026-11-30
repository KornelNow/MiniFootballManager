#include "Napastnik.h"
#include <iostream>

using namespace std;

Napastnik::Napastnik() : Zawodnik(), skutecznosc(0) {}

Napastnik::Napastnik(const string& imie, const string& nazwisko,
                     int wiek, int numer, int ocena, int skutecznosc)
    : Zawodnik(imie, nazwisko, wiek, numer, ocena), skutecznosc(skutecznosc) {}

int Napastnik::getSkutecznosc() const { return skutecznosc; }
void Napastnik::setSkutecznosc(int s) { skutecznosc = s; }

double Napastnik::obliczWartoscRynkowa() const {
    return getOcena() * 60000.0 + skutecznosc * 30000.0;
}

double Napastnik::obliczOceneMeczowa() const {
    return 0.3 * getOcena() + 0.7 * skutecznosc;
}

void Napastnik::wypisz() const {
    Zawodnik::wypisz();
    cout << "   Pozycja: napastnik, skutecznosc: " << skutecznosc << "\n";
}