#include "main/code_0200e164.h"
#include "main/code_0200f410.h"
#include "main/code_0200d250.h"

#pragma thumb off

static inline Vec3 GetPushHeadingVector(UnkStruct_02007bc4 *character) {
    s32 heading = character->vfunc_138();
    s32 sine;
    if (heading >= 0) {
        sine = gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        sine = -gSinCosTable[(((-heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    Vec3 direction;
    direction.x = -sine;
    direction.y = 0;
    if (heading < 0) {
        heading = -heading;
    }
    direction.z = -gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    return direction;
}

s32 UnkStruct_02007bc4::func_0200e164(s32 state) {
    s32 accepted = 0;
    switch (state) {
        case 1:
            EnterRestState();
            accepted = 1;
            break;
        case 2:
            EnterState2();
            accepted = 1;
            break;
        case 41:
        case 42: {
            Vec3 position = *vfunc_130();
            SetupJumpDown();
            if (state == 41) {
                EnterState41();
            } else if (state == 42) {
                EnterState42();
            }
            mUnk_384 = position.x;
            mUnk_388 = position.y;
            mUnk_38c = position.z;
            position.y = 0;
            mUnk_724 = position.x;
            mUnk_728 = position.y;
            mUnk_72c = position.z;
            accepted = 1;
            break;
        }
        case 43:
        case 44:
        case 45: {
            Vec3 position = *vfunc_130();
            SetupFall();
            SetCharacterHeading(this, 0x3244);
            if (state == 43) {
                EnterState43();
            } else if (state == 44) {
                EnterState44();
            } else if (state == 45) {
                EnterState45();
            }
            mUnk_384 = position.x;
            mUnk_388 = position.y;
            mUnk_38c = position.z;
            position.y = 0;
            mUnk_724 = position.x;
            mUnk_728 = position.y;
            mUnk_72c = position.z;
            accepted = 1;
            break;
        }
        case 46: {
            Vec3 push;
            push = GetPushHeadingVector(this);
            ScaleVec(&push, -((mUnk_62c->mUnk_a8 << 12) / 100));
            push.y = (mUnk_62c->mUnk_aa << 9) / 60;
            EnterDamageState(&push, (mUnk_62c->mUnk_ac << 9) / 3600);
            mUnk_610 = 0;
            accepted = 1;
            break;
        }
        case 49: {
            Vec3 push;
            push = GetPushHeadingVector(this);
            ScaleVec(&push, -((mUnk_62c->mUnk_9c << 12) / 100));
            push.y = (mUnk_62c->mUnk_9e << 9) / 60;
            EnterState49(&push);
            mUnk_610 = 0;
            accepted = 1;
            break;
        }
        case 48: {
            Vec3 push;
            push = GetPushHeadingVector(this);
            ScaleVec(&push, -((mUnk_62c->mUnk_90 << 12) / 100));
            push.y = (mUnk_62c->mUnk_92 << 9) / 60;
            EnterState48(&push);
            mUnk_610 = 0;
            accepted = 1;
            break;
        }
        case 50: {
            Vec3 push;
            push = GetPushHeadingVector(this);
            ScaleVec(&push, -409);
            push.y = 0x300;
            EnterState50(&push);
            mUnk_610 = 0;
            accepted = 1;
            break;
        }
        case 52:
            EnterState52();
            accepted = 1;
            break;
        case 53:
            EnterState53();
            accepted = 1;
            break;
        case 54:
            EnterState54();
            accepted = 1;
            break;
        case 55:
            EnterState55();
            accepted = 1;
            break;
        case 56:
            EnterState56();
            accepted = 1;
            break;
        case 57:
            EnterState57();
            accepted = 1;
            break;
        case 58:
            EnterState58();
            accepted = 1;
            break;
        case 61:
            EnterState61(this, 0, 0);
            accepted = 1;
            break;
        case 60:
            EnterState60(this, vfunc_130(), 0, 0, 0);
            accepted = 1;
            break;
        case 59:
            EnterState59();
            accepted = 1;
            break;
        case 62:
            if (mUnk_5f0 != 13) {
                EnterState62();
            }
            accepted = 1;
            break;
        case 9:
            EnterState9();
            accepted = 1;
            break;
        case 10:
            EnterState10();
            accepted = 1;
            break;
        case 27:
            EnterState27();
            accepted = 1;
            break;
        case 28:
            EnterState28();
            accepted = 1;
            break;
        case 29:
            EnterState29();
            accepted = 1;
            break;
    }
    return accepted;
}
