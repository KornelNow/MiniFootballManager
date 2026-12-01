#include "zawodnik.h"
#include <iostream>
#include "wyjatki.h"
using namespace std;
Zawodnik::Zawodnik() : imie(""), nazwisko(""), wiek(0), numer(0), ocena(0){}

Zawodnik::Zawodnik(const string& imie, const string& nazwisko,
                   int wiek, int numer, int ocena)
    : imie(imie), nazwisko(nazwisko), wiek(0), numer(0), ocena(0) {
    setWiek(wiek);
    setNumer(numer);
    setOcena(ocena);
}

string Zawodnik::getImie() const { return imie; }
string Zawodnik::getNazwisko() const { return nazwisko; }
int Zawodnik::getWiek() const { return wiek; }
int Zawodnik::getNumer() const { return numer; }
int Zawodnik::getOcena() const { return ocena; }

void Zawodnik::setWiek(int w) {
    if (w < 16 || w > 45) {
        throw NieprawidlowaWartoscException("wiek", w);
    }
    wiek = w;
}

void Zawodnik::setNumer(int n) {
    if (n < 1 || n > 99) {
        throw NieprawidlowaWartoscException("numer", n);
    }
    numer = n;
}

void Zawodnik::setOcena(int o) {
    if (o < 0 || o > 100) {
        throw NieprawidlowaWartoscException("ocena", o);
    }
    ocena = o;
}

double Zawodnik::obliczWartoscRynkowa() const {
    return ocena * 100000.0;
}

void Zawodnik::wypisz() const {
    cout << "#" << numer << " " << imie << " " << nazwisko << ", wiek: " << wiek << ", ocena: " << ocena << ", wartosc: " << (long long)obliczWartoscRynkowa() << " EUR" << endl;
}

double Zawodnik::obliczOceneMeczowa() const {
    return ocena;
}

bool Zawodnik::operator==(const Zawodnik& inny) const {
    return imie == inny.imie && nazwisko == inny.nazwisko && wiek == inny.wiek;
}

bool Zawodnik::operator<(const Zawodnik& inny) const {
    return obliczOceneMeczowa() < inny.obliczOceneMeczowa();
}

ostream& operator<<(ostream& os, const Zawodnik& z) {
    os << "#" << z.getNumer() << " " << z.getImie() << " " << z.getNazwisko()
       << " (ocena meczowa: " << z.obliczOceneMeczowa() << ")";
    return os;
}