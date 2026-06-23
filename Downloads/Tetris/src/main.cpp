#include <raylib.h>
#include "game.h"
#include <iostream>
#include "ranking.h"

enum StanGry { ROZGRYWKA, POMOC, TABLICA, GAME_OVER };

double ostatnia_aktualizacja = 0;

bool WywolanieZdarzenia(double interwal) {
    double obecny_czas = GetTime();
    if (obecny_czas - ostatnia_aktualizacja >= interwal) {
        ostatnia_aktualizacja = obecny_czas;
        return true;
    }
    return false;
}

int main()
{
    Color kolor_interfejsu = {44, 44, 159, 255};
    Color kolor_tla_gry = {10, 15, 30, 255};
    Color kolor_ramek_ui = {82, 101, 199, 255};

    InitWindow(500, 620, "Tetris");
    SetTargetFPS(60);

    Font czcionka = LoadFontEx("Anta-Regular.ttf", 64, 0, 0);
    Font czcionka2 = LoadFontEx("tetri.ttf", 64, 0, 0);
    Font czcionka3 = LoadFontEx("SecularOne-Regular.ttf", 64, 0, 0);
    Gra gra = Gra();

    StanGry aktualny_stan = ROZGRYWKA;
    int licznik_efektu_tetris = 0;
    int najlepszy_wynik = PobierzNajlepszyWynik();
    std::string nazwa_gracza = "";
    std::vector<WynikGracza>najlepsi_gracze;
    const int MAX_ZNAKOW = 10;

    bool zapisano_wynik = false;

    while ((WindowShouldClose()) == false) {

        if (aktualny_stan == ROZGRYWKA) {
            gra.ObslugaWejsc();
            if (WywolanieZdarzenia(0.3)) {
                gra.PrzesunDol();
            }
            if (gra.aktywuj_efekt_tetris) {
                licznik_efektu_tetris = 90;
                gra.aktywuj_efekt_tetris = false;
            }
            if (licznik_efektu_tetris > 0) {
                licznik_efektu_tetris--;
            }

            if (gra.game_over) {
                aktualny_stan = GAME_OVER;
            }
            if (IsKeyPressed(KEY_H)) {
                aktualny_stan = POMOC;
            }
            if (IsKeyPressed(KEY_T)) {
                najlepsi_gracze = WczytajRanking();
                aktualny_stan = TABLICA;
            }
        }
        else if (aktualny_stan == POMOC) {
            if (IsKeyPressed(KEY_H)) {
                aktualny_stan = ROZGRYWKA;
                }
            }

        else if (aktualny_stan == TABLICA) {
            if (IsKeyPressed(KEY_T)) {
                aktualny_stan = ROZGRYWKA;
            }
        }
        else if (aktualny_stan == GAME_OVER) {
            int klawisz_znak = GetCharPressed();
            while (klawisz_znak > 0) {
                if ((klawisz_znak >= 32) && (klawisz_znak <= 125) && (nazwa_gracza.length() < MAX_ZNAKOW)) {
                    nazwa_gracza += (char)klawisz_znak;
                }
                klawisz_znak = GetCharPressed();
            }

            if (IsKeyPressed(KEY_BACKSPACE) && !nazwa_gracza.empty()) {
                nazwa_gracza.pop_back();
            }

            if (IsKeyPressed(KEY_ENTER)) {
                if (nazwa_gracza.empty()) nazwa_gracza = "Anonim";

                DodajDoRankingu(nazwa_gracza, gra.wynik);

                gra.game_over = false;
                gra.Resetuj();
                najlepszy_wynik = PobierzNajlepszyWynik();
                nazwa_gracza = "";
                aktualny_stan = ROZGRYWKA;
            }
        }

        BeginDrawing();
        ClearBackground(kolor_interfejsu);

        if (aktualny_stan == ROZGRYWKA || aktualny_stan == GAME_OVER) {

            DrawRectangle(11, 11, 300, 600, kolor_tla_gry);

            char wynik_tekst[10];
            sprintf(wynik_tekst, "%d", gra.wynik);
            Vector2 wielkosc_tekstu = MeasureTextEx(czcionka, wynik_tekst, 32, 2);
            DrawTextEx(czcionka3, "Score", {350, 20}, 32, 2, WHITE);
            DrawRectangleRounded((Rectangle){335, 60, 145, 50}, 0.25f, 4, kolor_ramek_ui);
            DrawTextEx(czcionka, wynik_tekst, {(335 + (145 - wielkosc_tekstu.x) / 2), 70}, 32, 2, WHITE);

            char hs_tekst[10];
            sprintf(hs_tekst, "%d", najlepszy_wynik);
            Vector2 wielkosc_hs = MeasureTextEx(czcionka, hs_tekst, 32, 2);
            DrawTextEx(czcionka3, "Highest", {344, 120}, 25, 2, WHITE);
            DrawRectangleRounded((Rectangle){335, 155, 145, 50}, 0.25f, 4, kolor_ramek_ui);
            DrawTextEx(czcionka, hs_tekst, {(335 + (145 - wielkosc_hs.x) / 2), 165}, 32, 2, WHITE);

            DrawTextEx(czcionka3, "Next", {350, 220}, 32, 2, WHITE);
            DrawRectangleRounded((Rectangle){335, 260, 145, 145}, 0.15f, 4, kolor_ramek_ui);

            DrawTextEx(czcionka, "Nacisnij 'h' - Help", {335, 560}, 16, 2, LIGHTGRAY);
            DrawTextEx(czcionka, "Nacisnij 't' - Wyniki", {335, 580}, 16, 2, LIGHTGRAY);
            gra.Rysuj();

            if (licznik_efektu_tetris > 0 && aktualny_stan == ROZGRYWKA) {
                float przezroczystosc = (licznik_efektu_tetris > 30) ? 0.9f : (licznik_efektu_tetris / 30.0f);
                Vector2 rozmiar_bonusu = MeasureTextEx(czcionka, "TETRIS!", 46, 2);
                float bonusX = 30 + (260 - rozmiar_bonusu.x) / 2;
                float bonusY = 250 + (80 - rozmiar_bonusu.y) / 2;
                DrawTextEx(czcionka2, "TETRIS!", {bonusX, bonusY}, 46, 2, Fade(GOLD, przezroczystosc));
            }

            if (aktualny_stan == GAME_OVER) {
                DrawRectangle(11, 11, 300, 600, Fade(BLACK, 0.8f));

                DrawTextEx(czcionka, "GAME OVER", {50, 180}, 40, 2, RED);

                DrawTextEx(czcionka, "Enter your name:", {40, 260}, 22, 2, WHITE);

                DrawRectangleRounded((Rectangle){40, 300, 240, 45}, 0.2f, 4, kolor_ramek_ui);

                DrawTextEx(czcionka, nazwa_gracza.c_str(), {55, 310}, 24, 2, GOLD);

                if (((int)(GetTime() * 2) % 2) == 0) {
                    int szerokosc_tekstu = MeasureText(nazwa_gracza.c_str(), 24);
                    DrawRectangle(55 + szerokosc_tekstu + 2, 312, 3, 22, GOLD);
                }

                DrawTextEx(czcionka, "Press ENTER to save", {45, 380}, 18, 2, LIGHTGRAY);
            }
        }
        else if (aktualny_stan == POMOC) {
            DrawRectangle(20, 20, 460, 580, kolor_tla_gry);
            DrawRectangleRoundedLines((Rectangle){20, 20, 460, 580}, 0.05f, 4, kolor_ramek_ui);

            DrawTextEx(czcionka, "INSTRUKCJA GRY", {90, 50}, 40, 2, GOLD);
            DrawTextEx(czcionka, "Sterowanie:", {40, 140}, 28, 2, WHITE);
            DrawTextEx(czcionka, "Strzalka w Lewo  - Ruch w lewo", {40, 190}, 20, 2, LIGHTGRAY);
            DrawTextEx(czcionka, "Strzalka w Prawo - Ruch w prawo", {40, 230}, 20, 2, LIGHTGRAY);
            DrawTextEx(czcionka, "Strzalka w Gore  - Obrot klocka", {40, 270}, 20, 2, LIGHTGRAY);
            DrawTextEx(czcionka, "Strzalka w Dol   - Przyspieszenie", {40, 310}, 20, 2, LIGHTGRAY);

            DrawTextEx(czcionka, "Nacisnij 'h', aby wrocic", {100, 500}, 22, 2, GOLD);
        }
        else if (aktualny_stan == TABLICA) {
            DrawRectangle(20, 20, 460, 580, kolor_tla_gry);
            DrawRectangleRoundedLines((Rectangle){20, 20, 460, 580}, 0.05f, 4, kolor_ramek_ui);

            DrawTextEx(czcionka, "TOP 5 GRACZY", {120, 50}, 40, 2, GOLD);

            int startY = 160;
            for (size_t i = 0; i < najlepsi_gracze.size(); i++) {
                std::string pozycja = std::to_string(i + 1) + ". " + najlepsi_gracze[i].imie;
                std::string pkt_tekst = std::to_string(najlepsi_gracze[i].punkty);

                DrawTextEx(czcionka, pozycja.c_str(), {60, (float)startY}, 24, 2, WHITE);
                DrawTextEx(czcionka, pkt_tekst.c_str(), {340, (float)startY}, 24, 2, GREEN);

                DrawLine(50, startY + 35, 450, startY + 35, Fade(kolor_ramek_ui, 0.4f));

                startY += 60;
            }

            if (najlepsi_gracze.empty()) {
                DrawTextEx(czcionka, "Brak zapisanych wynikow", {100, 250}, 20, 2, LIGHTGRAY);
            }

            DrawTextEx(czcionka, "Nacisnij 't', aby wrocic", {110, 530}, 22, 2, GOLD);
        }

        EndDrawing();
    }

    UnloadFont(czcionka);
    UnloadFont(czcionka2);
    UnloadFont(czcionka3);
    CloseWindow();
    return 0;
}