#pragma once
#include <vector>
#include <raylib.h>

/** @brief Klasa zarzadzajaca siatka planszy */
class Siatka {
public:
    Siatka();
    /** @brief Wypelnia plansze zerami */
    void Inicjalizuj();
    /** @brief Wypisuje stan siatki w konsoli (debug) */
    void Print();
    /** @brief Rysuje plansze i zablokowane klocki */
    void Rysuj();
    /** @brief Sprawdza, czy pozycja jest poza plansza */
    bool KomorkaNaZewnatrz(int wiersz, int kolumna);
    /** @brief Sprawdza, czy komorka ma wartosc 0 */
    bool CzyKomorkaPusta(int wiersz, int kolumna);
    /** @brief Usuwa pelne wiersze i przesuwa reszte w dol */
    int UsunPelnyWiersz();
    int siatka[20][10];
private:
    /** @brief Sprawdza czy caly wiersz jest pelny */
    bool CzyWierszJestPelny(int wiersz);
    /** @brief zeruje wybrany wiersz */
    void WyczyscWiersz(int wiersz);
    /** @brief Przesuwa wiersz w dol */
    void PrzesunWiersz(int wiersz, int ilosc_wierszy);

    int ilosc_wierszy;
    int ilosc_kolumn;
    int wielk_komorki;
    std::vector<Color> kolory;

};