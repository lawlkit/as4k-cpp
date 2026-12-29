#include "raylib.h"
#include <string>
#pragma once

bool autoplay = false;

int keybinds[4] = {KEY_D, KEY_F, KEY_J, KEY_K};

Color PALETTE[11] = {BLACK, RAYWHITE, PINK, GRAY, PURPLE,
PINK, BLACK, PURPLE, YELLOW, ORANGE, RED};

enum GamePalette {
    BACK,
    FORE,
    MAIN_ACCENT,
    INACTIVE,
    NOTE,
    SCORE,
    SCORESPACER,
    COOL_NOTE,
    OKAY_NOTE,
    SHITTY_NOTE,
    MISSED_NOTE
    
};

std::string thesong = "";

int mainstate = 0;
enum GameState {
    PLAY,
    TROLOLO
};


std::string trololo_message = "unknown error";