#pragma once

#include "types.h"
#include "main/code_02003260.h"
#include "main/code_020b132c.h"

struct HitArea;
struct ObjDescEntry;

// Motion numbers of the player.
#define PLAYER_MOTION_STAND 1
#define PLAYER_MOTION_WALK 3
#define PLAYER_MOTION_RUN 4
#define PLAYER_MOTION_DAMAGE 5
#define PLAYER_MOTION_FALL 6
#define PLAYER_MOTION_FLY 7
#define PLAYER_MOTION_LADDER 8
#define PLAYER_MOTION_LANDING 11
#define PLAYER_MOTION_RIDE_WALK 15
#define PLAYER_MOTION_SLEEP 17
#define PLAYER_MOTION_POSE 18
#define PLAYER_MOTION_CATCH 22
#define PLAYER_MOTION_HOVER 23
class UnkStruct_B {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual s32 vfunc_3();
    virtual Vec3 *vfunc_4();

    /* 0x04 */ u8 mKindBits;
    /* 0x05 */ u8 mTargetMask;
    /* 0x06 */ u8 mHitKind;
    /* 0x07 */ u8 mUnk_07[0x2d];
    /* 0x34 */ Player *mOwner;
};
