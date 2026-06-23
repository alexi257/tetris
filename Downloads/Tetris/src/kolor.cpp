#include "kolor.h"
#include <vector>

const Color szary = {26,31,40, 255};
const Color zielony = {45, 230, 23, 255};
const Color czerwony = {232, 17, 17, 255};
const Color pomaranczowy = {226, 116, 17, 255};
const Color zolty = {237, 234, 4, 255};
const Color fioletowy = {166, 0 ,247, 255};
const Color turkus = {21, 204, 209, 255};
const Color niebieski = {13, 64, 216, 255};

std::vector<Color> WstawKoloryKomorek() {
    return {szary, zielony, czerwony, pomaranczowy, zolty, fioletowy, turkus, niebieski};
}