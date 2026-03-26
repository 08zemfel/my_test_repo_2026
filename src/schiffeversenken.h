#ifndef SCHIFFEVERSENKEN_H
#define SCHIFFEVERSENKEN_H

#include <Arduino.h>

#define HORIZONTAL 0
#define VERTICAL   1

class schiffeversenken
{
public:
    // ===== Spielzustand =====
    uint8_t ship_sice;     // aktuelle Schiffslänge
    uint8_t Direction = HORIZONTAL;


    bool Positions[64] = {false};
    

    // ===== Schiffe =====
    int fuenfer_schiff_1[5] = {0, 1, 2, 3, 4};
    
    int vierer_schiff_1[4] = {0, 1, 2, 3};

    int dreier_schiff_1[3] = {0, 1, 2};
    int dreier_schiff_2[3] = {0, 1, 2};

    int zweier_schiff_1[2] = {0, 1};

    // ===== Methoden =====
    void ship_place();
    bool ship_play();
};

#endif
