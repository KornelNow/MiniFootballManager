#ifndef KLUB_H
#define KLUB_H

#include <string>
#include <vector>
#include "Zawodnik.h"

using namespace std;

class Klub {
private:
    string nazwa;
    double budzet;
    vector<Zawodnik*> sklad;

public:
    Klub();
    Klub(const string& nazwa, double budzet);
    ~Klub();

    Klub(const Klub&) = delete;
    Klub& operator=(const Klub&) = delete;

    string getNazwa() const;
    double getBudzet() const;
    void setBudzet(double budzet);
    int getLiczbaZawodnikow() const;

    void dodajZawodnika(Zawodnik* z);
    void usunZawodnika(int numer);
    Zawodnik* znajdzPoNumerze(int numer) const;
    Zawodnik* znajdzPoNazwisku(const string& nazwisko) const;
    Zawodnik* wyjmijZawodnika(int numer);
    void zmienNumer(int staryNumer, int nowyNumer);

    void wypiszSklad() const;

    Zawodnik* getZawodnik(int indeks) const;
    bool maZawodnika(const Zawodnik& z) const;
    void sortujPoOcenie();

    double obliczSileDruzyny() const;
};

#endif