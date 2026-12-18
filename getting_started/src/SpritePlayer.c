#include "Banks/SetAutoBank.h"
#include "Keys.h"
#include "Scroll.h"
#include "Sound.h"
#include "SpriteManager.h"
#include "ZGBMain.h"
#include <stdbool.h>

// Trying again to use the jump formula that uses V0, V, G, T and H
// but also using the implementation that Alca_tech tech me (even tho I did not
// get it 100%) and using the limiter for fall speed (thanks to Zeker)
#define GRAVITY 1
#define JUMP_INIT_VEL -4
#define JUMP_FORCE -1
#define JUMP_FRAMES 8
#define MAX_FALL_SPEED 2

#define WALK_SPEED 1
#define RUN_SPEED 2

typedef struct {
  INT8 vx; // horizontal velocity
  INT8 vy; // vertical velocity
  INT8 life;
  INT8 jump_force;
  UINT8 jump_frames;
  bool on_ground;
} CUSTOM_DATA;

// typedef struct {
//   UINT8 ground_collision;
//   UINT8 y_collision;
//   UINT8 jump_frames;
//   UINT8 x_speed;
//   INT8 jump_velocity;
// } PLAYER_MOVEMENT;

// PLAYER_MOVEMENT player->= {0}

// How many sprites, Actual sprites
const UINT8 idle_player[] = {1, 0};
const UINT8 walk_player[] = {2, 1, 2};

void PlayerMovement() {
  CUSTOM_DATA *player = (CUSTOM_DATA *)THIS->custom_data;

  UINT8 movement_scale = 1;
  if (delta_time == 1) {
    movement_scale = 2;
  }

  UINT8 collision;
  UINT8 ground_collision;
  INT8 x_speed;

  if (KEY_TICKED(J_A) && player->on_ground) {
    // player->jump_frames = 4;
    // player->jump_velocity = -16;
    player->vy = JUMP_INIT_VEL;
    player->jump_force = JUMP_FORCE;
    player->jump_frames = JUMP_FRAMES;
    player->on_ground = false;
  }

  // handles jumping smoothness
  // if (player->jump_frames > 0) {
  //   if (player->jump_velocity < -1) {
  //     player->jump_velocity += 1;
  //   }
  //   player->jump_frames--;
  // } else {
  //   player->jump_velocity = 0;
  // }

  // Each unit velocity is 0,5px, that why I'm dividing it
  // player->vy = GRAVITY + player->jump_velocity / 2;
  // player->vy += GRAVITY;
  //
  if (player->jump_frames > 0 && KEY_PRESSED(J_A)) {
    player->vy += player->jump_force;
    player->jump_frames--;
  } else {
    player->jump_frames = 0;
  }

  // player->vy += GRAVITY;
  if (player->vy < MAX_FALL_SPEED) {
    player->vy += GRAVITY;
  }

  if (player->vy > MAX_FALL_SPEED) {
    player->vy = MAX_FALL_SPEED;
  }

  // player->y_collision = TranslateSprite(THIS, 0, player->vy << delta_time);
  collision = TranslateSprite(THIS, 0, player->vy * movement_scale);

  // Collide y-axis with an plataform above player (-1)
  if (collision) {
    if (player->vy > 0) {
      player->on_ground = true;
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
  // if (player->vy >= 0 && !player->on_ground) {
  //   player->ground_collision = TranslateSprite(THIS, 0, 1);
  //
  //   if (player->ground_collision) {
  //     player->on_ground = true;
  //     player->vy = 0;
  //   }
  // }

  // if (KEY_PRESSED(J_B)) {
  //   player->x_speed = 2;
  // } else {
  //   player->x_speed = 1;
  // }
  x_speed = KEY_PRESSED(J_B) ? RUN_SPEED : WALK_SPEED;

  if (KEY_PRESSED(J_LEFT)) {
    // player->vx = -1 * player->x_speed;
    player->vx = -x_speed;
  } else if (KEY_PRESSED(J_RIGHT)) {
    // player->vx = 1 * player->x_speed;
    player->vx = x_speed;
  } else {
    player->vx = 0;
  }

  if (player->vx != 0) {
    SetSpriteAnim(THIS, walk_player, 10);
  } else {
    SetSpriteAnim(THIS, idle_player, 10);
  }
  // if (keys == 0 || KEY_PRESSED(J_DOWN) || KEY_PRESSED(J_UP)) {
  //   SetSpriteAnim(THIS, idle_player, 10);
  // } else {
  //   SetSpriteAnim(THIS, walk_player, 10);
  // }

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
