#include "grid.h"
#include <iostream>
#include "kolor.h"

Siatka::Siatka() {
    ilosc_wierszy = 20;
    ilosc_kolumn = 10;
    wielk_komorki = 30;
    Inicjalizuj();
    kolory = WstawKoloryKomorek();
}

void Siatka::Inicjalizuj() {
    for (int wiersz = 0; wiersz < ilosc_wierszy; wiersz++) {
        for (int kolumna= 0; kolumna < ilosc_kolumn; kolumna++) {
            siatka[wiersz][kolumna] = 0;
        }
    }
}

void Siatka::Print() {
    for (int wiersz = 0; wiersz < ilosc_wierszy; wiersz++) {
        for (int kolumna= 0; kolumna < ilosc_kolumn; kolumna++) {
            std:: cout << siatka[wiersz][kolumna] << " ";
        }
        std:: cout << std::endl;
    }
}


void Siatka::Rysuj() {
    for (int wiersz = 0; wiersz < 20; wiersz++) {
        for (int kolumna = 0; kolumna < 10; kolumna++) {
            int id_koloru = siatka[wiersz][kolumna];

            int x = kolumna * wielk_komorki + 11;
            int y = wiersz * wielk_komorki + 11;
            int rozmiar = wielk_komorki - 1;

            float zaokraglenie = 0.25f;
            int segments = 4;
            Rectangle rec = { (float)x, (float)y, (float)rozmiar, (float)rozmiar };

            if (id_koloru != 0) {
                DrawRectangleRounded(rec, zaokraglenie, segments, kolory[id_koloru]);

                Rectangle polysk= { (float)x + 2, (float)y + 2, (float)rozmiar - 4, (float)rozmiar / 3.0f };
                DrawRectangleRounded(polysk, zaokraglenie, segments, Fade(WHITE, 0.25f));

                Rectangle cien = { (float)x + 1, (float)y + 1, (float)rozmiar - 2, (float)rozmiar - 2 };
                DrawRectangleRoundedLines(cien, zaokraglenie, segments, Fade(BLACK, 0.3f));

                DrawRectangleRoundedLines(rec, zaokraglenie, segments, Fade(WHITE, 0.4f));
            } else {
                DrawRectangleRoundedLines(rec, zaokraglenie, segments, Fade(BLUE, 0.1f));
            }
        }
    }
}


bool Siatka::KomorkaNaZewnatrz(int wiersz, int kolumna) {
    if (wiersz >= 0&& wiersz< ilosc_wierszy && kolumna>=0 && kolumna < ilosc_kolumn) {
        return false;
    }
    return true;
}

bool Siatka::CzyKomorkaPusta(int wiersz, int kolumna) {
    if (siatka[wiersz][kolumna] == 0) {
        return true;
    }
    return false;
}

int Siatka::UsunPelnyWiersz() {
    int pelne = 0;
    for (int wiersz = ilosc_wierszy-1; wiersz >= 0; wiersz--) {
        if (CzyWierszJestPelny(wiersz)) {
            WyczyscWiersz((wiersz));
            pelne++;
        }
        else if (pelne>0) {
            PrzesunWiersz(wiersz, pelne);
        }
    }
    return pelne;
}

bool Siatka::CzyWierszJestPelny(int wiersz) {
    for (int kolumna = 0; kolumna < ilosc_kolumn; kolumna++) {
        if (siatka[wiersz][kolumna] == 0) {
            return false;
        }
    }
    return true;
}

void Siatka::WyczyscWiersz(int wiersz) {
    for (int kolumna = 0; kolumna < ilosc_kolumn; kolumna++) {
        siatka[wiersz][kolumna] = 0;
    }
}

void Siatka::PrzesunWiersz(int wiersz, int ilosc_wierszy) {
    for (int kolumna = 0; kolumna < ilosc_kolumn; kolumna++) {
        siatka[wiersz + ilosc_wierszy][kolumna] = siatka[wiersz][kolumna];
        siatka[wiersz][kolumna] = 0;
    }
}
