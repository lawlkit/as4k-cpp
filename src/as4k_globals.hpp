#include "raylib.h"
#include <string>
#pragma once

bool autoplay = false;

int keybinds[4] = {KEY_D, KEY_F, KEY_J, KEY_K};

Color PALETTE[15] = {BLACK, RAYWHITE, PINK, GRAY,
PINK, BLACK, PURPLE, YELLOW, ORANGE, RED,
Color{0, 0, 0, 0}};

Color note_palette[4] = { GREEN, GREEN, GREEN, GREEN};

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
    TRANSPARENCY_BLACK
    
};

std::string thesong = "";

int mainstate = 0;
enum GameState {
    PLAY,
    TROLOLO
};


std::string trololo_message = "unknown error";