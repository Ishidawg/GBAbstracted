#include "Banks/SetAutoBank.h"
#include "SpriteManager.h"
#include "ZGBMain.h"

// How many sprites, Actual sprites
// {0, 1}
const UINT8 key_item[] = {4, 0, 1, 2, 3};

void START() {}

void UPDATE() { SetSpriteAnim(THIS, key_item, 6); }

void DESTROY() {}
