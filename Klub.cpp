#include "Klub.h"
#include <iostream>

using namespace std;
#include "Wyjatki.h"
Klub::Klub() : nazwa(""), budzet(0) {}

Klub::Klub(const string& nazwa, double budzet)
    : nazwa(nazwa), budzet(budzet) {}

Klub::~Klub() {
    for (int i = 0; i < getLiczbaZawodnikow(); i++) {
        delete sklad[i];
    }
}

string Klub::getNazwa() const { return nazwa; }
double Klub::getBudzet() const { return budzet; }
void Klub::setBudzet(double b) { budzet = b; }
int Klub::getLiczbaZawodnikow() const { return (int)sklad.size(); }

void Klub::dodajZawodnika(Zawodnik* z) {
    if (maZawodnika(*z)) {
        string nazwisko = z->getNazwisko();
        delete z;
        throw ZawodnikJuzWKlubieException(nazwisko);
    }
    if (znajdzPoNumerze(z->getNumer()) != nullptr) {
        int numer = z->getNumer();
        delete z;
        throw ZajetyNumerException(numer);
    }
    sklad.push_back(z);
}

Zawodnik* Klub::znajdzPoNumerze(int numer) const {
    for (int i = 0; i < getLiczbaZawodnikow(); i++) {
        if (sklad[i]->getNumer() == numer) {
            return sklad[i];
        }
    }
    return nullptr;
}

Zawodnik* Klub::znajdzPoNazwisku(const string& nazwisko) const {
    for (int i = 0; i < getLiczbaZawodnikow(); i++) {
        if (sklad[i]->getNazwisko() == nazwisko) {
            return sklad[i];
        }
    }
    return nullptr;
}
Zawodnik* Klub::wyjmijZawodnika(int numer) {
    for (int i = 0; i < getLiczbaZawodnikow(); i++) {
        if (sklad[i]->getNumer() == numer) {
            Zawodnik* z = sklad[i];
            sklad.erase(sklad.begin() + i);   // bez delete
            return z;
        }
    }
    throw BrakZawodnikaException("numer " + to_string(numer));
}

void Klub::usunZawodnika(int numer) {
    for (int i = 0; i < getLiczbaZawodnikow(); i++) {
        if (sklad[i]->getNumer() == numer) {
            delete sklad[i];
            sklad.erase(sklad.begin() + i);
            return;
        }
    }
    throw BrakZawodnikaException("numer " + to_string(numer));
}

void Klub::zmienNumer(int staryNumer, int nowyNumer) {
    Zawodnik* z = znajdzPoNumerze(staryNumer);
    if (z == nullptr) {
        throw BrakZawodnikaException("numer " + to_string(staryNumer));
    }
    if (znajdzPoNumerze(nowyNumer) != nullptr) {
        throw ZajetyNumerException(nowyNumer);
    }
    z->setNumer(nowyNumer); 
}

void Klub::wypiszSklad() const {
    cout << "=== " << nazwa << " (budzet: " << (long long)budzet << " EUR) ===\n";
    if (sklad.empty()) {
        cout << "Brak zawodnikow w klubie.\n";
    }
    for (int i = 0; i < getLiczbaZawodnikow(); i++) {
        sklad[i]->wypisz();
        cout << "\n";
    }
}

Zawodnik* Klub::getZawodnik(int indeks) const {
    return sklad[indeks];
}

bool Klub::maZawodnika(const Zawodnik& z) const {
    for (int i = 0; i < getLiczbaZawodnikow(); i++) {
        if (*sklad[i] == z) {
            return true;
        }
    }
    return false;
}

void Klub::sortujPoOcenie() {
    for (int i = 0; i < getLiczbaZawodnikow() - 1; i++) {
        for (int j = 0; j < getLiczbaZawodnikow() - 1 - i; j++) {
            if (*sklad[j] < *sklad[j + 1]) {
                Zawodnik* temp = sklad[j];
                sklad[j] = sklad[j + 1];
                sklad[j + 1] = temp;
            }
        }
    }
}

double Klub::obliczSileDruzyny() const {
    if (sklad.empty()) return 0.0;
    double suma = 0.0;
    for (int i = 0; i < getLiczbaZawodnikow(); i++) {
        suma += sklad[i]->obliczOceneMeczowa(); // polimorfizm
    }
    return suma / getLiczbaZawodnikow();
}