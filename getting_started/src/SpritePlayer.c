#include "Banks/SetAutoBank.h"
#include "Keys.h"
#include "Scroll.h"
#include "Sound.h"
#include "SpriteManager.h"
#include "ZGBMain.h"
#include <stdbool.h>

// Trying again to use the jump formula that uses V0, V, G, T and H
// but also using the implementation that Alca_tech taught me (even tho I did
// not get it 100%) and using the limiter for fall speed (thanks to Zeker)
#define GRAVITY 1
#define JUMP_INIT_VEL -4
#define JUMP_FORCE -1
#define JUMP_FRAMES 11
#define MAX_FALL_SPEED 1

#define WALK_SPEED 1
#define RUN_SPEED 2

#define DAMAGE_FRAMES 120

typedef struct
{
    INT8 vx; // horizontal velocity
    INT8 vy; // vertical velocity
    INT8 life;
    INT8 jump_force;
    UINT8 jump_frames;
    UINT8 damage_frames;
    bool on_ground;
    bool invencible;
} CUSTOM_DATA;

// How many sprites, Actual sprites
const UINT8 idle_player[] = {2, 0, 2};
const UINT8 walk_player[] = {2, 1, 2};
const UINT8 jump_player[] = {1, 3};
const UINT8 damange_player[] = {2, 4, 5};

void PlayerMovement(void)
{
    CUSTOM_DATA *player = (CUSTOM_DATA *)THIS->custom_data;

    UINT8 movement_scale = delta_time == 1 ? 2 : 1;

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
        break;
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

    if (!player->invencible)
    {
        if (player->vx != 0)
        {
            SetSpriteAnim(THIS, walk_player, 10);
        }
        else if (!player->on_ground)
        {

            SetSpriteAnim(THIS, jump_player, 1);
        }
        else
        {
            SetSpriteAnim(THIS, idle_player, 3);
        }
    }
    else
    {
        SetSpriteAnim(THIS, damange_player, 10);
    }

    TranslateSprite(THIS, player->vx * movement_scale, 0);
}

void UpdatePlayerDamage(void)
{
    CUSTOM_DATA *player = (CUSTOM_DATA *)THIS->custom_data;
    if (player->damage_frames > 0)
    {
        player->invencible = true;
        player->damage_frames--;
    }
    else
    {
        player->damage_frames = 0;
        player->invencible = false;
    }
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

    UpdatePlayerDamage();
    PlayerMovement();

    SPRITEMANAGER_ITERATE(i, spr)
    {
        if (spr->type == SpriteItemKey && CheckCollision(THIS, spr))
        {
            SetState(StateTwo);
        }

        if (spr->type == SpriteEnemySnail || spr->type == SpriteEnemySaw)
        {

            if (CheckCollision(THIS, spr) && !player->invencible)
            {
                PlayFx(CHANNEL_1, 18, 0x4f, 0xc7, 0xf3, 0x73, 0x86);
                player->damage_frames = DAMAGE_FRAMES;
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
