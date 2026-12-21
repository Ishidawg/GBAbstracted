#include "Banks/SetAutoBank.h"
#include "SpriteManager.h"
#include "ZGBMain.h"

// How many sprites, Actual sprites
// {0, 1}
const UINT8 walk_enemy_floor[] = {2, 0, 1};

typedef struct
{
    INT8 vx;
} CUSTOM_DATA;

void START()
{
    // "Transform the value of This.custom_data to *CUSTOM_DATA"
    // ptr data = This.custom_data (CUSTOM_DATA*)
    CUSTOM_DATA *data = (CUSTOM_DATA *)THIS->custom_data;
    data->vx = -1;
}

void UPDATE()
{
    CUSTOM_DATA *data = (CUSTOM_DATA *)THIS->custom_data;

    if (TranslateSprite(THIS, data->vx << delta_time, 0))
    {
        data->vx = -data->vx;

        THIS->mirror = data->vx == 1 ? V_MIRROR : NO_MIRROR;
    }

    SetSpriteAnim(THIS, walk_enemy_floor, 6);
}

void DESTROY() {}
