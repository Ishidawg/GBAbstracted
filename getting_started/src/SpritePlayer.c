#include "Banks/SetAutoBank.h"
#include "Keys.h"
#include "Scroll.h"
#include "Sound.h"
#include "SpriteManager.h"
#include "ZGBMain.h"
#include <stdbool.h>
#include <stdio.h>

// #define GRAVITY(height, time) ((2 * height) / (time * time))
// #define INITIAL_V(height, time) ((2 * height) / time)

#define GRAVITY 1
#define JUMP_HEIGHT -10

typedef struct {
  INT8 vx; // horizontal velocity
  INT8 vy; // vertical velocity
  INT8 life;
  bool on_ground;
} CUSTOM_DATA;

// How many sprites, Actual sprites
// {0, 1}
const UINT8 idle_player[] = {1, 0};
const UINT8 walk_player[] = {2, 1, 2};

UINT8 vertical_collision = 0;
UINT8 ground_collision = 0;

// INT8 gravity = GRAVITY(10, 2);
// INT8 initial_v = INITIAL_V(10, 2); // NEED TO BE NEGATIVE

// delta_time will be 0 if the frame rate is about 60fps, otherwise 1
void PlayerMovement() {
  CUSTOM_DATA *player = (CUSTOM_DATA *)THIS->custom_data;

  if (KEY_TICKED(J_A) && player->on_ground) {
    // printf("vy: %d\n", player->vy);
    // printf("ground: %d\n", player->on_ground);
    player->vy = JUMP_HEIGHT;
    player->on_ground = false;
  }

  // If in the air and and if it's velocity is negative
  if (!player->on_ground) {
    player->vy += GRAVITY;
  }

  vertical_collision = TranslateSprite(THIS, 0, player->vy << delta_time);

  // Collide y-axis with an plataform above player (-1)
  if (vertical_collision) {
    if (player->vy > 0) {
      player->on_ground = true;
    } else {
      player->on_ground = false;
    }

    player->vy = 0;
  } else {
    player->on_ground = false;
  }

  if (player->vy >= 0 && !player->on_ground) {
    ground_collision = TranslateSprite(THIS, 0, 1);

    if (ground_collision) {
      player->on_ground = true;
      player->vy = 0;
    } else {
      TranslateSprite(THIS, 0, -1);
    }
  }

  // if (player->vy < 0) {
  //   player->vy = 0;
  // } else if (player->vy > 0) {
  //   player->vy = 0;
  //   player->on_ground = false;
  // }

  // player->vy += gravity << delta_time;
  // THIS->y += player->vy << delta_time;

  // if (player->vy < MAX_FALL_SPEED) {
  //   player->vy += GRAVITY;
  // }
  // if (TranslateSprite(THIS, 0, player->vy << delta_time)) {
  //   on_ground = player->vy > 0;
  //   player->vy = 0;
  // } else {
  //   on_ground = false;
  // }

  // if (TranslateSprite(THIS, 0, player->vy << delta_time)) {
  //   player->on_ground = true;
  // }
  //

  if (KEY_PRESSED(J_LEFT)) {
    player->vx = -1;
  } else if (KEY_PRESSED(J_RIGHT)) {
    player->vx = 1;
  } else {
    player->vx = 0;
  }

  // printf("vy: %d - ground: %d\n", player->vy, player->on_ground);

  if (keys == 0 || KEY_PRESSED(J_DOWN)) {
    player->vx = 0;
    SetSpriteAnim(THIS, idle_player, 10);
  } else {
    SetSpriteAnim(THIS, walk_player, 10);
  }

  TranslateSprite(THIS, player->vx << delta_time, 0);
}

void START() {
  CUSTOM_DATA *player = (CUSTOM_DATA *)THIS->custom_data;
  *player = (CUSTOM_DATA){0};
  player->life = 3;
}

// TODO: understand 1 : 2
void UpdateHudLife() {
  CUSTOM_DATA *player = (CUSTOM_DATA *)THIS->custom_data;
  for (UINT8 i = 0; i < 3; i++) {
    UPDATE_HUD_TILE(16 + i, 0, i < player->life ? 1 : 2);
  }
}

void UPDATE() {
  CUSTOM_DATA *player = (CUSTOM_DATA *)THIS->custom_data;
  UINT8 i;
  Sprite *spr;

  PlayerMovement();

  SPRITEMANAGER_ITERATE(i, spr) {
    if (spr->type == SpriteEnemyHorizontal ||
        spr->type == SpriteEnemyVertical) {
      if (CheckCollision(THIS, spr)) {
        PlayFx(CHANNEL_1, 18, 0x4f, 0xc7, 0xf3, 0x73, 0x86);

        SpriteManagerRemove(i);
        player->life -= 1;
        UpdateHudLife();
        if (!player->life) {
          SetState(StateGame);
        }
      }
    }
  }
}

void DESTROY() {}
