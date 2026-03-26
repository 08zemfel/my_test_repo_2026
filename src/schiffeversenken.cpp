#include <Arduino.h>
#include "schiffeversenken.h"
#include "controls.h"
#include <Adafruit_NeoPixel.h>

#define MTX_DATA 6
#define NUMPIXELS 64
#define HORIZONTAL 0
#define VERTICAL 1
#define LAST_PRESS 0.25  // zeit in Sekunden
#define BLINKTIME 100    // ship blink zeit wen man falsch plaziert (in millis)
#define ANIMATION_TIME 6 // zeit in Sekunden

int ship_number = 1;
extern controls controling; // eine globale Instanz

Adafruit_NeoPixel leds(NUMPIXELS, MTX_DATA, NEO_GRB + NEO_KHZ800);

void win_animation()
{
    int Wining[18]{9, 17, 25, 33, 41, 49, 42, 35, 27, 28, 36, 45, 14, 22, 30, 38, 46, 54};
    unsigned long start = millis();
    bool running = true;

    while (running)
    {
        leds.clear();

        for (int i = 0; i < 18; i++)
        {
            leds.setPixelColor(Wining[i], leds.Color(0, 255, 0));
        }
        leds.show();

        if (millis() - start > (ANIMATION_TIME * 1000))
        {
            running = false;
        }

        delay(10); // prevent tight loop
    }

    leds.clear();
    leds.show();
}

void lost_animation()
{
    int Losing[11]{9, 17, 25, 33, 41, 49, 50, 51, 52, 53, 54};
    unsigned long start = millis();
    bool running = true;

    while (running)
    {
        leds.clear();
        for (int i = 0; i < 11; i++)
        {
            leds.setPixelColor(Losing[i], leds.Color(255, 0, 0));
        }
        leds.show();

        if (millis() - start > (ANIMATION_TIME * 1000))
        {
            running = false;
        }
        delay(10); // prevent tight loop
    }

    leds.clear();
    leds.show();
}

// ================= SHIP PLACE =================
void schiffeversenken::ship_place()
{
    // ---- Startwerte ----
    Direction = HORIZONTAL;

    leds.begin();
    leds.setBrightness(10);
    leds.clear();
    leds.show();

    unsigned long last_ship_time = 0;
    int pos = 0;

    // Controls mit dieser Spielinstanz verbinden
    controling.init(this);

    // ---- Schiff Platzierungs-Loop ----
    while (ship_number < 6)
    {

        // Richtung wechseln
        if (controling.Button_Confrim_read())
        {
            if (Direction == HORIZONTAL)
            {
                // Prüfen ob vertikal noch ins Feld passt
                if (pos + (ship_sice - 1) * 8 < 64)
                {
                    Direction = VERTICAL;
                }
            }
            else
            {
                // Prüfen ob horizontal noch in der Reihe bleibt
                if ((pos % 8) + ship_sice <= 8)
                {
                    Direction = HORIZONTAL;
                }
            }
        }

        if (ship_number == 1)
        {

            pos = controling.joystick_read();

            // Ship Wert

            ship_sice = 5;

            if ((millis() - last_ship_time) > (LAST_PRESS * 1000))
            {
                if (controling.button_2_read())
                {
                    for (int i = 0; i < ship_sice; i++)
                    {
                        Positions[fuenfer_schiff_1[i]] = true;
                    }
                    ship_number++;
                    last_ship_time = millis();
                }
            }

            // ---- Schiff berechnen HORIZONTAL ----
            if (Direction == HORIZONTAL)
            {
                fuenfer_schiff_1[0] = pos;
                fuenfer_schiff_1[1] = pos + 1;
                fuenfer_schiff_1[2] = pos + 2;
                fuenfer_schiff_1[3] = pos + 3;
                fuenfer_schiff_1[4] = pos + 4;
            }
            else // VERTICAL
            {
                fuenfer_schiff_1[0] = pos;
                fuenfer_schiff_1[1] = pos + 8;
                fuenfer_schiff_1[2] = pos + 16;
                fuenfer_schiff_1[3] = pos + 24;
                fuenfer_schiff_1[4] = pos + 32;
            }

            // ---- Anzeigen ----
            leds.clear();

            // Anzeige

            // Sea
            for (int i = 0; i < 64; i++)
            {
                if (!Positions[i])
                {
                    leds.setPixelColor(i, leds.Color(0, 0, 255));
                }
            }

            for (int i = 0; i < ship_sice; i++)
            {
                leds.setPixelColor(fuenfer_schiff_1[i], leds.Color(0, 255, 0));
            }
            leds.show();

            delay(20); // Entprellung / Flackerschutz
        }

        // ---- Schiff-1-Platzierung ----
        if (ship_number == 2)
        {

            pos = controling.joystick_read();

            // Ship Wert

            ship_sice = 4;

            if ((millis() - last_ship_time) > (LAST_PRESS * 1000))
            {
                if (controling.button_2_read())
                {
                    bool collision = false;

                    // Prüfen ob eines der Felder schon belegt ist
                    for (int i = 0; i < ship_sice; i++)
                    {
                        if (Positions[vierer_schiff_1[i]] == true)
                        {
                            collision = true;
                        }
                    }

                    // Nur speichern wenn KEINE Kollision
                    if (!collision)
                    {
                        for (int i = 0; i < ship_sice; i++)
                        {
                            Positions[vierer_schiff_1[i]] = true;
                        }

                        ship_number++;
                        last_ship_time = millis();
                    }
                    else
                    {
                        bool blink_state = false;
                        unsigned long last_blink = 0;

                        for (int i = 0; i < 6; i++) // 3x AN + AUS
                        {
                            while ((millis() - last_blink) < BLINKTIME)
                                ;

                            last_blink = millis();

                            leds.clear();

                            if (blink_state)
                            {
                                // Sea
                                for (int i = 0; i < 64; i++)
                                {
                                    if (!Positions[i])
                                    {
                                        leds.setPixelColor(i, leds.Color(0, 0, 255));
                                    }
                                }

                                // Placed ships
                                for (int i = 0; i < 64; i++)
                                {
                                    if (Positions[i])
                                    {
                                        leds.setPixelColor(i, leds.Color(255, 0, 0));
                                    }
                                }

                                // Vierer schiff
                                for (int i = 0; i < 4; i++)
                                {
                                    leds.setPixelColor(vierer_schiff_1[i], leds.Color(0, 255, 0));
                                }
                            }

                            leds.show();

                            blink_state = !blink_state;
                        }
                    }
                }
            }

            // ---- Schiff berechnen HORIZONTAL ----
            if (Direction == HORIZONTAL)
            {
                vierer_schiff_1[0] = pos;
                vierer_schiff_1[1] = pos + 1;
                vierer_schiff_1[2] = pos + 2;
                vierer_schiff_1[3] = pos + 3;
            }
            else // VERTICAL
            {
                vierer_schiff_1[0] = pos;
                vierer_schiff_1[1] = pos + 8;
                vierer_schiff_1[2] = pos + 16;
                vierer_schiff_1[3] = pos + 24;
            }

            // ---- Anzeigen ----
            leds.clear();

            // Anzeige

            // Sea
            for (int i = 0; i < 64; i++)
            {
                if (!Positions[i])
                {
                    leds.setPixelColor(i, leds.Color(0, 0, 255));
                }
            }

            // Placed ships
            for (int i = 0; i < 64; i++)
            {
                if (Positions[i])
                {
                    leds.setPixelColor(i, leds.Color(255, 0, 0));
                }
            }

            // Vierer schiff
            for (int i = 0; i < 4; i++)
            {
                leds.setPixelColor(vierer_schiff_1[i], leds.Color(0, 255, 0));
            }

            leds.show();

            delay(20); // Entprellung / Flackerschutz
        }

        // ---- Schiff-2-Platzierung ----
        if (ship_number == 3)
        {

            pos = controling.joystick_read();

            // Ship Wert

            ship_sice = 3;

            if ((millis() - last_ship_time) > (LAST_PRESS * 1000))
            {
                if (controling.button_2_read())
                {
                    bool collision = false;

                    // Prüfen ob eines der Felder schon belegt ist
                    for (int i = 0; i < ship_sice; i++)
                    {
                        if (Positions[dreier_schiff_1[i]] == true)
                        {
                            collision = true;
                        }
                    }

                    // Nur speichern wenn KEINE Kollision
                    if (!collision)
                    {
                        for (int i = 0; i < ship_sice; i++)
                        {
                            Positions[dreier_schiff_1[i]] = true;
                        }

                        ship_number++;
                        last_ship_time = millis();
                    }
                    else
                    {
                        bool blink_state = false;
                        unsigned long last_blink = 0;

                        for (int i = 0; i < 6; i++) // 3x AN + AUS
                        {
                            while ((millis() - last_blink) < BLINKTIME)
                                ;

                            last_blink = millis();

                            leds.clear();

                            if (blink_state)
                            {

                                // Sea
                                for (int i = 0; i < 64; i++)
                                {
                                    if (!Positions[i])
                                    {
                                        leds.setPixelColor(i, leds.Color(0, 0, 255));
                                    }
                                }

                                // Placed ships
                                for (int i = 0; i < 64; i++)
                                {
                                    if (Positions[i])
                                    {
                                        leds.setPixelColor(i, leds.Color(255, 0, 0));
                                    }
                                }

                                // Dreier schiff/e
                                for (int i = 0; i < 3; i++)
                                {
                                    leds.setPixelColor(dreier_schiff_1[i], leds.Color(0, 255, 0));
                                }
                            }

                            leds.show();

                            blink_state = !blink_state;
                        }
                    }
                }
            }

            if (Direction == HORIZONTAL)
            {
                dreier_schiff_1[0] = pos;
                dreier_schiff_1[1] = pos + 1;
                dreier_schiff_1[2] = pos + 2;
            }
            else // VERTICAL
            {
                dreier_schiff_1[0] = pos;
                dreier_schiff_1[1] = pos + 8;
                dreier_schiff_1[2] = pos + 16;
            }

            leds.clear();

            // Anzeige

            // Sea
            for (int i = 0; i < 64; i++)
            {
                if (!Positions[i])
                {
                    leds.setPixelColor(i, leds.Color(0, 0, 255));
                }
            }

            // Placed ships
            for (int i = 0; i < 64; i++)
            {
                if (Positions[i])
                {
                    leds.setPixelColor(i, leds.Color(255, 0, 0));
                }
            }

            // Dreier schiff/e
            for (int i = 0; i < 3; i++)
            {
                leds.setPixelColor(dreier_schiff_1[i], leds.Color(0, 255, 0));
            }
            leds.show();

            delay(20); // Entprellung / Flackerschutz
        }

        if (ship_number == 4)
        {

            pos = controling.joystick_read();

            // Ship Wert

            ship_sice = 3;

            if ((millis() - last_ship_time) > (LAST_PRESS * 1000))
            {
                if (controling.button_2_read())
                {
                    bool collision = false;

                    // Prüfen ob eines der Felder schon belegt ist
                    for (int i = 0; i < ship_sice; i++)
                    {
                        if (Positions[dreier_schiff_2[i]] == true)
                        {
                            collision = true;
                        }
                    }

                    // Nur speichern wenn KEINE Kollision
                    if (!collision)
                    {
                        for (int i = 0; i < ship_sice; i++)
                        {
                            Positions[dreier_schiff_2[i]] = true;
                        }

                        ship_number++;
                        last_ship_time = millis();
                    }
                    else
                    {
                        bool blink_state = false;
                        unsigned long last_blink = 0;

                        for (int i = 0; i < 6; i++) // 3x AN + AUS
                        {
                            while ((millis() - last_blink) < BLINKTIME)
                                ;

                            last_blink = millis();

                            leds.clear();

                            if (blink_state)
                            {

                                // Sea
                                for (int i = 0; i < 64; i++)
                                {
                                    if (!Positions[i])
                                    {
                                        leds.setPixelColor(i, leds.Color(0, 0, 255));
                                    }
                                }

                                // Placed ships
                                for (int i = 0; i < 64; i++)
                                {
                                    if (Positions[i])
                                    {
                                        leds.setPixelColor(i, leds.Color(255, 0, 0));
                                    }
                                }

                                // Dreier schiff/e
                                for (int i = 0; i < 3; i++)
                                {
                                    leds.setPixelColor(dreier_schiff_2[i], leds.Color(0, 255, 0));
                                }
                            }

                            leds.show();

                            blink_state = !blink_state;
                        }
                    }
                }
            }

            if (Direction == HORIZONTAL)
            {
                dreier_schiff_2[0] = pos;
                dreier_schiff_2[1] = pos + 1;
                dreier_schiff_2[2] = pos + 2;
            }
            else // VERTICAL
            {
                dreier_schiff_2[0] = pos;
                dreier_schiff_2[1] = pos + 8;
                dreier_schiff_2[2] = pos + 16;
            }

            leds.clear();

            // Anzeige

            // Sea
            for (int i = 0; i < 64; i++)
            {
                if (!Positions[i])
                {
                    leds.setPixelColor(i, leds.Color(0, 0, 255));
                }
            }

            // Placed ships
            for (int i = 0; i < 64; i++)
            {
                if (Positions[i])
                {
                    leds.setPixelColor(i, leds.Color(255, 0, 0));
                }
            }

            // Dreier schiff/e
            for (int i = 0; i < 3; i++)
            {
                leds.setPixelColor(dreier_schiff_2[i], leds.Color(0, 255, 0));
            }
            leds.show();

            delay(20); // Entprellung / Flackerschutz
        }
        if (ship_number == 5)
        {

            pos = controling.joystick_read();

            // Ship Wert

            ship_sice = 2;

            if ((millis() - last_ship_time) > (LAST_PRESS * 1000))
            {
                if (controling.button_2_read())
                {
                    bool collision = false;

                    // Prüfen ob eines der Felder schon belegt ist
                    for (int i = 0; i < ship_sice; i++)
                    {
                        if (Positions[zweier_schiff_1[i]] == true)
                        {
                            collision = true;
                        }
                    }

                    // Nur speichern wenn KEINE Kollision
                    if (!collision)
                    {
                        for (int i = 0; i < ship_sice; i++)
                        {
                            Positions[zweier_schiff_1[i]] = true;
                        }

                        ship_number++;
                        last_ship_time = millis();
                    }
                    else
                    {
                        bool blink_state = false;
                        unsigned long last_blink = 0;

                        for (int i = 0; i < 6; i++) // 3x AN + AUS
                        {
                            while ((millis() - last_blink) < BLINKTIME)
                                ;

                            last_blink = millis();

                            leds.clear();

                            if (blink_state)
                            {

                                // Sea
                                for (int i = 0; i < 64; i++)
                                {
                                    if (!Positions[i])
                                    {
                                        leds.setPixelColor(i, leds.Color(0, 0, 255));
                                    }
                                }

                                // Placed ships
                                for (int i = 0; i < 64; i++)
                                {
                                    if (Positions[i])
                                    {
                                        leds.setPixelColor(i, leds.Color(255, 0, 0));
                                    }
                                }

                                // Zweier schiff
                                for (int i = 0; i < 2; i++)
                                {
                                    leds.setPixelColor(zweier_schiff_1[i], leds.Color(0, 255, 0));
                                }
                            }

                            leds.show();

                            blink_state = !blink_state;
                        }
                    }
                }
            }

            if (Direction == HORIZONTAL)
            {
                zweier_schiff_1[0] = pos;
                zweier_schiff_1[1] = pos + 1;
            }
            else // VERTICAL
            {
                zweier_schiff_1[0] = pos;
                zweier_schiff_1[1] = pos + 8;
            }

            leds.clear();

            // Anzeige

            // Sea
            for (int i = 0; i < 64; i++)
            {
                if (!Positions[i])
                {
                    leds.setPixelColor(i, leds.Color(0, 0, 255));
                }
            }

            // Zweier schiff
            for (int i = 0; i < 2; i++)
            {
                leds.setPixelColor(zweier_schiff_1[i], leds.Color(0, 255, 0));
            }
            leds.show();

            // Placed ships
            for (int i = 0; i < 64; i++)
            {
                if (Positions[i])
                {
                    leds.setPixelColor(i, leds.Color(255, 0, 0));
                }
            }

            delay(20); // Entprellung / Flackerschutz
        }
    }
}

bool schiffeversenken::ship_play()
{

    Serial.println("Schoting Start"); // hier später Komunikation

    unsigned long last_button = millis();

    int Hits = 0;
    int pos = 0;

    bool playing = 1;
    bool your_turn = 1;
    bool won = 0;
    bool lost = 0;

    int Hit_ships[64]{0};

    leds.begin();
    leds.setBrightness(10);
    leds.clear();
    leds.show();

    controling.init(this);

    Direction = HORIZONTAL;

    while (playing)
    {
        if (your_turn)
        {
            ship_sice = 1;
            pos = controling.joystick_read();
            if (millis() - last_button > (LAST_PRESS * 1000))
            {
                if (controling.button_2_read() && !Hit_ships[pos])
                {
                    // Hit
                    if (Positions[pos] == true)
                    {

                        Serial.println("Hit"); //seriele Kommunikation -> Hit LED
                        Hit_ships[pos] = 2;
                        Hits++;
                    }
                    // Miss
                    else
                    {

                        Serial.println("Miss"); //seriele Kommunikation -> Miss LED
                        Hit_ships[pos] = 1;
                    }
                    last_button = millis();
                }
                else if (controling.button_2_read() && Hit_ships[pos])
                {
                    bool blink_state = false;
                    unsigned long last_blink = 0;

                    for (int i = 0; i < 6; i++) // 3x AN + AUS
                    {
                        while ((millis() - last_blink) < BLINKTIME)
                            ;

                        last_blink = millis();

                        leds.clear();

                        if (blink_state)
                        {
                            for (int i = 0; i < 64; i++)
                            {
                                if (Hit_ships[i] == 2)
                                {
                                    leds.setPixelColor(i, leds.Color(0, 255, 0));
                                }
                                else if (Hit_ships[i] == 1)
                                {
                                    leds.setPixelColor(i, leds.Color(255, 0, 0));
                                }
                                else
                                {
                                    leds.setPixelColor(i, leds.Color(0, 0, 255));
                                }
                            }

                            leds.setPixelColor(pos, leds.Color(255, 165, 0));
                        }

                        leds.show();

                        blink_state = !blink_state;
                    }
                    last_button = millis();
                }
            }
        }

        if (Hits == 17)
        {
            won = 1;
            playing = 0;
            Serial.println("Won");
        }

        // anzeige
        leds.clear();

        for (int i = 0; i < 64; i++)
        {
            if (Hit_ships[i] == 2)
            {
                leds.setPixelColor(i, leds.Color(0, 255, 0));
            }
            else if (Hit_ships[i] == 1)
            {
                leds.setPixelColor(i, leds.Color(255, 0, 0));
            }
            else
            {
                leds.setPixelColor(i, leds.Color(0, 0, 255));
            }
        }

        leds.setPixelColor(pos, leds.Color(255, 165, 0));
        leds.show();

        // Game finish
    }

    if (won)
    {
        win_animation();
        ship_number = 1;
        for (int i = 0; i < 64; i++)
        {
            Positions[i] = false;
        }
    }

    if (lost)
    {
        lost_animation();
        ship_number = 1;

        for (int i = 0; i < 64; i++)
        {
            Positions[i] = false;
        }
    }

    return playing;
}
