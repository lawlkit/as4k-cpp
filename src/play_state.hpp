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
const int MISS_PENALTY = 150;
const int NOTE_SCORES[4] = {300, 200, 150, 50};
const float COMBO_MULT = 0.08f;
const float MAX_COMBO_MULT = 2.5f;
const float COMBO_SIZE = 48.0f; // the combo text
const float COMBO_SMALL_SIZE = 24.0f; // the +score text
const int COMBO_BUMP = 10;

SongMeta sdata;
std::string debug_string = "hi";
Music csong;
int score = 0;
bool is_down[4] = {false, false, false, false};
bool was_down[4] = {false, false, false, false};
std::vector<Note> notepool;
std::vector<Note> active_notes;
int total_spawned = 0;
int combo = 0;
int missed = 0;
int combo_text_y_offset = 0;
int last_score_gain = 0;

bool hit_within(float song_pos, float target_time, float window)
{
    return song_pos >= (target_time - window) && song_pos <= (target_time + window);
}

int get_score_from_note(float targtime, float hittime, int curcombo)
{
    int returnscore = 0;
    std::string debugnote = "within the window";
    if (hit_within(hittime, targtime, 0.05)) { debugnote = "within 0.05s"; returnscore = NOTE_SCORES[0]; }
    else if (hit_within(hittime, targtime, 0.6)) { debugnote = "within 0.06s"; returnscore = NOTE_SCORES[1]; }
    else if (hit_within(hittime, targtime, 0.8)) { debugnote = "within 0.08s"; returnscore = NOTE_SCORES[2]; }
    else { returnscore = NOTE_SCORES[3]; }

    if (curcombo > 10)
    {
        returnscore = (int)(returnscore * std::max(1.0f, std::min(curcombo * COMBO_MULT, MAX_COMBO_MULT)));
    }
    printf(("+" + std::to_string(returnscore) + "; hit note " + debugnote + " with combo of " + std::to_string(curcombo) + "\n").c_str());
    last_score_gain = returnscore;
    return returnscore;
}

void handle_notes()
{
    if ((active_notes.size() < MAX_NOTES) && ((notepool.size() - total_spawned) != 0))
    {
        active_notes.push_back(notepool[total_spawned]);
        total_spawned++;
    }

    for (int i = 0; i < active_notes.size(); i++)
    {
        if ((GetMusicTimePlayed(csong) - HIT_WINDOW) > active_notes[i].time)
        {
            active_notes.erase(active_notes.begin() + i);
            printf(("-" + std::to_string(MISS_PENALTY) + "; missed note!\n").c_str());
            missed += 1;
            combo = 0;
        }
    }

}

void handle_input()
{
    if (autoplay)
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
    
    bool hit_this_frame[4] = {false, false, false, false};

    is_down[0] = (IsKeyDown(BINDS[0]));
    is_down[1] = (IsKeyDown(BINDS[1]));
    is_down[2] = (IsKeyDown(BINDS[2]));
    is_down[3] = (IsKeyDown(BINDS[3]));
    
    int note_process_size = 10 ? active_notes.size() > 10 : active_notes.size();

    for (int i = 0; i < note_process_size; i++)
    {

        if (autoplay)
        {
            if (active_notes[i].time <= GetMusicTimePlayed(csong))
            {
                is_down[active_notes[i].lane] = true;
                active_notes.erase(active_notes.begin() + i);
            }
        }

        else
        {

        if (
            (is_down[active_notes[i].lane]) && 
            //(!was_down[active_notes[i].lane]) && 
            (active_notes[i].time <= (GetMusicTimePlayed(csong) + HIT_WINDOW) && 
            active_notes[i].time >= (GetMusicTimePlayed(csong) - HIT_WINDOW)) &&
            (!hit_this_frame[active_notes[i].lane]))
        {
            combo += 1;
            combo_text_y_offset = COMBO_BUMP;
            score += get_score_from_note(active_notes[i].time, GetMusicTimePlayed(csong), combo);
            hit_this_frame[active_notes[i].lane] = true;
            active_notes.erase(active_notes.begin() + i);
        }
    }
    }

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

    if (autoplay) { printf("autoplay is enabled!\n");}
    ready = true;
}

void _update()
{
    UpdateMusicStream(csong);

    handle_notes();
        
    debug_string = sdata.name + \
    "\nbpm: " + std::to_string(sdata.bpm) +
    "\n" + std::to_string(GetMusicTimePlayed(csong)) +
    "\n" + std::to_string(score) + " | " + std::to_string(missed) + " misses" + 
    "\n" + "notes in note pool > " + std::to_string(notepool.size()) +
    "\n" + "active > " + std::to_string(active_notes.size()) +
    "\n" + "total amount spawned > " + std::to_string(total_spawned);

    handle_input();

    if (combo_text_y_offset > 0)
    {
        combo_text_y_offset--;
    }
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

    draw_strumline(480, 640, 5, 4, is_down, active_notes, GetMusicTimePlayed(csong), sdata.scroll_mult, GRAY, PINK, fore);

    // combo text

    std::string combo_text = "";
    std::string score_gain_text = "";
    if (combo > 0) { combo_text = std::to_string(combo); score_gain_text = "+" + std::to_string(last_score_gain); }


    Vector2 text_size = MeasureTextEx(GetFontDefault(), combo_text.c_str(), COMBO_SIZE, COMBO_SIZE*.1f);
    DrawTextEx(GetFontDefault(), combo_text.c_str(), (Vector2){(640.0f - (text_size.x * 0.5f)), 320.0f + (float)combo_text_y_offset}, COMBO_SIZE, 4, PINK);

    text_size = MeasureTextEx(GetFontDefault(), score_gain_text.c_str(), COMBO_SMALL_SIZE, COMBO_SMALL_SIZE*.1f);
    DrawTextEx(GetFontDefault(), score_gain_text.c_str(), (Vector2){(640.0f - (text_size.x * 0.5f)), 320.0f - COMBO_SMALL_SIZE}, COMBO_SMALL_SIZE, 4, PINK);



    // game title and debug text
    DrawText("Another\nStupid\n4K\nRhythm Game", 32, 16, 24, fore);
    DrawText(debug_string.c_str(), 16, 300, 24, fore);

    // music progress bar
    DrawRectangle(0, 690, (int)((GetMusicTimePlayed(csong))/(GetMusicTimeLength(csong))*1280),30,GRAY);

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

