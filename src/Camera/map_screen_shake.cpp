#include "Camera/map_screen_shake.h"
#include "Camera/screen_shake_step_and_calls.h"
#include "Menu/hp_gauge.h"
#include "Camera/map_camera_class.h"
#include "Math/vector_arithmetic.h"
#include "Math/vector_resize.h"
#include "Math/random_below.h"
#include "Character/character_mgr.h"
#include "Map/map_base_and_mgr_parts.h"
#include "fixed_vector_operations.h"
#include "Menu/menu_screens.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Camera/shake_pattern_start.h"

// Codes for the x of a shake step: the pattern ends, or starts over
#define SHAKE_STEP_RESTART 0x9999
#define SHAKE_STEP_END 0x8000

static const ShakeStep gShakePattern1Steps[19] = {{0, 0},
                                                  {0, -1},
                                                  {0, 2},
                                                  {0, 1},
                                                  {0, 0},
                                                  {0, 1},
                                                  {0, 0},
                                                  {0, 1},
                                                  {0, -1},
                                                  {0, -2},
                                                  {0, 1},
                                                  {0, 0},
                                                  {0, 0},
                                                  {0, -1},
                                                  {0, 2},
                                                  {0, 1},
                                                  {0, 0},
                                                  {0, 0},
                                                  {-SHAKE_STEP_END, -SHAKE_STEP_END}};
static const ShakeStep gShakePattern2Steps[34] = {{0, 0},  {-1, -1},
                                                  {0, 3},  {0, 2},
                                                  {0, 0},  {3, 0},
                                                  {0, 0},  {1, 1},
                                                  {0, -3}, {0, -2},
                                                  {0, 1},  {-3, 0},
                                                  {0, 0},  {-1, -1},
                                                  {0, 3},  {0, 2},
                                                  {-1, 0}, {3, 0},
                                                  {0, 0},  {1, 1},
                                                  {0, -3}, {0, 2},
                                                  {-1, 0}, {3, 0},
                                                  {0, 0},  {1, 1},
                                                  {0, -3}, {0, -2},
                                                  {0, -1}, {-3, 0},
                                                  {0, 0},  {0, 0},
                                                  {0, 0},  {-SHAKE_STEP_END, -SHAKE_STEP_END}};
static const ShakeStep gShakePattern3Steps[37] = {{0, -2},
                                                  {0, -2},
                                                  {-4, 2},
                                                  {-3, 0},
                                                  {1, 0},
                                                  {2, 6},
                                                  {-6, 3},
                                                  {0, 2},
                                                  {-2, 0},
                                                  {-3, 1},
                                                  {-1, 1},
                                                  {-6, -4},
                                                  {-1, -1},
                                                  {-2, -1},
                                                  {-4, 2},
                                                  {-3, -1},
                                                  {-1, 0},
                                                  {0, 6},
                                                  {-5, -1},
                                                  {1, 2},
                                                  {2, 0},
                                                  {-2, 1},
                                                  {-1, 1},
                                                  {0, -6},
                                                  {0, 4},
                                                  {3, 1},
                                                  {-2, -2},
                                                  {2, 0},
                                                  {-2, 0},
                                                  {-4, 2},
                                                  {0, -4},
                                                  {0, -1},
                                                  {-2, -2},
                                                  {0, 0},
                                                  {0, 0},
                                                  {0, 0},
                                                  {-SHAKE_STEP_END, -SHAKE_STEP_END}};
static const ShakeStep gShakePattern4Steps[40] = {
    {0, 0},  {0, -4},  {-5, 4},  {4, -4},  {0, 0},  {3, 7},   {-1, 1}, {0, 4},
    {-3, 2}, {-6, 6},  {-2, 1},  {-7, -5}, {0, 2},  {-4, -2}, {-5, 4}, {6, -2},
    {-1, 1}, {0, 7},   {-2, 0},  {1, 3},   {5, 0},  {-7, -2}, {-2, 1}, {0, -5},
    {-4, 2}, {-3, -1}, {-3, -1}, {1, 6},   {-1, 1}, {6, -4},  {4, 0},  {3, -2},
    {-4, 0}, {-2, -2}, {0, 1},   {2, -1},  {0, 0},  {0, 0},   {0, 0},  {-SHAKE_STEP_END, -SHAKE_STEP_END}};
static const ShakeStep *gShakePatternTable[10] = {
    0, gShakePattern1Steps, gShakePattern2Steps, gShakePattern3Steps, gShakePattern4Steps,
    0, gShakePattern1Steps, gShakePattern2Steps, gShakePattern3Steps, gShakePattern4Steps,
};

MapScreenShake::MapScreenShake() {
    mDriveOffset.z = 0;
    mDriveOffset.y = mDriveOffset.z;
    mDriveOffset.x = mDriveOffset.y;
    mDriveVelocity.z = 0;
    mDriveVelocity.y = mDriveVelocity.z;
    mDriveVelocity.x = mDriveVelocity.y;
    ResetScreenShake(this);
}

void ResetScreenShake(MapScreenShake *shake) {
    shake->mRandomShakeEnabled = 0;
    shake->mRandomShakeTimer = 0;
    shake->mRandomExtent = 0;
    shake->mExtentPerFrame = 0;
    shake->mRandomOffset.z = 0;
    shake->mRandomOffset.y = shake->mRandomOffset.z;
    shake->mRandomOffset.x = shake->mRandomOffset.y;
    shake->mPrevRandomOffset.x = shake->mRandomOffset.x;
    shake->mPrevRandomOffset.y = shake->mRandomOffset.y;
    shake->mPrevRandomOffset.z = shake->mRandomOffset.z;
    shake->mPatternId = 0;
    shake->mPatternOffsetX = 0;
    shake->mPatternOffsetZ = 0;
    shake->mPatternIndex = 0;
    shake->mDriveOffset.z = 0;
    shake->mDriveOffset.y = shake->mDriveOffset.z;
    shake->mDriveOffset.x = shake->mDriveOffset.y;
    shake->mDriveVelocity.z = 0;
    shake->mDriveVelocity.y = shake->mDriveVelocity.z;
    shake->mDriveVelocity.x = shake->mDriveVelocity.y;
    shake->mUnk_004c = 0;
    shake->mDriveFrames = 0;
    shake->mDriveEnabled = 0;
}

// Moves the map camera's offset each frame for shaking, shake patterns and drive pushes.
void UpdateScreenShake(MapScreenShake *shake) {
    Vec3 patternOffset;
    Vec3 noPatternOffset;
    Vec3 pull;
    MapCamera *view;
    shake->mPrevRandomOffset.x = shake->mRandomOffset.x;
    shake->mPrevRandomOffset.y = shake->mRandomOffset.y;
    shake->mPrevRandomOffset.z = shake->mRandomOffset.z;
    if (shake->mRandomShakeEnabled != 0) {
        if (shake->mRandomShakeTimer != 0) {
            shake->mRandomShakeTimer = shake->mRandomShakeTimer - 1;
            if (shake->mRandomShakeTimer == 0) {
                shake->mRandomShakeEnabled = 0;
            }
        }
        {
            s32 jitter;
            // The sideways jitter alternates sides.
            if (shake->mRandomOffset.x > 0) {
                s32 halfExtent = shake->mRandomExtent / 2;
                s32 roll = RandomBelow(&gMapMgr->mRandom, 0x1000);
                jitter = MUL_FIXED12_ROUNDED(-roll, halfExtent);
            } else {
                s32 halfExtent = shake->mRandomExtent / 2;
                s32 roll = RandomBelow(&gMapMgr->mRandom, 0x1000);
                jitter = MUL_FIXED12_ROUNDED(roll, halfExtent);
            }
            shake->mRandomOffset.x = jitter;
        }
        {
            s32 extent = shake->mRandomExtent;
            s32 roll = RandomBelow(&gMapMgr->mRandom, 0x1000);
            shake->mRandomOffset.y = MUL_FIXED12_ROUNDED(roll, extent) - shake->mRandomExtent / 2;
        }
        {
            s32 extent = shake->mRandomExtent;
            s32 roll = RandomBelow(&gMapMgr->mRandom, 0x1000);
            shake->mRandomOffset.z = MUL_FIXED12_ROUNDED(roll, extent) - shake->mRandomExtent / 2;
        }
        shake->mRandomExtent = shake->mRandomExtent + shake->mExtentPerFrame;
        if (shake->mRandomExtent < 0) {
            shake->mRandomExtent = 0;
        }
    } else {
        shake->mRandomOffset.z = 0;
        shake->mRandomOffset.y = shake->mRandomOffset.z;
        shake->mRandomOffset.x = shake->mRandomOffset.y;
        shake->mRandomExtent = 0;
    }
    Vec3 *offset = &shake->mRandomOffset;
    view = gMapMgr->mMainCamera;
    if (view != NULL) {
        view->mOffset.x = offset->x;
        view->mOffset.y = offset->y;
        view->mOffset.z = offset->z;
    }
    // A pattern plays a list of offsets, ending or looping at its markers.
    if (shake->mPatternId != 0) {
        const ShakeStep *steps = gShakePatternTable[shake->mPatternId];
        u16 step = steps[shake->mPatternIndex].mX;
        if (step == SHAKE_STEP_END && shake->mLoopPattern != 0) {
            step = SHAKE_STEP_RESTART;
        }
        switch (step) {
            case SHAKE_STEP_END:
                shake->mPatternId = 0;
                shake->mPatternOffsetX = 0;
                shake->mPatternOffsetZ = 0;
                shake->mPatternIndex = 0;
                break;
            case SHAKE_STEP_RESTART:
                shake->mPatternIndex = 0;
            default:
                shake->mPatternOffsetX = steps[shake->mPatternIndex].mX;
                shake->mPatternOffsetZ = steps[shake->mPatternIndex].mZ;
                shake->mPatternIndex = shake->mPatternIndex + 1;
                break;
        }
        SetVec(&patternOffset, shake->mPatternOffsetX << 9, 0, shake->mPatternOffsetZ << 9);
        AddToVec(&patternOffset, shake->mDriveOffset);
        view = gMapMgr->mMainCamera;
        if (view != NULL) {
            view->mOffset.x = patternOffset.x;
            view->mOffset.y = patternOffset.y;
            view->mOffset.z = patternOffset.z;
        }
        if (gMenuMgr != NULL) {
            SetHpGaugeShakeOffset(&gMenuMgr->mHpGauge, &patternOffset);
        }
    } else {
        SetVec(&noPatternOffset, 0, 0, 0);
        AddToVec(&noPatternOffset, shake->mDriveOffset);
        view = gMapMgr->mMainCamera;
        if (view != NULL) {
            view->mOffset.x = noPatternOffset.x;
            view->mOffset.y = noPatternOffset.y;
            view->mOffset.z = noPatternOffset.z;
        }
        if (gMenuMgr != NULL) {
            ClearHpGaugeShakeOffset(&gMenuMgr->mHpGauge);
        }
    }
    // A drive push springs back towards the centre and weakens over time.
    if (shake->mDriveEnabled != 0) {
        s32 keepScale;
        s32 offsetLength;
        s32 pushLength;
        if (shake->mDriveFrames < 0x1ff) {
            shake->mDriveFrames = shake->mDriveFrames + 1;
        }
        keepScale = (0x200 - shake->mDriveFrames) * 8;
        ScaleVec(&shake->mDriveOffset, keepScale);
        ScaleVec(&shake->mDriveVelocity, keepScale);
        offsetLength = VEC_Mag(&shake->mDriveOffset);
        pushLength = VEC_Mag(&shake->mDriveVelocity);
        if (offsetLength <= 0x1000 && pushLength <= 0x1000) {
            shake->mDriveVelocity.z = 0;
            shake->mDriveVelocity.x = shake->mDriveVelocity.z;
            shake->mDriveOffset.z = 0;
            shake->mDriveOffset.x = shake->mDriveOffset.z;
        } else {
            AddToVec(&shake->mDriveOffset, shake->mDriveVelocity);
            SetVec(&pull, -shake->mDriveOffset.x, 0, -shake->mDriveOffset.z);
            ResizeVec(&pull, 0x1000);
            AddToVec(&shake->mDriveVelocity, pull);
        }
    }
}

// Starts a shake pattern unless a higher one is running; 0 stops, 5 to 8 repeat.
void StartShakePattern(ScreenShake *shake, s32 patternId) {
    if (patternId > 8) {
        return;
    }
    if (patternId == 0) {
        shake->mPatternId = 0;
        shake->mPatternOffsetX = 0;
        shake->mPatternOffsetZ = 0;
        shake->mPatternIndex = 0;
        return;
    }
    if (shake->mPatternId != 0 && shake->mPatternId > patternId) {
        return;
    }
    if ((u32) (patternId - 5) <= 3) {
        shake->mLoopPattern = 1;
    } else {
        shake->mLoopPattern = 0;
    }
    shake->mPatternId = patternId;
    shake->mPatternOffsetX = 0;
    shake->mPatternOffsetZ = 0;
    shake->mPatternIndex = 0;
}

void StartShakePattern2(ScreenShake *shake) {
    StartShakePattern(shake, 2);
}

void StartShakePattern3(MapScreenShake *shake) {
    StartShakePattern(shake, 3);
}
