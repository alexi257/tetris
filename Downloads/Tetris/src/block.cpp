#include "block.h"

Block::Block() {
    wielk_komorki = 30;
    stan_rotacji = 0;
    kolory = WstawKoloryKomorek();
    przes_wiersza = 0;
    przes_kolumny = 0;
}

void Block::Rysuj(int przesuniecieX,int przesuniecieY) {
    std::vector<Pozycje> klocki = PobierzPozycjeKomorek();
    for (Pozycje item : klocki) {
        int x = item.kolumna * wielk_komorki + przesuniecieX;
        int y = item.wiersz * wielk_komorki + przesuniecieY;
        int rozmiar = wielk_komorki - 1;

        float zaokraglenie = 0.25f;
        int segmenty = 4;

        Rectangle rec = { (float)x, (float)y, (float)rozmiar, (float)rozmiar };

        DrawRectangleRounded(rec, zaokraglenie, segmenty, kolory[id]);

        Rectangle polysk = { (float)x + 2, (float)y + 2, (float)rozmiar - 4, (float)rozmiar / 3.0f };
        DrawRectangleRounded(polysk, zaokraglenie, segmenty, Fade(WHITE, 0.25f));

        Rectangle cien = { (float)x + 1, (float)y + 1, (float)rozmiar - 2, (float)rozmiar - 2 };
        DrawRectangleRoundedLines(cien, zaokraglenie, segmenty, Fade(BLACK, 0.3f));

        DrawRectangleRoundedLines(rec, zaokraglenie, segmenty, Fade(WHITE, 0.4f));
    }
}

void Block::Przesun(int wiersze, int kolumny) {
    przes_wiersza += wiersze;
    przes_kolumny += kolumny;
}

std::vector<Pozycje> Block::PobierzPozycjeKomorek() {
    std::vector<Pozycje> klocki = komorki[stan_rotacji];
    std::vector<Pozycje > przesuniete_klocki;
    for (Pozycje item : klocki) {
        Pozycje nowa_p = Pozycje(item.wiersz + przes_wiersza, item.kolumna + przes_kolumny);
        przesuniete_klocki.push_back(nowa_p);
    }
    return przesuniete_klocki;
}

void Block::Obroc() {
    stan_rotacji ++;
    if (stan_rotacji == (int)komorki.size()) {
        stan_rotacji = 0;
    }
}

void Block::CofnijObrot() {
    stan_rotacji --;
    if (stan_rotacji == -1) {
        stan_rotacji = komorki.size() - 1;
    }
}
