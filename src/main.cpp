/* AS4K - Another Stupid 4k (Rhythm Game)
** made by lawlkit... for fun!
** first time using raylib or c(++)
*/

#include "raylib.h"
#include "as4k_globals.hpp"
#include "states.hpp"
#include "play_state.hpp"
#include "troll_state.hpp"

void init_game()
{
    int screen_size[2] = {1280, 720};
    InitWindow(screen_size[0], screen_size[1], "Another Stupid 4K Rhythm Game");
    SetTargetFPS(60);
    InitAudioDevice();
}

int main(void)
{
    init_game();
    // this shit is silly but i cant really figure out the 'correct' way rn and i can't be bothered
    PlayState state0;
    TrollState state1;

    while (!WindowShouldClose())
    {
        switch (mainstate)
        {
            case 0:
            {
                state0._process();
                break;
            }
            case 1:
            {
                state1._process();
                break;
            }
        }
        
    }

    CloseWindow();
    return 0;
}