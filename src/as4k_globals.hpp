#include "raylib.h"
#include <string>
#pragma once

bool autoplay = false;

int keybinds[4] = {KEY_D, KEY_F, KEY_J, KEY_K};
 
std::string thesong = "";

int mainstate = 0;
enum GameState {
    PLAY,
    TROLOLO
};


std::string trololo_message = "unknown error";