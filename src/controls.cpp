#include <Arduino.h>
#include <Bounce2.h>
#include "controls.h"
#include "schiffeversenken.h"

#define JOYSTICK_Y A0
#define JOYSTICK_X A1
#define Button_Confrim 2
#define BUTTON_2 3
#define BUTTON_J 4
#define MEASURE_TIME 250 //(0.25 sekunden)
#define STICK_HIGH 800
#define STICK_LOW 200
#define MTX_DATA 6
#define NUMPIXELS 64
#define HORIZONTAL 0
#define VERTICAL 1

#define HORIZONTAL 0
#define VERTICAL 1

// Buttons
Bounce2::Button b1 = Bounce2::Button();
Bounce2::Button b2 = Bounce2::Button();
Bounce2::Button bj = Bounce2::Button();

// ================= INIT =================
void controls::init(schiffeversenken *g)
{
    game = g;

    pinMode(JOYSTICK_X, INPUT);
    pinMode(JOYSTICK_Y, INPUT);

    b1.attach(Button_Confrim, INPUT_PULLUP);
    b2.attach(BUTTON_2, INPUT_PULLUP);
    bj.attach(BUTTON_J, INPUT_PULLUP);

    b1.interval(5);
    b2.interval(5);
    bj.interval(5);

    runtime_links = millis();
    runtime_rechts = millis();
    runtime_hoch = millis();
    runtime_runter = millis();
}

// ================= JOYSTICK =================
int controls::joystick_read()
{
    int wert_y = analogRead(JOYSTICK_Y);
    int wert_x = analogRead(JOYSTICK_X);

    b1.update();
    b2.update();
    bj.update();

    int last_bit = Position;

    // ---- letztes Feld des Schiffs berechnen ----
    if (game->Direction == HORIZONTAL)
    {
        last_bit = Position + game->ship_sice - 1;
    }
    else if (game->Direction == VERTICAL)
    {
        last_bit = Position + (game->ship_sice - 1) * 8;
    }

    // ================= LINKS =================
    if ((millis() - runtime_links) > MEASURE_TIME)
    {
        if (wert_x > STICK_HIGH)
        {
            if (Position % 8 != 0 && last_bit % 8 != 0)
            {

                Position--;
                runtime_links = millis();
            }
        }
    }

    // ================= RECHTS =================
    if ((millis() - runtime_rechts) > MEASURE_TIME)
    {
        if (wert_x < STICK_LOW)
        {
            if (Position % 8 != 7 && last_bit % 8 != 7)
            {
                Position++;
                runtime_rechts = millis();
            }
        }
    }

    // ================= RUNTER =================
    if ((millis() - runtime_runter) > MEASURE_TIME)
    {
        if (wert_y < STICK_LOW)
        {
            if (Position >= 8 && last_bit >= 8)
            {
                Position -= 8;
                runtime_runter = millis();
            }
        }
    }

    // ================= HOCH =================
    if ((millis() - runtime_hoch) > MEASURE_TIME)
    {
        if (wert_y > STICK_HIGH)
        {
            if (Position <= 55 && last_bit <= 55)
            {
                Position += 8;
                runtime_hoch = millis();
            }
        }
    }

    return Position;
}

// ================= BUTTONS =================
int controls::Button_Confrim_read()
{
    //Serial.println("Button 1");
    return b1.rose();
}

int controls::button_2_read()
{
    //Serial.println("Button 2");
    return b2.rose();
}

int controls::button_j_read()
{
    //Serial.println("Button Joystick");
    return bj.rose();
}
