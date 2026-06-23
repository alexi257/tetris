#pragma once
#include <vector>
#include <map>
#include "pozycje.h"
#include "kolor.h"
/** @brief Klasa bazowa reprezentujaca pojedynczy klocek */
class Block {
public:
    Block();
    /** @brief Rysuje klocek na ekranie */
    void Rysuj(int przesuniecieX, int przesuniecieY);
    /** @brief Przesuwa pozycje klocka na plansze */
    void Przesun(int wiersze, int kolumny);
    /** @brief Zwraca realne pozycje komorek klocka */
    std::vector<Pozycje> PobierzPozycjeKomorek();
    /** @brief Obraca klocek w prawo*/
    void Obroc();
    /** @brief Cofa ostatni obrot */
    void CofnijObrot();
    int id;
    std::map<int, std::vector<Pozycje>> komorki;

private:
    int wielk_komorki;
    int stan_rotacji;
    std::vector<Color> kolory;
    int przes_wiersza;
    int przes_kolumny;

};