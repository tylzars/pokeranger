#include "main/code_020aef18.h"
#include "main/code_020af4c8.h"
#include "main/code_020ad118.h"
#include "main/code_020ac3ac.h"
#include "main/code_020ab8ac.h"
#include "main/code_020a9470.h"
#include "main/code_020b20b0.h"
#include "main/code_020d93b4.h"
#include "main/code_0200140c.h"
#include "main/code_02001af4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a088.h"
#include "main/code_02029ee4.h"
#include "main/code_020b132c.h"
#include "main/code_0206fd84.h"
#include "main/code_02096248.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e858.h"
#include "main/code_0206e888.h"
#include "main/code_0206a390.h"
#include "main/code_020077e0.h"
#include "main/code_02040018.h"
#include "main/code_02007818.h"
#include "code_020d2b04.h"
#include "code_020d339c.h"
#include "code_020d3544.h"
#include "main/code_02047210.h"

static s32 gDemoPenDebugFrames;
static s32 gDemoPenScriptFrames;
static char gDemoPenStandDescName[] = "standObjDesc";
static char gDemoPenDatName[] = "demo/pen.dat";

#pragma thumb on

void StartEffectOrbit(Unk020af558A *orbit, Unk02003260A *character, u32 count) {
    u32 i;
    s32 spawnArg;
    Unk0206a318C effect;
    EffectEmitter *spawned;
    EffectOrbitSlot *slot;
    s32 viewCull;
    s32 alphaMax;
    s32 viewCullAgain;
    if (count > 20) {
        count = 20;
    }
    StopEffectOrbit(orbit);
    orbit->mCount = count;
    orbit->mAngleSpacing = 0x10000 / count;
    SetCharacterHandle(&orbit->mCharacter, character);
    i = 0;
    orbit->mOrbitFrames = i;
    orbit->mSpiralEndFrame = i;
    spawnArg = 0;
    viewCull = 0;
    alphaMax = 0;
    viewCullAgain = 0;
    for (; i < count; i++) {
        spawned = SpawnEffect(&GetCharacterHandleMap(&orbit->mCharacter)->mUnk_19b0, 0x132, NULL, NULL, NULL, NULL,
                              0xffff, spawnArg, spawnArg, 6);
        SetEffectHandle(&effect, spawned);
        slot = &orbit->mSlots[i];
        slot->mEffect = effect;
        SetEffectViewCull(&slot->mUnk_00_b, viewCull);
        SetEffectAlphaMax(&slot->mUnk_00_b, alphaMax);
        SetEffectViewCull(&slot->mUnk_00_b, viewCullAgain);
    }
}

BOOL IsEffectOrbitFinished(Unk020af558A *orbit) {
    s16 count = orbit->mCount;
    if (count == 0) {
        return TRUE;
    }
    if (orbit->mOrbitFrames >= orbit->mSpiralEndFrame + 100 + (count - 1) * 10) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsEffectOrbitPast60Frames(Unk020af558A *orbit) {
    if (IsEffectOrbitFinished(orbit)) {
        return TRUE;
    }
    if (orbit->mOrbitFrames >= 60) {
        return TRUE;
    }
    return FALSE;
}

void StopEffectOrbit(Unk020af558A *orbit) {
    u32 i;
    EffectOrbitSlot *slot;
    for (i = 0; i < 20; i++) {
        slot = &orbit->mSlots[i];
        if (IsEffectAlive(&slot->mUnk_00_b)) {
            StopEffect(&slot->mEffect);
        }
    }
}

template struct Unk020af21c<Com *>;

s32 ComputeLinearBlend(s32 startValue, s32 endValue, s32 ratio) {
    s32 delta = endValue - startValue;
    return startValue + MUL_FIXED12_ROUNDED(delta, ratio);
}

s32 ComWait::func_v0(u32 step, Vec3 *point) {
    point->z = mPenState;
    if (step >= mUnk_04) {
        return 1;
    }
    return 0;
}

s32 ComDebug::func_v0(u32 step, Vec3 *point) {
    gDemoPenDebugFrames = gDemoPenScriptFrames;
    return 1;
}

DemoPen::~DemoPen() {}

void UpdateDemoPenScript(DemoPenScript *script) {
    Unk020aef18D *current;
    Com **command;
    Com **end;
    InputMgr *inputMgr;
    s32 keys;
    s32 penDown;
    s32 posY;
    if (script->mCurrentCommand.mUnk_00 == script->mCommands.mUnk_00 + script->mCommands.mUnk_04) {
        return;
    }
    gDemoPenScriptFrames = script->mScriptFrames;
    current = &script->mCurrentCommand;
    for (;;) {
        command = script->mCurrentCommand.mUnk_00;
        if ((*command)->func_v0(script->mCommandFrames++, &script->mPoint) == 0) {
            break;
        }
        end = script->mCommands.mUnk_00 + script->mCommands.mUnk_04;
        current->mUnk_00++;
        if (script->mCurrentCommand.mUnk_00 == end) {
            return;
        }
        script->mCommandFrames = 0;
    }
    script->mScriptFrames++;
    keys = script->mPoint.z == DEMO_PEN_DOWN ? 0x4000 : 0;
    posY = script->mPoint.y;
    inputMgr = gInputMgr;
    inputMgr->mDemoPenInput[0] = script->mPoint.x;
    inputMgr->mDemoPenInput[1] = posY;
    inputMgr->mDemoPenInput[2] = keys;
    SetObjPosition(&script->mPen, gInputMgr->mUnk_54.mTouchX, gInputMgr->mUnk_54.mTouchY);
    penDown = (GetHeldKeys(&gInputMgr->mUnk_54) & 0x4000) != 0 ? 1 : 0;
    SetObjAnim(&script->mPen, penDown);
    SetObjParked(&script->mPen, script->mPoint.z == DEMO_PEN_HIDDEN ? 1 : 0);
}

static inline Unk020aef18D func_020aed20_inline(Unk020a9b4cA *a) {
    Unk020aef18D r;
    r.mUnk_00 = a->mUnk_00;
    return r;
}

static inline Unk020aef18D func_020aed14_inline(Unk020a9b4cA *a) {
    Unk020aef18D r;
    r.mUnk_00 = a->mUnk_00 + a->mUnk_04;
    return r;
}

static inline void func_020aef80_inline(Unk020aef18D a, Unk020aef18D b) {
    for (; a.mUnk_00 != b.mUnk_00; a.mUnk_00++) {
        ::operator delete(*a.mUnk_00);
    }
}

void StartDemoPenScript(DemoPenScript *script, s32 demoId) {
    u8 e[2];
    u32 i;
    __clear(&e[0], 1);
    func_020aef80_inline(func_020aed20_inline(&script->mCommands), func_020aed14_inline(&script->mCommands));
    i = script->mCommands.mUnk_04;
    __clear(&e[1], 1);
    script->mCommands.mUnk_04 = script->mCommands.mUnk_04 - i;
    Unk020aef18E heapScope(OFFSET_PTR(u8, script, 0x68));
    script->mCommandFrames = 0;
    script->mScriptFrames = script->mCommandFrames;
    script->mCurrentCommand.mUnk_00 = script->mCommands.mUnk_00;
    switch (demoId) {
        case 0:
            AddHayateDemo(&script->mPen, &script->mCommands);
            break;
        case 1:
            AddHeroineDemo(&script->mPen, &script->mCommands);
            break;
        case 10:
            AddDoctor20Demo(&script->mPen, &script->mCommands);
            break;
        case 11:
            AddDoctor48Demo(&script->mPen, &script->mCommands);
            break;
        case 21:
            AddTapDemo(&script->mPen, &script->mCommands);
            break;
        case 22:
            AddArcDemo(&script->mPen, &script->mCommands);
            break;
        case 23:
            AddHoldDemo(&script->mPen, &script->mCommands);
            break;
        case 24:
            AddTapAndLiftDemo(&script->mPen, &script->mCommands);
            break;
        case 25:
            AddGlideDemo(&script->mPen, &script->mCommands);
            break;
    }
}

DemoPen::DemoPen() : ObjBase(0, 0) {
    Vec3 v;
    LoadDataFile(gDemoPenDatName);
    mStandDesc = FindDesc(gDemoPenStandDescName);
    SetObjDesc(this, (s32) mStandDesc, 0, 1);
    SetVec(&v, 64, 64, 0x800);
    SetObjPositionVec(this, &v);
}

void InitDemoPenPoint(Vec3 *point) {
    point->x = 0;
    point->y = 0;
    point->z = 2;
}
