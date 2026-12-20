#include "main/code_020b7ce0.h"
#include "main/code_020b7b88.h"
#include "code_020bd20c.h"
#include "code_020bd28c.h"
#include "code_020bd298.h"
#include "code_020be510.h"
#include "code_020bf474.h"
#include "sound_system_main.h"
#include "main/code_02001184.h"
#include "code_020bdd10.h"
#include "main/code_020b7b9c.h"
#include "code_020be1a8.h"
#include "code_020bf404.h"

#pragma thumb on
#pragma optimization_level 0

Unk020f500c *func_020b7ee4(Unk020f500c *a, void *b, u32 c, ...) {
    a->mUnk_90 = 0;
    a->mUnk_9c = b;
    a->mUnk_a0 = c;
    a->mUnk_a4 = 127;
    data_020f500c = a;
    NNS_SndInit();
    a->mUnk_8c = NNS_SndHeapCreate(b, c);
    func_020bd28c(&a->mUnk_94[0]);
    func_020bd28c(&a->mUnk_94[1]);
    return a;
}

Unk020f500c *func_020b7ec8(Unk020f500c *a) {
    NNS_SndHeapClear(a->mUnk_8c);
    data_020f500c = 0;
    return a;
}

s32 func_020b7e90(Unk020f500c *a, s32 b, ...) {
    s32 r;
    func_020be3c4((Unk020f5a6c *) a, (const u8 *) b, a->mUnk_8c, 0);
    r = NNS_SndArcPlayerSetup(a->mUnk_8c) != 0;
    return r;
}

void func_020b7e74(Unk020f500c *a) {
    NNS_SndHeapClear(a->mUnk_8c);
    func_020be1a8((Unk020f5a6c *) a, a->mUnk_8c, 0);
}

// non-matching: size, frame: the branch pair after the compare of the result (beq to the next instruction, then b to
// the same) is missing; 6 bytes smaller
s32 func_020b7e40(Unk020f500c *a, s32 b, ...) {
    s32 r;
    func_020b7b88((s32) a);
    r = NNS_SndArcLoadGroup(b, a->mUnk_8c);
    if (r == 0) {
    }
    return r != 0;
}

// non-matching: size: the compare of the result with -1 and its bne to the next instruction are missing; 8 bytes
// smaller
s32 func_020b7e20(Unk020f500c *a) {
    s32 r = NNS_SndHeapSaveState(a->mUnk_8c);
    if (r == -1) {
    }
    return r;
}

void func_020b7dfc(Unk020f500c *a, s32 b) {
    if (b > 0) {
        NNS_SndHeapLoadState(a->mUnk_8c, b);
    } else {
        func_020b7e74(a);
    }
}

void func_020b7df0() {
    NNS_SndMain();
}

// non-matching: size, frame: the branch pair after the first compare of the stored result (beq to the next instruction,
// then b to the same) is missing, and the compare loads the stored result twice; 6 bytes smaller
s32 func_020b7d44(Unk020f500c *a, s32 b, s32 c, ...) {
    volatile s32 e;
    s32 r;
    func_020b7b88((s32) a);
    e = func_020bf43c(b, a->mUnk_8c);
    if (e == 0) {
    }
    if (e == 0) {
        return 0;
    }
    r = NNS_SndArcPlayerStartSeq(&a->mUnk_94[a->mUnk_90], b) != 0;
    if (r != 0 && c > 0) {
        NNS_SndPlayerMoveVolume(&a->mUnk_94[a->mUnk_90], 0, 0);
        NNS_SndPlayerMoveVolume(&a->mUnk_94[a->mUnk_90], a->mUnk_a4, c);
    } else {
        NNS_SndPlayerMoveVolume(&a->mUnk_94[a->mUnk_90], a->mUnk_a4, 0);
    }
    return r;
}

u32 func_020b7d1c(Unk020f500c *a, u32 b, ...) {
    func_020b7b88((s32) a);
    return NNS_SndPlayerStopSeq(&a->mUnk_94[a->mUnk_90], b);
}

s32 func_020b7cfc(Unk020f500c *a) {
    func_020b7b88((s32) a);
    return func_020b7c0c(a, &a->mUnk_94[a->mUnk_90]);
}

void func_020b7ce0(Unk020f500c *a, ...) {
    func_020b7b88(*(s32 *) &a);
    NNS_SndPlayerStopSeqAll(*(u32 *) (&a + 1));
}

#pragma optimization_level reset
