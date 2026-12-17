#include "Banks/SetAutoBank.h"
#include "Keys.h"
#include "Scroll.h"
#include "Sound.h"
#include "SpriteManager.h"
#include "ZGBMain.h"
#include <stdbool.h>

#define GRAVITY 1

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
UINT8 jumping_frames = 0;
UINT8 horizontal_speed = 0;
INT8 jumping_velocity = 0;

// delta_time will be 0 if the frame rate is about 60fps, otherwise 1
void PlayerMovement() {
  CUSTOM_DATA *player = (CUSTOM_DATA *)THIS->custom_data;

  // JUMPING
  if (KEY_TICKED(J_A) && player->on_ground) {
    jumping_frames = 12;
    jumping_velocity = -16;
    player->on_ground = false;
  }

  if (jumping_frames > 0) {
    if (jumping_velocity < -1) {
      jumping_velocity += 1;
    }
    jumping_frames--;
  } else {
    jumping_velocity = 0;
  }

  // Each unit velocity is 0,5px, that why I'm dividing it
  player->vy = GRAVITY + jumping_velocity / 2;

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
    }
  }

  if (KEY_PRESSED(J_B)) {
    horizontal_speed = 2;
  } else {
    horizontal_speed = 1;
  }

  if (KEY_PRESSED(J_LEFT)) {
    player->vx = -1 * horizontal_speed;
  } else if (KEY_PRESSED(J_RIGHT)) {
    player->vx = 1 * horizontal_speed;
  } else {
    player->vx = 0;
  }

  if (keys == 0 || KEY_PRESSED(J_DOWN) || KEY_PRESSED(J_UP)) {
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
