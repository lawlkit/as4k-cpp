#include "raylib.h"
#include <string>
#pragma once

bool autoplay = false;

int keybinds[4] = {KEY_D, KEY_F, KEY_J, KEY_K};

Color PALETTE[15] = {BLACK, RAYWHITE, PINK, GRAY,
PINK, BLACK, PURPLE, YELLOW, ORANGE, RED,
Color{255, 0, 255, 255}, 
Color{0, 255, 255, 255}, 
Color{0, 255, 0, 255}, 
Color{255, 0, 0, 255},
Color{0, 0, 0, 0}};

enum GamePalette {
    BACK,
    FORE,
    MAIN_ACCENT,
    INACTIVE,
    SCORE,
    SCORESPACER,
    COOL_NOTE,
    OKAY_NOTE,
    SHITTY_NOTE,
    MISSED_NOTE,
    NOTE0,
    NOTE1,
    NOTE2,
    NOTE3,
    TRANSPARENCY_BLACK
    
};

std::string thesong = "";

int mainstate = 0;
enum GameState {
    PLAY,
    TROLOLO
};


std::string trololo_message = "unknown error";