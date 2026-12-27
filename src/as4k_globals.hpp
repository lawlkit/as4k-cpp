#include <string>
#pragma once

const bool DARK_MODE = true;
const bool ROBOT_MODE = false;

std::string thesong = "";

int mainstate = 0;
enum GameState {
    PLAY,
    TROLOLO
};


std::string trololo_message = "unknown error";