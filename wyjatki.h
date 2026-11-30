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

#endif