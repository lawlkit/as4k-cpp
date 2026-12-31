/* AS4K - Another Stupid 4k (Rhythm Game)
** made by lawlkit... for fun!
*/

#include <filesystem>
#include <string>
#include <vector>
#include "raylib.h"
#include "as4k_globals.hpp"
#include "states.hpp"
#include "play_state.hpp"
#include "troll_state.hpp"


void get_init_files()
{
    std::string tmp_string = "";
    
    // get current path and check for assets folder
    std::filesystem::path assets_path = std::filesystem::current_path() / std::filesystem::u8path("assets");
    std::filesystem::path userdata_path = std::filesystem::current_path() / std::filesystem::u8path("user_data");
    
    if (!std::filesystem::exists(assets_path))
    {
        trololo_message = "could not locate assets folder";
        mainstate = 1;
    }

    if (!std::filesystem::exists(userdata_path))
    {
        trololo_message = "could not locate userdata folder";
        mainstate = 1;
    }

    std::filesystem::path launch_conf = userdata_path / std::filesystem::u8path("launch.txt");
    if (std::filesystem::exists(launch_conf))
    {
        std::ifstream filestream(launch_conf);
        std::getline(filestream, thesong);
    }
    else
    {
        trololo_message = "could not find launch options\n(sorry!! no menu yet!!)";
        mainstate = 1;
    }

    std::filesystem::path user_conf = userdata_path / std::filesystem::u8path("userpref");
    if (std::filesystem::exists(user_conf))
    {
        std::ifstream filestream(user_conf);
        std::getline(filestream, tmp_string);

        // get keybinds
        tmp_string.erase(0, 11);
        std::stringstream stream(tmp_string);
        for (int i = 0; i < 4; i++)
        {
            std::getline(stream, tmp_string, ' ');
            std::printf((tmp_string + "\n").c_str());
            keybinds[i] = std::stoi(tmp_string);
        }

        std::getline(filestream, tmp_string);
        autoplay = (tmp_string == "autoplay = true");
        
        for (int i = 0; i < 4; i++)
        {
            Color tcol;
            std::getline(filestream, tmp_string);
            tmp_string.erase(0, 7);
            std::stringstream seam(tmp_string);
            std::printf((tmp_string+ "\n").c_str());
            std::getline(seam, tmp_string, ' ');
            tcol.r = std::stoi(tmp_string);
            std::getline(seam, tmp_string, ' ');
            tcol.g = std::stoi(tmp_string);
            std::getline(seam, tmp_string, ' ');
            tcol.b = std::stoi(tmp_string);

            tcol.a = 255;

            note_palette[i] = tcol;

            std::printf(std::to_string(tcol.r).c_str());
        }

    }
    else
    {
        trololo_message = "could not find launch options (sorry!! no menu yet!!)";
        mainstate = 1;
    }

}

void init_game()
{
    get_init_files();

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