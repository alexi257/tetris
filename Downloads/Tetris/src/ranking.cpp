#include "ranking.h"
#include <fstream>
#include <algorithm>

const std::string NAZWA_PLIKU = "src/ranking.txt";
const int MAX_POZYCJI = 5;

std::vector<WynikGracza> WczytajRanking() {
    std::vector<WynikGracza> lista;
    std::ifstream plik(NAZWA_PLIKU);

    if (plik.is_open()) {
        WynikGracza gracz;
        while (plik >> gracz.imie >> gracz.punkty) {
            lista.push_back(gracz);
        }
        plik.close();
    }
    return lista;
}

void ZapiszRanking(const std::vector<WynikGracza>& ranking) {
    std::ofstream plik(NAZWA_PLIKU);
    if (plik.is_open()) {
        for (const auto& gracz : ranking) {
            plik << gracz.imie << " " << gracz.punkty << "\n";
        }
        plik.close();
    }
}

void DodajDoRankingu(std::string imie, int punkty) {
    std::vector<WynikGracza> lista = WczytajRanking();

    lista.push_back({imie, punkty});

    std::sort(lista.begin(), lista.end(), [](const WynikGracza& a, const WynikGracza& b) {
        return a.punkty > b.punkty;
    });

    if (lista.size() > MAX_POZYCJI) {
        lista.resize(MAX_POZYCJI);
    }

    ZapiszRanking(lista);
}

int PobierzNajlepszyWynik() {
    std::vector<WynikGracza> lista = WczytajRanking();
    if (lista.empty()) {
        return 0;
    }
    return lista[0].punkty;
}