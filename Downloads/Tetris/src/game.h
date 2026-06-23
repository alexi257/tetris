#pragma once
#include "blocks.h"
#include "grid.h"

/** @brief Glowna klasa kontrolujaca logike rozgrywki i stany gry */
class Gra {
public:
    Gra();
    /** @brief Losuje kolejny klocek z puli bez powtorek */
    Block WylosujBlock();

    /** @brief Pobiera zestaw 7 podstawowych klockow */
    std::vector<Block> PobierzBlocki();

    /** @brief rysuje siatke oraz obecny i nastepny klocek */
    void Rysuj();

    /** @brief Obsluguje nacisniecia klawiszy przez gracza */
    void ObslugaWejsc();

    /** @brief Ruch klocka w lewo */
    void PrzesunLewo();

    /** @brief Ruch klocka w prawo */
    void PrzesunPrawo();

    /** @brief Ruch klocka w dol */
    void PrzesunDol();

    /** @brief Resetuje stan gry po przegranej */
    void Resetuj();

    Siatka siatka;
    bool aktywuj_efekt_tetris;
    bool game_over;
    int wynik;

private:
    /** @brief Sprawdza czy klocek wychodzi poza plansz */
    bool KomorkaNaZewnatrz();

    /** @brief Obraca klocek i sprawdza kolizje */
    void ObrocBlock();

    /** @brief Blokuje klocek na siatce i losuje nastepny */
    void ZablokujBlock();

    /** @brief Sprawdza, czy klocek nie nachodzi na inne */
    bool DopasowanieBlocku();

    /** @brief Nalicza punkty za usuniete linie */
    void AktualizujWynik(int usuniete_linie);

    std::vector<Block> blocks;
    Block obecny_block;
    Block nastepny_block;
};