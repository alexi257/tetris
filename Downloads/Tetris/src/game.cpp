#include "game.h"
#include <random>


Gra::Gra() {
    siatka = Siatka();
    blocks = PobierzBlocki();
    obecny_block = WylosujBlock();
    nastepny_block = WylosujBlock();
    game_over = false;
    wynik = 0;
    aktywuj_efekt_tetris = false;

}

Block Gra::WylosujBlock() {
    if (blocks.empty()) {
    blocks = PobierzBlocki();
    };
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(0, blocks.size() - 1);
    int random = distrib(gen);
    Block block = blocks[random];
    blocks.erase(blocks.begin()+ random);
    return block;
}

std::vector<Block> Gra::PobierzBlocki() {
    return {IBlock(),JBlock(),LBlock(),OBlock(),SBlock(), TBlock(), ZBlock()};
}

void Gra::Rysuj() {
    siatka.Rysuj();
    obecny_block.Rysuj(11,11);
    nastepny_block.Rysuj(265, 295);
}

void Gra::ObslugaWejsc() {
    int klawisz = GetKeyPressed();
    if (game_over&&klawisz!=0) {
        game_over = false;
        Resetuj();
    }
    switch (klawisz) {
        case KEY_LEFT:
            PrzesunLewo();
            break;
        case KEY_RIGHT:
            PrzesunPrawo();
            break;
        case KEY_DOWN:
            PrzesunDol();
            break;
        case KEY_UP:
            ObrocBlock();
            break;

    }
}

void Gra::PrzesunLewo() {
    if (!game_over) {
        obecny_block.Przesun(0,-1);
        if (KomorkaNaZewnatrz() || DopasowanieBlocku() == false) {
            obecny_block.Przesun(0,1);
        }
    }
}

void Gra::PrzesunPrawo() {
    if (!game_over) {
        obecny_block.Przesun(0,1);
        if (KomorkaNaZewnatrz()|| DopasowanieBlocku() == false) {
            obecny_block.Przesun(0,-1);
        }
    }
}

void Gra::PrzesunDol() {
    if (!game_over) {
        obecny_block.Przesun(1,0);
        if (KomorkaNaZewnatrz()||DopasowanieBlocku() == false) {
            obecny_block.Przesun(-1,0);
            ZablokujBlock();
        }
    }
}

bool Gra::KomorkaNaZewnatrz() {
    std::vector<Pozycje> klocki = obecny_block.PobierzPozycjeKomorek();
    for (Pozycje item : klocki) {
        if (siatka.KomorkaNaZewnatrz(item.wiersz,item.kolumna)) {
            return true;
        }
    }
    return false;
}

void Gra::ObrocBlock() {
    if (!game_over) {
        obecny_block.Obroc();
        if (KomorkaNaZewnatrz()|| DopasowanieBlocku() == false) {
            obecny_block.CofnijObrot();
        }
    }
}

void Gra::ZablokujBlock() {
    std::vector<Pozycje> klocki = obecny_block.PobierzPozycjeKomorek();
    for (Pozycje item : klocki) {
        siatka.siatka[item.wiersz][item.kolumna] = obecny_block.id;
    }

    int usuniete_wiersze = siatka.UsunPelnyWiersz();
    AktualizujWynik(usuniete_wiersze);
    if (usuniete_wiersze == 4) {
        aktywuj_efekt_tetris = true;
    }
    obecny_block = nastepny_block;

    if (DopasowanieBlocku() == false) {
        game_over = true;
        return;
    }

    nastepny_block = WylosujBlock();
}

bool Gra::DopasowanieBlocku() {
    std::vector<Pozycje>klocki = obecny_block.PobierzPozycjeKomorek();
    for (Pozycje item : klocki) {
        if (siatka.CzyKomorkaPusta(item.wiersz,item.kolumna)== false) {
            return false;
        }
    }
    return true;
}

void Gra::Resetuj() {
    siatka.Inicjalizuj();
    blocks = PobierzBlocki();
    obecny_block = WylosujBlock();
    nastepny_block = WylosujBlock();
    wynik = 0;
}

void Gra::AktualizujWynik(int usuniete_linie) {
    switch (usuniete_linie) {
        case 1:
            wynik += 100;
            break;
        case 2:
            wynik += 300;
            break;
        case 3:
            wynik += 500;
            break;
        case 4:
            wynik += 800;
            break;
        default:
            break;
    }
}


