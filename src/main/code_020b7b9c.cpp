#include "main/code_020b7b9c.h"
#include "main/code_020b7b88.h"
#include "code_020bd20c.h"
#include "code_020bd298.h"
#include "code_020bf474.h"
#include "main/code_02001184.h"
#include "code_020bd17c.h"
#include "code_020bf404.h"

#pragma thumb on
#pragma optimization_level 0

static inline s32 func_020b7c0c_inline(NNSSndSeqPlayer **b) {
    if (*b != 0) {
        return 1;
    }
    return 0;
}

s32 func_020b7c44(Unk020f500c *a, NNSSndSeqPlayer **b, u32 c, u32 d, ...) {
    s32 e;
    func_020b7b88((s32) a);
    if (func_020b7c0c_inline(b) != 0) {
        func_020b7c28(a, b, 0);
    }
    e = func_020bf404(c, a->mUnk_8c);
    if (e == 0) {
        return 0;
    }
    return NNS_SndArcPlayerStartSeqArc(b, c, d) != 0;
}

void func_020b7c28(Unk020f500c *a, NNSSndSeqPlayer **b, u32 c, ...) {
    func_020b7b88((s32) a);
    NNS_SndPlayerStopSeq(b, c);
}

s32 func_020b7c0c(Unk020f500c *a, NNSSndSeqPlayer **b) {
    return func_020b7c0c_inline(b) != 0;
}

void func_020b7bf0(Unk020f500c *a, NNSSndSeqPlayer **b, s32 c, ...) {
    func_020b7b88((s32) a);
    NNS_SndPlayerSetVolume(b, c);
}

void func_020b7bcc(Unk020f500c *a, NNSSndSeqPlayer **b, s32 c, ...) {
    func_020b7b88((s32) a);
    func_020bd1ac(b, 0xffff, c);
}

void func_020b7b9c(Unk020f500c *a, NNSSndSeqPlayer **b, s32 c, ...) {
    func_020b7b88((s32) a);
    if (c >= -128 && c <= 127) {
        func_020bd17c(b, 0xffff, c);
    }
}
