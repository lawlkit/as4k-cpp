#include "raylib.h"
#include <vector>
#include "song_data.hpp"
#pragma once

const int RECEPTACLE_SIZE = 96;

int get_strumline_xlength(int spacing, int lanecount)
{
    int minus1 = lanecount - 1;
    return (RECEPTACLE_SIZE) + (minus1 * RECEPTACLE_SIZE) + (minus1 * spacing);
}

int get_strumline_xpos(int origx, int spacing, int lane)
{
    return origx + (RECEPTACLE_SIZE  / 2) + (lane * RECEPTACLE_SIZE) + (lane * spacing);
}

int get_note_y(float from, float to, float mult, float receptacle_y)
{
    return (int)((((from - to) * 1000 * mult) + receptacle_y));
}

void draw_strumline(int x, int y, int pxspace, int count, bool* knowledge, std::vector<Note> notes, float c_time, float mult, Color inactive_col, Color active_col, Color note_col)
{
    for (int i = 0; i < count; i++)
    {
        Color col = inactive_col;
        if (knowledge[i])
        {
            col = active_col;
        }
        DrawCircle(get_strumline_xpos(x, pxspace, i), y, RECEPTACLE_SIZE/2, col);

        for (int n = 0; n < (int)notes.size(); n++)
        {
            DrawCircle(get_strumline_xpos(x, pxspace, notes[n].lane), get_note_y(c_time, notes[n].time, mult, y), RECEPTACLE_SIZE/2, note_col);
        }
    }
}