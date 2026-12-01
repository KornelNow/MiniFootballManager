# Mini Football Manager

Aplikacja konsolowa w języku C++ realizująca symulator zarządzania klubem piłkarskim, transferami oraz rozgrywaniem meczów. Projekt wykorzystuje mechanizmy programowania obiektowego: enkapsulację, dziedziczenie, polimorfizm, przeciążanie operatorów oraz własną hierarchię wyjątków.

## Architektura projektu

Projekt został podzielony na pliki nagłówkowe (`.h`) oraz implementacyjne (`.cpp`):

* **Hierarchia zawodników (`Zawodnik`, `Bramkarz`, `Obronca`, `Pomocnik`, `Napastnik`):**
  * `Zawodnik` to klasa bazowa przechowująca wspólne dane (imię, nazwisko, wiek, numer, ocena ogólna) z walidacją w setterach oraz wirtualnymi metodami `obliczWartoscRynkowa()`, `obliczOceneMeczowa()` i `wypisz()`.
  * Klasy pochodne dodają statystykę specyficzną dla pozycji (`refleks`, `defensywa`, `podania`, `skutecznosc`) i przesłaniają metody wirtualne (`override`), co umożliwia polimorficzne wyliczanie wartości rynkowej i siły drużyny.
* **Zarządzanie kadrą i ligą (`Klub`, `Liga`):**
  * `Klub` zarządza budżetem i kadrą zawodników (`std::vector<Zawodnik*>`), odpowiadając za zwalnianie pamięci w destruktorze (kompozycja). Realizuje operacje CRUD (dodawanie, usuwanie, wyszukiwanie, zmiana numeru), sortowanie składu oraz obliczanie siły zespołu.
  * `Liga` przechowuje kluby oraz listę wolnych zawodników, obsługuje rynek transferowy (kupno od wolnych agentów i między klubami) oraz symulację meczów (`symulujMecz()`).
* **Przeciążone operatory (w `Zawodnik`):**
  * `operator==` – wykrywanie duplikatów zawodników przy dodawaniu do klubu.
  * `operator<` – porównywanie oceny meczowej, wykorzystywane przy sortowaniu rankingu składu.
  * `operator<<` – formatowanie i wypisywanie danych zawodnika na strumień wyjściowy.
* **Obsługa wyjątków (`wyjatki.h`):**
  * Bazowa klasa `BladProgramu` dziedzicząca po `std::exception` oraz 6 wyspecjalizowanych wyjątków: `ZajetyNumerException`, `BrakZawodnikaException`, `NieprawidlowaWartoscException`, `NiewystarczajaceSrodkiException`, `ZaMalySkladException`, `ZawodnikJuzWKlubieException`.

## Schemat klas UML

```mermaid
classDiagram
    class Zawodnik {
        -string imie
        -string nazwisko
        -int wiek
        -int numer
        -int ocena
        +Zawodnik()
        +Zawodnik(imie, nazwisko, wiek, numer, ocena)
        +~Zawodnik()
        +getImie() string
        +getNazwisko() string
        +getWiek() int
        +getNumer() int
        +getOcena() int
        +setWiek(wiek) void
        +setNumer(numer) void
        +setOcena(ocena) void
        +obliczWartoscRynkowa() double
        +obliczOceneMeczowa() double
        +wypisz() void
        +operator==(inny) bool
        +operator<(inny) bool
    }

    class Bramkarz {
        -int refleks
        +getRefleks() int
        +setRefleks(refleks) void
        +obliczWartoscRynkowa() double
        +obliczOceneMeczowa() double
        +wypisz() void
    }

    class Obronca {
        -int defensywa
        +getDefensywa() int
        +setDefensywa(defensywa) void
        +obliczWartoscRynkowa() double
        +obliczOceneMeczowa() double
        +wypisz() void
    }

    class Pomocnik {
        -int podania
        +getPodania() int
        +setPodania(podania) void
        +obliczWartoscRynkowa() double
        +obliczOceneMeczowa() double
        +wypisz() void
    }

    class Napastnik {
        -int skutecznosc
        +getSkutecznosc() int
        +setSkutecznosc(skutecznosc) void
        +obliczWartoscRynkowa() double
        +obliczOceneMeczowa() double
        +wypisz() void
    }

    class Klub {
        -string nazwa
        -double budzet
        -vector~Zawodnik*~ sklad
        +dodajZawodnika(z) void
        +usunZawodnika(numer) void
        +znajdzPoNumerze(numer) Zawodnik*
        +znajdzPoNazwisku(nazwisko) Zawodnik*
        +wyjmijZawodnika(numer) Zawodnik*
        +zmienNumer(stary, nowy) void
        +wypiszSklad() void
        +maZawodnika(z) bool
        +sortujPoOcenie() void
        +obliczSileDruzyny() double
    }

    class Liga {
        -vector~Klub*~ kluby
        -vector~Zawodnik*~ wolniZawodnicy
        +dodajKlub(klub) void
        +znajdzKlub(nazwa) Klub*
        +dodajWolnegoZawodnika(z) void
        +wypiszWolnych() void
        +kupOdWolnych(kupujacy, nazwisko, nowyNumer) void
        +kupOdKlubu(kupujacy, sprzedajacy, numer, nowyNumer) void
        +sprzedajKlubowi(sprzedajacy, kupujacy, numer, nowyNumer) void
        +symulujMecz(gospodarz, gosc) void
    }

    class BladProgramu {
        -string komunikat
        +what() const char*
    }

    Zawodnik <|-- Bramkarz
    Zawodnik <|-- Obronca
    Zawodnik <|-- Pomocnik
    Zawodnik <|-- Napastnik
    Klub *-- Zawodnik : kompozycja
    Liga *-- Klub : kompozycja
    Liga *-- Zawodnik : wolni zawodnicy
    BladProgramu <|-- ZajetyNumerException
    BladProgramu <|-- BrakZawodnikaException
    BladProgramu <|-- NieprawidlowaWartoscException
    BladProgramu <|-- NiewystarczajaceSrodkiException
    BladProgramu <|-- ZaMalySkladException
    BladProgramu <|-- ZawodnikJuzWKlubieException
```

## Instrukcja kompilacji i uruchomienia

Wymagany jest kompilator obsługujący standard C++11 lub nowszy (np. `g++` z pakietu MinGW-w64).

1. Sklonuj repozytorium i wejdź do folderu projektu:
   ```bash
   git clone https://github.com/KornelNow/MiniFootballManager.git
   cd MiniFootballManager
   ```
2. Skompiluj projekt:
   ```bash
   g++ main.cpp Zawodnik.cpp Bramkarz.cpp Obronca.cpp Pomocnik.cpp Napastnik.cpp Klub.cpp Liga.cpp -o program
   ```
3. Uruchom aplikację:
   ```bash
   ./program
   ```
   *(W Windows PowerShell: `.\program.exe`)*

## Przykłady działania programu

**Menu główne i symulacja meczu:**
```text
========================================
 MINI FOOTBALL MANAGER - Lech Poznan
 Budzet: 15000000 EUR | Sila: 73
========================================
1. Wyswietl sklad mojego klubu
2. Ranking skladu (sortowanie po ocenie)
3. Wyszukaj zawodnika po nazwisku
4. Zmien numer zawodnika
5. Zwolnij zawodnika z klubu
6. Kup wolnego zawodnika
7. Kup zawodnika od rywala (Legia Warszawa)
8. Symuluj mecz z Legia Warszawa
0. Wyjscie
Wybor: 8

=== WYNIK MECZU ===
Lech Poznan 2 : 1 Legia Warszawa
(Sila: 73 vs 70)
Wygral Lech Poznan (+500 000 EUR)
```

**Przykład działania obsługi wyjątków (próba nadania zajętego numeru):**
```text
Obecny numer zawodnika: 1
Nowy numer (1-99): 9

[BLAD] Numer 9 jest juz zajety
```