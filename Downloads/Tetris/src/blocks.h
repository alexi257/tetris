#pragma once
#include "block.h"
#include "pozycje.h"
/** @brief Klasa reprezentujaca klocek L */
class LBlock:public Block{
public:
    LBlock(){
        id = 1;
        komorki[0] = {Pozycje(0,2),Pozycje(1,0),  Pozycje(1,1), Pozycje(1,2)};
        komorki[1] = {Pozycje(0,1),Pozycje(1,1),  Pozycje(2,1), Pozycje(2,2)};
        komorki[2] = {Pozycje(1,0),Pozycje(1,1),  Pozycje(1,2), Pozycje(2,0)};
        komorki[3] = {Pozycje(0,0),Pozycje(0,1),  Pozycje(1,1), Pozycje(2,1)};
        Przesun(0,3);

    }
};
/** @brief Klasa reprezentujaca klocek J */
class JBlock:public Block{
public:
    JBlock(){
        id = 2;
        komorki[0] = {Pozycje(0,0),Pozycje(1,0),  Pozycje(1,1), Pozycje(1,2)};
        komorki[1] = {Pozycje(0,1),Pozycje(0,2),  Pozycje(1,1), Pozycje(2,1)};
        komorki[2] = {Pozycje(1,0),Pozycje(1,1),  Pozycje(1,2), Pozycje(2,2)};
        komorki[3] = {Pozycje(0,1),Pozycje(1,1),  Pozycje(2,0), Pozycje(2,1)};
        Przesun(0,3);
    }
};
/** @brief Klasa reprezentujaca klocek I */
class IBlock:public Block{
public:
    IBlock(){
        id = 3;
        komorki[0] = {Pozycje(1,0),Pozycje(1,1),  Pozycje(1,2), Pozycje(1,3)};
        komorki[1] = {Pozycje(0,2),Pozycje(1,2),  Pozycje(2,2), Pozycje(3,2)};
        komorki[2] = {Pozycje(2,0),Pozycje(2,1),  Pozycje(2,2), Pozycje(2,3)};
        komorki[3] = {Pozycje(0,1),Pozycje(1,1),  Pozycje(2,1), Pozycje(3,1)};
        Przesun(-1,3);
    }
};
/** @brief Klasa reprezentujaca klocek O */
class OBlock:public Block{
public:
    OBlock(){
        id = 4;
        komorki[0] = {Pozycje(0,0),Pozycje(0,1),  Pozycje(1,0), Pozycje(1,1)};
        Przesun(0,4);
    }
};
/** @brief Klasa reprezentujaca klocek S */
class SBlock:public Block{
public:
    SBlock(){
        id = 5;
        komorki[0] = {Pozycje(0,1),Pozycje(0,2),  Pozycje(1,0), Pozycje(1,1)};
        komorki[1] = {Pozycje(0,1),Pozycje(1,1),  Pozycje(1,2), Pozycje(2,2)};
        komorki[2] = {Pozycje(1,1),Pozycje(1,2),  Pozycje(2,0), Pozycje(2,1)};
        komorki[3] = {Pozycje(0,0),Pozycje(1,0),  Pozycje(1,1), Pozycje(2,1)};
        Przesun(0,3);
    }
};
/** @brief Klasa reprezentujaca klocek T */
class TBlock:public Block{
public:
    TBlock(){
        id = 6;
        komorki[0] = {Pozycje(0,1),Pozycje(1,0),  Pozycje(1,1), Pozycje(1,2)};
        komorki[1] = {Pozycje(0,1),Pozycje(1,1),  Pozycje(1,2), Pozycje(2,1)};
        komorki[2] = {Pozycje(1,0),Pozycje(1,1),  Pozycje(1,2), Pozycje(2,1)};
        komorki[3] = {Pozycje(0,1),Pozycje(1,0),  Pozycje(1,1), Pozycje(2,1)};
        Przesun(0,3);
    }
};
/** @brief Klasa reprezentujaca klocek Z*/
class ZBlock:public Block{
public:
    ZBlock(){
        id = 7;
        komorki[0] = {Pozycje(0,0),Pozycje(0,1),  Pozycje(1,1), Pozycje(1,2)};
        komorki[1] = {Pozycje(0,2),Pozycje(1,1),  Pozycje(1,2), Pozycje(2,1)};
        komorki[2] = {Pozycje(1,0),Pozycje(1,1),  Pozycje(2,1 ), Pozycje(2,2)};
        komorki[3] = {Pozycje(0,1),Pozycje(1,0),  Pozycje(1,1), Pozycje(2,0)};
        Przesun(0,3);
    }
};