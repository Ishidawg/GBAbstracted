#include "Banks/SetAutoBank.h"

#include "Music.h"
#include "Scroll.h"
#include "SpriteManager.h"
#include "ZGBMain.h"

DECLARE_MUSIC(music);
IMPORT_MAP(map);
IMPORT_MAP(hud);

UINT8 collision_tiles[] = {26, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11,
                           10, 9,  8,  7,  6,  5,  4,  3,  2,  1,  0};

void START()
{
    scroll_target = SpriteManagerAdd(SpritePlayer, 32, 110);
    InitScroll(BANK(map), &map, collision_tiles, 0);
    PlayMusic(music, 1);

    INIT_HUD(hud);
}

void UPDATE() {}
