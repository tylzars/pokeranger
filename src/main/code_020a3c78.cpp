#include "main/code_020a3c78.h"
#include "main/code_0201f150.h"
#include "main/code_020148d4.h"
#include "main/code_020346f0.h"
#include "main/code_0201c21c.h"
#include "main/code_02003260.h"
#include "main/code_02053f40.h"
#include "main/code_0209b054.h"
#include "main/code_02047210.h"
#include "main/code_02065784.h"
#include "main/code_0201f8d4.h"
#include "main/code_0206fd84.h"
#include "main/code_02002e00.h"
#include "main/code_02002e90.h"
#include "main/code_0200405c.h"
#include "main/code_020d93b4.h"
#include "types.h"
#include "main/code_0209b0fc.h"
#include "main/code_02040018.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_020029a8.h"

#pragma thumb on

enum Unk020a3c78B { Unk020a3c78B_0 };

struct ScreenPixel {
    s32 x;
    s32 y;
};

static inline s32 SetFlagIfOnScreen(ScreenPixel pixel, s32 &flag) {
    if (pixel.x >= 0 && pixel.x < 0x100 && pixel.y >= 0 && pixel.y < 192) {
        flag = 1;
    }
    return flag;
}

static inline ScreenPixel MakeScreenPixel(Unk020a3c78B y, s32 x) {
    ScreenPixel pixel;
    pixel.x = x + 128;
    pixel.y = (s32) y + 96;
    return pixel;
}

// Walks the character to the point two units behind its heading
s32 ScriptThread::ScriptWalkCharacterBack(s32) {
    Unk02003260A *character = func_02003758(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != 0) {
        s32 heading = character->vfunc_138() + 0x3244;
        Vec3 direction;
        __clear(&direction, 12);
        s32 sine;
        if (heading >= 0) {
            sine = gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            sine = -gSinCosTable[(((-heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        direction.x = -sine;
        if (heading < 0) {
            heading = -heading;
        }
        direction.z = -gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        Vec3 goal = *character->vfunc_130();
        goal.x = goal.x + (s32) (((s64) direction.x * 0x2000 + 0x800) >> 12);
        goal.z = goal.z + (s32) (((s64) direction.z * 0x2000 + 0x800) >> 12);
        SetWalkControl(gCharacterMgr, character, &goal);
        character->mUnk_418 = character->mUnk_418 | 2;
    }
    return 3;
}

// Walks the character two units ahead along its heading
s32 ScriptThread::ScriptWalkCharacterAhead(s32) {
    Unk02003260A *character = func_02003758(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != 0) {
        s32 heading = character->vfunc_138();
        Vec3 direction;
        __clear(&direction, 12);
        s32 sine;
        if (heading >= 0) {
            sine = gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            sine = -gSinCosTable[(((-heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        direction.x = -sine;
        if (heading < 0) {
            heading = -heading;
        }
        direction.z = -gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        Vec3 goal = *character->vfunc_130();
        goal.x = goal.x + (s32) (((s64) direction.x * 0x2000 + 0x800) >> 12);
        goal.z = goal.z + (s32) (((s64) direction.z * 0x2000 + 0x800) >> 12);
        SetWalkControl(gCharacterMgr, character, &goal);
        character->mUnk_418 = character->mUnk_418 | 2;
    }
    return 3;
}

// The script stays on this command until the control is done
s32 ScriptThread::ScriptWaitCharacterControl(s32) {
    Unk02003260A *character = func_02003758(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != 0) {
        if (character->vfunc_b0() == 0) {
            return 1;
        }
    }
    return 3;
}

s32 ScriptThread::ScriptSetCharacterControlWait(s32) {
    Unk02003260A *character = func_02003758(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != 0) {
        func_02002e00(gCharacterMgr, character);
    }
    return 3;
}

s32 ScriptThread::ScriptHideCharacter(s32) {
    Unk02003260A *character = func_02003758(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != 0) {
        character->mUnk_418 = character->mUnk_418 | 0x200000;
        func_02004150((Character *) character, 1);
    }
    return 3;
}

s32 ScriptThread::ScriptShowCharacter(s32) {
    Unk02003260A *character = func_02003758(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != 0) {
        character->mUnk_418 = character->mUnk_418 & 0xffdfffff;
        func_02004150((Character *) character, 0);
    }
    return 3;
}

s32 ScriptThread::ScriptIsCharacterHidden(s32) {
    Unk02003260A *character = func_02003758(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != 0) {
        if (character->vfunc_08() == 3 || character->vfunc_08() == 4) {
            s32 isHidden = character->vfunc_d4();
            mUnk_34[++mStackTop] = isHidden;
        } else {
            s32 isHidden = (character->mUnk_418 & 0xe000) != 0 ? 1 : 0;
            mUnk_34[++mStackTop] = isHidden;
        }
    } else {
        mUnk_34[++mStackTop] = 0;
    }
    return 3;
}

// Pushes 1 when the character is not hidden and its position is inside the screen
s32 ScriptThread::ScriptIsCharacterOnScreen(s32) {
    s32 characterId = mUnk_34[mStackTop--];
    s32 isOnScreen = 0;
    Unk02003260A *character = func_02003758(gCharacterMgr, characterId);
    if (character != 0 && (character->mUnk_418 & 0xe000) == 0) {
        Map *map = character->mUnk_2f8;
        Vec3 *position = character->vfunc_130();
        SetFlagIfOnScreen(MakeScreenPixel((Unk020a3c78B) (((position->z - map->mUnk_1a10.z - map->mUnk_19ec.z) >> 9) -
                                                          ((position->y - map->mUnk_1a10.y - map->mUnk_19ec.y) >> 9)),
                                          ((position->x - map->mUnk_1a10.x - map->mUnk_19ec.x) >> 9)),
                          isOnScreen);
    }
    mUnk_34[++mStackTop] = isOnScreen;
    return 3;
}
