#include "Banks/SetAutoBank.h"
#include "Sound.h"
#include "SpriteManager.h"
#include "ZGBMain.h"

// How many sprites, Actual sprites
// {0, 1}
// const UINT8 walk_enemy[] = {4, 0, 1, 2, 3};
const UINT8 walk_enemy[] = {2, 0, 2};

typedef struct
{
    INT8 vy;
} CUSTOM_DATA;

void START()
{
    // "Transform the value of This.custom_data to *CUSTOM_DATA"
    // ptr data = This.custom_data (CUSTOM_DATA*)
    CUSTOM_DATA *data = (CUSTOM_DATA *)THIS->custom_data;
    data->vy = 1;
}

void UPDATE()
{
    CUSTOM_DATA *data = (CUSTOM_DATA *)THIS->custom_data;

    if (TranslateSprite(THIS, 0, data->vy << delta_time))
    {
        data->vy = -data->vy;
        // PlayFx(CHANNEL_4, 4, 0x0c, 0x41, 0x30, 0xc0);
    }

    SetSpriteAnim(THIS, walk_enemy, 10);
}

void DESTROY() {}
