#ifndef ZGBMAIN_H
#define ZGBMAIN_H

#define STATES                                                                                     \
    _STATE(StateGame)                                                                              \
    _STATE(StateTwo)                                                                               \
    STATE_DEF_END

#define SPRITES                                                                                    \
    _SPRITE_DMG(SpritePlayer, player)                                                              \
    _SPRITE_DMG(SpriteEnemySaw, enemy_saw)                                                         \
    _SPRITE_DMG(SpriteEnemySnail, enemy_snail)                                                     \
    _SPRITE_DMG(SpriteEnemyStalactite, enemy_stalactite)                                           \
    _SPRITE_DMG(SpriteItemKey, item_key)                                                           \
    SPRITE_DEF_END

#include "ZGBMain_Init.h"

#endif
