#include "Banks/SetAutoBank.h"
#include "Keys.h"
#include "Scroll.h"
#include "Sound.h"
#include "SpriteManager.h"
#include "ZGBMain.h"
#include <stdbool.h>
#include <stdlib.h>

// Trying again to use the jump formula that uses V0, V, G, T and H
// but also using the implementation that Alca_tech taught me (even tho I did
// not get it 100%) and using the limiter for fall speed (thanks to Zeker)
#define GRAVITY 1
#define JUMP_INIT_VEL -4
#define JUMP_FORCE -1
#define JUMP_FRAMES 10
#define MAX_FALL_SPEED 2

#define WALK_SPEED 1
#define RUN_SPEED 2

typedef struct
{
    INT8 vx; // horizontal velocity
    INT8 vy; // vertical velocity
    INT8 life;
    INT8 jump_force;
    UINT8 jump_frames;
    bool on_ground;
} CUSTOM_DATA;

// How many sprites, Actual sprites
const UINT8 idle_player[] = {1, 0};
const UINT8 walk_player[] = {2, 1, 2};

void PlayerMovement(void)
{
    CUSTOM_DATA *player = (CUSTOM_DATA *)THIS->custom_data;

    UINT8 movement_scale = 1;
    if (delta_time == 1)
    {
        movement_scale = 2;
    }

    UINT8 collision;
    UINT8 ground_collision;
    INT8 x_speed;

    // Jumping mechanic
    if (KEY_TICKED(J_A) && player->on_ground)
    {
        player->vy = JUMP_INIT_VEL;
        player->jump_force = JUMP_FORCE;
        player->jump_frames = JUMP_FRAMES;
        player->on_ground = false;
    }

    if (player->jump_frames > 0 && KEY_PRESSED(J_A))
    {
        player->vy += player->jump_force;
        player->jump_frames--;
    }
    else
    {
        player->jump_frames = 0;
    }

    if (player->vy < MAX_FALL_SPEED)
    {
        player->vy += GRAVITY;
    }

    if (player->vy > MAX_FALL_SPEED)
    {
        player->vy = MAX_FALL_SPEED;
    }

    collision = TranslateSprite(THIS, 0, player->vy * movement_scale);

    // Collide y-axis with an plataform above player (-1)
    switch (collision)
    {
    case 1:
    {
        if (player->vy > 0)
            player->on_ground = true;
        player->vy = 0;
        break;
    }
    case 2:
    case 26:
    {
        SetState(StateGame);
    }
    default:
        player->on_ground = false;
        break;
    }

    if (player->vy >= 0 && !player->on_ground)
    {
        ground_collision = TranslateSprite(THIS, 0, 1);

        if (ground_collision)
        {
            player->on_ground = true;
            player->vy = 0;
        }
    }

    x_speed = KEY_PRESSED(J_B) ? RUN_SPEED : WALK_SPEED;

    if (KEY_PRESSED(J_LEFT))
    {
        player->vx = -x_speed;
        THIS->mirror = V_MIRROR;
    }
    else if (KEY_PRESSED(J_RIGHT))
    {
        player->vx = x_speed;
        THIS->mirror = NO_MIRROR;
    }
    else
    {
        player->vx = 0;
    }

    if (player->vx != 0)
    {
        SetSpriteAnim(THIS, walk_player, 10);
    }
    else
    {
        SetSpriteAnim(THIS, idle_player, 10);
    }

    TranslateSprite(THIS, player->vx << delta_time, 0);
}

void START()
{
    CUSTOM_DATA *player = (CUSTOM_DATA *)THIS->custom_data;
    *player = (CUSTOM_DATA){0};
    player->life = 3;
}

// TODO: understand 1 : 2
void UpdateHudLife(void)
{
    CUSTOM_DATA *player = (CUSTOM_DATA *)THIS->custom_data;
    for (UINT8 i = 0; i < 3; i++)
    {
        UPDATE_HUD_TILE(16 + i, 0, i < player->life ? 1 : 2);
    }
}

void UPDATE()
{
    CUSTOM_DATA *player = (CUSTOM_DATA *)THIS->custom_data;
    UINT8 i;
    Sprite *spr;

    PlayerMovement();

    SPRITEMANAGER_ITERATE(i, spr)
    {
        if (spr->type == SpriteItemKey && CheckCollision(THIS, spr))
        {
            SetState(StateGame);
        }

        if (spr->type == SpriteEnemySnail || spr->type == SpriteEnemySaw)
        {

            if (CheckCollision(THIS, spr))
            {
                PlayFx(CHANNEL_1, 18, 0x4f, 0xc7, 0xf3, 0x73, 0x86);

                SpriteManagerRemove(i);
                player->life -= 1;
                UpdateHudLife();
                if (!player->life)
                {
                    SetState(StateGame);
                }
            }
        }
    }
}

void DESTROY() {}
