/* AS4K - Another Stupid 4k (Rhythm Game)
** made by lawlkit... for fun!
*/

#include <filesystem>
#include "raylib.h"
#include "as4k_globals.hpp"
#include "states.hpp"
#include "play_state.hpp"
#include "troll_state.hpp"

std::string fspath = std::filesystem::current_path().string();

void init_game()
{
    // get current path and check for assets folder
    std::string fspath = std::filesystem::current_path().string();
    std::filesystem::path assetspath = std::filesystem::u8path(fspath + "/assets");
    std::filesystem::path TMP_override_file = std::filesystem::u8path(fspath + "/launch.txt");
    
    if (!std::filesystem::exists(assetspath))
    {
        trololo_message = "could not locate assets folder";
        mainstate = 1;
    }

    if (std::filesystem::exists(TMP_override_file))
    {
        std::ifstream thing(TMP_override_file);
        std::getline(thing, thesong);

        std::string lazy = "";
        std::getline(thing, lazy);
        autoplay = (lazy == "autoplay=true");

    }
    


    // initialize window w raylib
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
            case GameState::PLAY:
            {
                state0._process();
                break;
            }
            case GameState::TROLOLO:
            {
                state1._process();
                break;
            }
        }
        
    }

    CloseWindow();
    return 0;
}