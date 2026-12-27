#include "raylib.h"
#include "states.hpp"
#include "song_data.hpp"
#include "lanes.hpp"
#include "as4k_globals.hpp"
#include <vector>

class PlayState : public State {

private:
const KeyboardKey BINDS[4] = {KEY_D, KEY_F, KEY_J, KEY_K};
const int MAX_NOTES = 50;
const float HIT_WINDOW = 0.1f;

SongMeta sdata;
std::string debug_string = "hi";
Music csong;
int score = 0;
bool is_down[4] = {false, false, false, false};
bool was_down[4] = {false, false, false, false};
std::vector<Note> notepool;
std::vector<Note> active_notes;
int total_spawned = 0;

void handle_notes()
{
    if ((active_notes.size() < MAX_NOTES) && ((notepool.size() - total_spawned) != 0))
    {
        active_notes.push_back(notepool[total_spawned]);
        total_spawned++;
    }

    for (int i = 0; i < active_notes.size(); i++)
    {
        if ((GetMusicTimePlayed(csong) - 1.0f) > active_notes[i].time)
        {
            active_notes.erase(active_notes.begin() + i);
        }
    }

}

void handle_input()
{
    if (ROBOT_MODE)
    {
        for (int i = 0; i < (int)active_notes.size(); i++)
        {
            if (active_notes[i].time <= GetMusicTimePlayed(csong))
            {
                active_notes.erase(active_notes.begin() + i);
            }
        }
    }
    else
    {
    // this is some fucking ass but i'll fix it later. scanning every note is dumb and smelly.
    bool hit_this_frame[4] = {false, false, false, false};

    is_down[0] = (IsKeyDown(BINDS[0]));
    is_down[1] = (IsKeyDown(BINDS[1]));
    is_down[2] = (IsKeyDown(BINDS[2]));
    is_down[3] = (IsKeyDown(BINDS[3]));

    for (int i = 0; i < (int)active_notes.size(); i++)
    {
        if ((is_down[active_notes[i].lane] && !was_down[active_notes[i].lane]) && 
            (active_notes[i].time <= (GetMusicTimePlayed(csong) + HIT_WINDOW) && active_notes[i].time >= (GetMusicTimePlayed(csong) - HIT_WINDOW))
            && (!hit_this_frame[active_notes[i].lane]))
        {
            score += 10;
            active_notes.erase(active_notes.begin() + i);
            hit_this_frame[active_notes[i].lane] = true;
        }
    }

    // trying to set this to was_down = is_down said that was_down wasn't mutable.. which... just.. kind of isnt true? or at least thats how i interpreted it.
    // im new im new
    was_down[0] = is_down[0];
    was_down[1] = is_down[1];
    was_down[2] = is_down[2];
    was_down[3] = is_down[3];
}
}

public:
void _ready()
{
    sdata = get_song_data(thesong);

    csong = sdata.stream;
    notepool = sdata.chart;
    
    if (sdata.name != "INTERNAL:ERROR" && (IsAudioStreamValid(sdata.stream.stream)))
    {
        PlayMusicStream(csong);
    }
    else
    {
        mainstate = GameState::TROLOLO;
    }
    ready = true;
}

void _update()
{
    UpdateMusicStream(csong);

    handle_notes();
        
    debug_string = sdata.name + \
    "\nbpm: " + std::to_string(sdata.bpm) +
    "\n" + std::to_string(GetMusicTimePlayed(csong)) +
    "\n" + std::to_string(score) + 
    "\n" + "notes in note pool > " + std::to_string(notepool.size()) +
    "\n" + "active > " + std::to_string(active_notes.size()) +
    "\n" + "total amount spawned > " + std::to_string(total_spawned);

    handle_input();
}

void _draw()
{
    Color back = RAYWHITE;
    Color fore = BLACK;

    if (DARK_MODE)
    {
        back = BLACK;
        fore = RAYWHITE;
    }

    BeginDrawing();
    ClearBackground(back);
    DrawText("Another\nStupid\n4K\nRhythm Game", 32, 16, 24, fore);
    DrawText(debug_string.c_str(), 16, 300, 24, fore);
    DrawRectangle(0, 690, (int)((GetMusicTimePlayed(csong))/(GetMusicTimeLength(csong))*1280),30,GRAY);

    draw_strumline(480, 640, 5, 4, is_down, active_notes, GetMusicTimePlayed(csong), sdata.scroll_mult, GRAY, PINK, fore);
    EndDrawing();
}

void _process()
{
    if (!ready)
    {
        _ready();
    }
    _update();
    _draw();
}
};

