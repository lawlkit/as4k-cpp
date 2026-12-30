#include <string>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <vector>
#include <sstream>
#include "raylib.h"
#include "as4k_globals.hpp"
#pragma once

const std::string DPATH = "assets/songdata/";
const std::string FSONG = "/song";
const std::string FMETA = "/as4k.meta";
const std::string FCHAR = "/chart.as4k";
const std::string FBACK = "/songback.png";

class Note
{
    public:
    float time = 0.0f;
    int lane = 0;
};

class SongMeta
{
    public:
    std::string name = "unset";
    float bpm = 0.0f;
    Music stream;
    Texture2D background_image = {};
    std::vector<Note> chart;
    float scroll_mult = 1.0f;
};

void switch_to_trollmode(std::string p)
{
    trololo_message = "could not locate file @" + p;
    mainstate = GameState::TROLOLO;
    return;
}

SongMeta get_song_data(std::string path)
{
    SongMeta sdata;
    std::string paths[4] = {(DPATH + path + FMETA), (DPATH + path + FSONG), (DPATH + path + FCHAR), (DPATH + path + FBACK)};
    
    // go to troll mode if there is nothing in "thesong" variable
    if (paths[0] == (DPATH + FMETA))
    {
        trololo_message = "no song selected!?\n(do you have a song_override.txt file in root?)\n(yes i know its a shitty menu system)\n(i'll get to it later)";
        mainstate = GameState::TROLOLO;
        sdata.name = "INTERNAL:ERROR";
        return sdata;
    }


    // parse meta file
    std::string line;
    std::ifstream song_meta(paths[0].c_str());
    
    if (song_meta)
    {
        std::getline(song_meta, line);
        sdata.name = line;
        std::getline(song_meta, line);
        sdata.bpm = std::stof(line);
    }
    else
    {
        switch_to_trollmode(paths[0]);
        sdata.name = "INTERNAL:ERROR";
        return sdata;
    }


    // song loading
    Music songwav = LoadMusicStream((paths[1] + ".wav").c_str());
    Music songogg = LoadMusicStream((paths[1] + ".ogg").c_str());

    bool worked = false;

    if (IsMusicValid(songwav))
    {
        worked = true;
        sdata.stream = songwav;
    }
    
    if (IsMusicValid(songogg))
    {
        worked = true;
        sdata.stream = songogg;
    }
    
    if (!worked)
    {
        switch_to_trollmode(paths[1]);
        sdata.name = "INTERNAL:ERROR";
        return sdata;
    }

    // parse chart

    std::ifstream chartdat(paths[2]);
    std::string cnote_str;

    if (chartdat)
    {
        std::getline(chartdat, cnote_str);
        sdata.scroll_mult = std::stof(cnote_str);
        std::getline(chartdat, cnote_str);
        std::stringstream actual_chartdata(cnote_str);
        std::printf("parsing notes...\n");
        while (std::getline(actual_chartdata, cnote_str, ';'))
        {
            std::stringstream cn(cnote_str);
            std::string c;
            Note newnote;

            std::getline(cn, c, '/');
            newnote.time = std::stof(c);
            std::getline(cn, c);
            newnote.lane = std::stoi(c);

            sdata.chart.push_back(newnote);
            //std::printf(("parsed note: " + std::to_string(newnote.time) + " / " + std::to_string(newnote.lane) + "\n").c_str());
        }
        std::printf("parsing complete!\n");
    }
    else
    {
        switch_to_trollmode(paths[2]);
        sdata.name = "INTERNAL:ERROR";
        return sdata;    
    }

    // get image
    if (std::filesystem::exists(paths[3]))
    {
        sdata.background_image = LoadTexture(paths[3].c_str());
    }

    
    return sdata;
}