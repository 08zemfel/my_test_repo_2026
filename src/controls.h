#ifndef CONTROLS
#define CONTROLS

#include <Arduino.h>
#include <Bounce2.h>

class schiffeversenken;   //Forward Declaration

class controls
{
private:
    unsigned long runtime_links  = 0;
    unsigned long runtime_rechts = 0;
    unsigned long runtime_hoch   = 0;
    unsigned long runtime_runter = 0;

    int Position = 0;

    schiffeversenken* game;   //Zeiger auf das Spiel

public:
    void init(schiffeversenken* g);
    int joystick_read();

    int Button_Confrim_read();
    int button_2_read();
    int button_j_read();
};

#endif
