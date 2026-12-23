#pragma once

#include "types.h"
#include "main/code_020a9b4c.h"
#include "main/code_0200140c.h"
#include "main/code_0206a318.h"
#include "main/code_020655e0.h"
#include "main/code_0206b4ac.h"
#include "main/code_02003260G.h"
#include "main/code_02029284.h"
#include "main/code_020b7ac8.h"
#include "main/code_02000b88.h"
#include "main/code_020aee8c.h"

struct Unk020aef18D {
    Unk020aef18D() {}

    /* 00 */ Com **mUnk_00;
};

struct Unk020aef18G {
    /* 00 */ s8 mUnk_00;
};

class ComWait : public Com {
public:
    ComWait(s32 a, s32 b) : Com(a), mPenState(b) {}
    virtual s32 func_v0(u32 a, Vec3 *b);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 08 */ s32 mPenState;
};

class ComDebug : public Com {
public:
    ComDebug(s32 a, const char *const &b) : Com(a), mLabel(b) {}
    virtual s32 func_v0(u32 a, Vec3 *b);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 08 */ const char *mLabel;
};

class DemoPen : public ObjBase {
public:
    DemoPen();
    virtual ~DemoPen();

    /* 50 */ void *mStandDesc;
};

void InitDemoPenPoint(Vec3 *point);

struct DemoPenPoint : public Vec3 {
    DemoPenPoint() {
        InitDemoPenPoint(this);
    }
};

// Plays a demonstration of pen input: runs its commands in order and moves the pen.
class DemoPenScript {
public:
    inline DemoPenScript();
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 00 */ DemoPen mPen;
    /* 54 */ s32 mScriptFrames;
    /* 58 */ s32 mCommandFrames;
    /* 5c */ DemoPenPoint mPoint;
    /* 68 */ HSN::HeapExpBuf mHeap;
    /* a0 */ Unk020a9b4cA mCommands;
    /* ac */ Unk020aef18D mCurrentCommand;
};

class Unk020aef18E {
public:
    Unk020aef18E(void *a) {
        HeapView *l = (HeapView *) a;
        mSavedHeap = ExchangeWord(&gHeapMgr->mCurrentHeap, &l);
    }
    ~Unk020aef18E() {
        HeapView *k = mSavedHeap;
        ExchangeWord(&gHeapMgr->mCurrentHeap, &k);
    }

    /* 00 */ HeapView *mSavedHeap;
};

struct EffectOrbitSlot {
    EffectOrbitSlot() {
        mEffect.mUnk_00 = 0;
        mEffect.mUnk_04 = 0;
    }

    union {
        /* 00 */ Unk0206a318C mEffect;
        /* 00 */ Unk020655e0C mUnk_00_b;
    };
};

struct EffectOrbitCharacterHandle : public CharacterHandle {
    EffectOrbitCharacterHandle() {
        mCharacter = 0;
    }
};

// Effects that appear around a character one after another, circle it and close in on it.
struct Unk020af558A {
    Unk020af558A();
    ~Unk020af558A();

    /* 00 */ EffectOrbitSlot mSlots[20];
    /* a0 */ EffectOrbitCharacterHandle mCharacter;
    /* a8 */ HSN::FgmHandle mFgm;
    /* b8 */ u32 mOrbitFrames;
    /* bc */ s16 mCount;
    /* be */ u16 mAngleSpacing;
    /* c0 */ u32 mSpiralEndFrame;
};

struct Unk020aef18C {
    /* 00 */ DemoPenScript *mUnk_00;
};

void StartDemoPenScript(DemoPenScript *script, s32 demoId);
void UpdateDemoPenScript(DemoPenScript *script);
s32 ComputeLinearBlend(s32 startValue, s32 endValue, s32 ratio);
void StopEffectOrbit(Unk020af558A *orbit);
BOOL IsEffectOrbitPast60Frames(Unk020af558A *orbit);
BOOL IsEffectOrbitFinished(Unk020af558A *orbit);
void StartEffectOrbit(Unk020af558A *orbit, Unk02003260A *character, u32 count);
