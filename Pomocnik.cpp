#include "pomocnik.h"
#include <iostream>
using namespace std;

Pomocnik::Pomocnik() : Zawodnik(), podania(0) {}

Pomocnik::Pomocnik(const string& imie, const string& nazwisko,
                   int wiek, int numer, int ocena, int podania)
    : Zawodnik(imie, nazwisko, wiek, numer, ocena), podania(podania) {}

int Pomocnik::getPodania() const { return podania; }
void Pomocnik::setPodania(int p) { podania = p; }

double Pomocnik::obliczWartoscRynkowa() const {
    return getOcena() * 50000.0 + podania * 25000.0;
}

double Pomocnik::obliczOceneMeczowa() const {
    return 0.4 * getOcena() + 0.6 * podania;
}

void Pomocnik::wypisz() const {
    Zawodnik::wypisz();
    cout << "   Pozycja: pomocnik, podania: " << podania << "\n";
}