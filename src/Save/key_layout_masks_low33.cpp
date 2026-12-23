#include "Save/save_file_mgr_and_key_masks.h"
#include "Save/save_store.h"
#include "types.h"
#include "Menu/menu_screens.h"
#include "File/compressible_file.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Mode/game.h"
#include "Input/input_mgr_and_random_player_id.h"

#define SAVE_OPEN_CLOSED 0
#define SAVE_OPEN_NEEDS_FORMAT 1
#define SAVE_OPEN_READY 2
#define SAVE_REQUEST_NONE 4
#define SAVE_REQUEST_NAMED 3

#pragma thumb on

u32 GetTouchSubstituteKeyMask(InputState *a) {
    if (gGameData->mKeyLayout == 1) {
        return KEY_A;
    }
    return 0;
}

s32 GetTouchOrKeyMask(InputState *a) {
    if (gGameData->mKeyLayout == 1) {
        return (KEY_A | KEY_TOUCH);
    }
    return KEY_TOUCH;
}

s32 GetUpKeyMask(InputState *a) {
    if (gGameData->mKeyLayout == 1) {
        return KEY_UP;
    }
    return KEY_X;
}

s32 GetDownKeyMask(InputState *a) {
    if (gGameData->mKeyLayout == 1) {
        return KEY_DOWN;
    }
    return KEY_B;
}

s32 GetLeftKeyMask(InputState *a) {
    if (gGameData->mKeyLayout == 1) {
        return KEY_LEFT;
    }
    return KEY_Y;
}

s32 GetRightKeyMask(InputState *a) {
    if (gGameData->mKeyLayout == 1) {
        return KEY_RIGHT;
    }
    return KEY_A;
}

u32 GetBit3KeyMask(InputState *a) {
    return KEY_START;
}

s32 GetCyanOutlineKeyMask(InputState *state) {
    if (gGameData->mKeyLayout == 1) {
        return (KEY_X | KEY_Y);
    }
    return (KEY_RIGHT | KEY_UP);
}

#pragma thumb off
