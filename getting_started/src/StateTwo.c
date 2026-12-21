#include "Banks/SetAutoBank.h"
#include "Print.h"
#include "Scroll.h"
#include "SpriteManager.h"
#include "ZGBMain.h"

IMPORT_TILES(font);
IMPORT_MAP(map_two);

UINT8 collision_tiles_world_two[] = {1, 0};

void START()
{
    scroll_target = SpriteManagerAdd(SpritePlayer, 32, 110);
    InitScroll(BANK(map_two), &map_two, collision_tiles_world_two, 0);
    INIT_FONT(font, PRINT_BKG);
    PRINT(100, 100, "NO MAP 2");
}

void UPDATE() {}
