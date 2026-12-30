#include "as4k_globals.hpp"
#include "raylib.h"
#include <vector>
#include "song_data.hpp"
#pragma once

// TODO: scrap extra key stuff
// literally nothing supports it BUT this
// kind of silly

const int RECEPTACLE_SIZE = 96;
const int STRUM_BUMP = 8;

const Color CIRCLE_COL[4] = {PALETTE[GamePalette::NOTE0], PALETTE[GamePalette::NOTE1], PALETTE[GamePalette::NOTE2], PALETTE[GamePalette::NOTE3]};

int last_hit_lane = 0;

int y_offsets[4] = {0, 0, 0, 0};
Color circle_colors[4] = {GRAY, GRAY, GRAY, GRAY};
bool last_hit_successful[4] = {false, false, false, false};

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

void bump_lane_y(int lane, bool success)
{
    y_offsets[lane] = STRUM_BUMP;
    last_hit_successful[lane] = success;

    if (success)
    {
        last_hit_lane = lane;
    }
}

void draw_strumline(int x, int y, int pxspace, int count, std::vector<Note> notes, float c_time, float mult, bool dynamic_sidebars)
{

    Color sidebar_col = dynamic_sidebars ? CIRCLE_COL[last_hit_lane] : PALETTE[GamePalette::MAIN_ACCENT];

    DrawRectangle(x - 8, 0, get_strumline_xlength(pxspace, count) + 16, 720, PALETTE[GamePalette::BACK]);
    
    // draw sidebars
    DrawRectangleGradientH(x - 8, 0, 8, 720, sidebar_col, PALETTE[GamePalette::TRANSPARENCY_BLACK]);
    DrawRectangleGradientH(x + get_strumline_xlength(pxspace, count), 0, 8, 720, PALETTE[GamePalette::TRANSPARENCY_BLACK], sidebar_col);
    DrawRectangleGradientH(x - 24, 0, 16, 720, PALETTE[GamePalette::TRANSPARENCY_BLACK], sidebar_col);
    DrawRectangleGradientH(x + get_strumline_xlength(pxspace, count) + 8, 0, 16, 720, sidebar_col, PALETTE[GamePalette::TRANSPARENCY_BLACK]);

    for (int i = 0; i < count; i++)
    {
        if (y_offsets[i] > 0)
        {
                y_offsets[i]--;
                if (last_hit_successful[i])
                {
                    circle_colors[i] = ColorLerp(CIRCLE_COL[i], PALETTE[GamePalette::INACTIVE], (float)y_offsets[i] / (float)STRUM_BUMP);
                }
        }
        else
        {
                circle_colors[i] = PALETTE[GamePalette::INACTIVE];
        }

        // draw circles
        DrawCircle(get_strumline_xpos(x, pxspace, i), y + y_offsets[i], RECEPTACLE_SIZE/2, circle_colors[i]);

        // draw notes
        for (int n = 0; n < (int)notes.size(); n++)
        {
            DrawCircle(get_strumline_xpos(x, pxspace, notes[n].lane), get_note_y(c_time, notes[n].time, mult, y), RECEPTACLE_SIZE/2, CIRCLE_COL[notes[n].lane]);
        }
    }
}