#include "Banks/SetAutoBank.h"
#include "SpriteManager.h"
#include "ZGBMain.h"

// How many sprites, Actual sprites
// {0, 1}
const UINT8 walk_enemy_floor[] = {3, 0, 1, 2};

typedef struct
{
    INT8 vx;
} CUSTOM_DATA;

void START()
{
    // "Transform the value of This.custom_data to *CUSTOM_DATA"
    // ptr data = This.custom_data (CUSTOM_DATA*)
    CUSTOM_DATA *data = (CUSTOM_DATA *)THIS->custom_data;
    data->vx = 2;
}

void UPDATE()
{
    CUSTOM_DATA *data = (CUSTOM_DATA *)THIS->custom_data;

    if (TranslateSprite(THIS, data->vx << delta_time, 0))
    {
        data->vx = -data->vx;
    }

    SetSpriteAnim(THIS, walk_enemy_floor, 10);
}

void DESTROY() {}
