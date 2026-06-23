#pragma once
#include <string>
#include <vector>
/** @brief Struktura przechowujaca rekord pojedynczego gracza */
struct WynikGracza {
    std::string imie;
    int punkty;
};
/** @brief Wczytuje baze najlepszych wynikow z pliku tekstowego */
std::vector<WynikGracza> WczytajRanking();
/** @brief Zapisuje aktualna liste wynikow do pliku tekstowego */
void ZapiszRanking(const std::vector<WynikGracza>& ranking);
/** @brief Dodaj nowy wynik, sortuje go i ogranicza do TOP 5 */
void DodajDoRankingu(std::string imie, int punkty);
/** @brief Pobiera najwyzszy aktualny rekord punktowy (High Score) */
int PobierzNajlepszyWynik();