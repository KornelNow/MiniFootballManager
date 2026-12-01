#ifndef WYJATKI_H
#define WYJATKI_H

#include <exception>
#include <string>

using namespace std;

class BladProgramu : public exception {
private:
    string komunikat;

public:
    BladProgramu(const string& komunikat) : komunikat(komunikat) {}

    const char* what() const noexcept override {
        return komunikat.c_str();
    }
};

class ZajetyNumerException : public BladProgramu {
public:
    ZajetyNumerException(int numer)
        : BladProgramu("Numer " + to_string(numer) + " jest juz zajety") {}
};

class BrakZawodnikaException : public BladProgramu {
public:
    BrakZawodnikaException(const string& opis)
        : BladProgramu("Nie znaleziono zawodnika: " + opis) {}
};

class NieprawidlowaWartoscException : public BladProgramu {
public:
    NieprawidlowaWartoscException(const string& pole, int wartosc)
        : BladProgramu("Nieprawidlowa wartosc pola '" + pole + "': " + to_string(wartosc)) {}
};

class NiewystarczajaceSrodkiException : public BladProgramu {
public:
    NiewystarczajaceSrodkiException(double cena, double budzet)
        : BladProgramu("Za malo srodkow: cena " + to_string((long long)cena) +
                       " EUR, budzet " + to_string((long long)budzet) + " EUR") {}
};

class ZaMalySkladException : public BladProgramu {
public:
    ZaMalySkladException(const string& klub, int minimum)
        : BladProgramu("Klub " + klub + " nie moze oddac zawodnika (minimum " +
                       to_string(minimum) + " zawodnikow w skladzie)") {}
};

class ZawodnikJuzWKlubieException : public BladProgramu {
public:
    ZawodnikJuzWKlubieException(const string& nazwisko)
        : BladProgramu("Zawodnik " + nazwisko + " jest juz w tym klubie") {}
};
#endif