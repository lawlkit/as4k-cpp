
#include "raylib.h"
#include <vector>
#include "as4k_globals.hpp"
#include "states.hpp"
#include "embedded_assets/trololo_aud.h"
#include "embedded_assets/trololo_img.h"


class TrollState : public State {
private:
    void fuck_me()
    {
        printf("dude");
    }

public:
Texture2D trollface;

void _ready()
{
    Wave trollwav;
    trollwav.data = TROLOLO_DATA;
    trollwav.frameCount = TROLOLO_FRAME_COUNT;
    trollwav.sampleRate = TROLOLO_SAMPLE_RATE;
    trollwav.sampleSize = TROLOLO_SAMPLE_SIZE;
    trollwav.channels = TROLOLO_CHANNELS;

    Image trollimg;
    trollimg.data = TROLOLO_IMG_DATA;
    trollimg.width = TROLOLO_IMG_WIDTH;
    trollimg.height = TROLOLO_IMG_HEIGHT;
    trollimg.format = TROLOLO_IMG_FORMAT;
    trollimg.mipmaps = 1;
    
    Sound trollsnd = LoadSoundFromWave(trollwav);
    PlaySound(trollsnd);

    trollface = LoadTextureFromImage(trollimg);
    ready = true;
}

void _update()
{
    printf("IF YOU SEE THIS SOMETHINGS FUCKED UP.\n");
}

void _draw()
{
    BeginDrawing();
    ClearBackground(BLACK);
    DrawText(trololo_message.c_str(), 32, 16, 24, RED);\
    DrawTexture(trollface, 576, 296, WHITE);
    EndDrawing();
}

void _process()
{
    if (!ready)
    {
        _ready();
    }
    _draw();
}
};