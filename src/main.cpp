// Joystick:
// High  > 800
// Low   < 200

#include <Arduino.h>
#include "controls.h"
#include "schiffeversenken.h"

#define GAME_START 0
#define GAME_PLAY 1
#define GAME_END 2

#define SHIFFE_VERSENKEN 0

// ===== GLOBALE EINZELINSTANZEN =====
controls controling;
schiffeversenken player;

int game = SHIFFE_VERSENKEN;
int game_state = GAME_START;

void(* softReset) (void) = 0;
  



void setup()
{
    Serial.begin(115200);
    Serial.println("Start");

    // Setup der schiffe
    player.ship_place();
}

void loop()
{

    if (game == SHIFFE_VERSENKEN)
    {
        // Komunikation senden Spiel = Schiffeversenken
        if (game_state == 0)
        {
            player.ship_place();
            game_state = GAME_PLAY;
            Serial.println(game_state);
            }
        else if (game_state == GAME_PLAY)
        {
            if (!player.ship_play())
            {
                game_state = GAME_END;
            }
        }
        else if (game_state == GAME_END)
        {
            Serial.println("GAME_END");
            softReset();
        }
        
    }
}
