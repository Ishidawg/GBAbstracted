#ifndef ZGBMAIN_H
#define ZGBMAIN_H

#define STATES                                                                                     \
    _STATE(StateGame)                                                                              \
    STATE_DEF_END

#define SPRITES                                                                                    \
    _SPRITE_DMG(SpritePlayer, player)                                                              \
    _SPRITE_DMG(SpriteEnemyVertical, enemy_vertical)                                               \
    _SPRITE_DMG(SpriteEnemyHorizontal, enemy_horizontal)                                           \
    SPRITE_DEF_END

#include "ZGBMain_Init.h"

#endif
