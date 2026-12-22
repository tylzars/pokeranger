#include "main/code_02045748.h"
#include "main/code_02005400.h"
#include "main/code_02006e80.h"
#include "main/code_020070c8.h"
#include "main/code_0200783c.h"
#include "main/code_02007960.h"
#include "main/code_020079b0.h"
#include "main/code_020138e8.h"
#include "main/code_02045960.h"
#include "main/code_02045984.h"
#include "main/code_020459a4.h"
#include "main/code_020459c4.h"
#include "main/code_020b132c.h"
#include "main/code_020dab14.h"
#include "main/code_0200a0d8.h"

#pragma thumb on

// non-matching: frame, pool, regs, order: sub sp #44 vs #60; lsls r0, r4, #4 then adds r7, r5, r0 at +0x9e vs lsls
// r7, r4, #4; stack words sp+16, sp+20 vs sp+16 .. sp+24 holding the loop values; 66 words differ (first +0x0)
Unk02045748 *func_02045748(Unk02045748 *a, UnkStruct_020346f0 *b, int c) {
    u32 i;
    u32 j;
    u32 z = 0;
    s32 v0 = 0;
    s32 v1 = -1;
    s32 v2 = 0;
    Vec3 v;
    a->mUnk_04 = b;
    a->mUnk_50 = 0;
    a->mUnk_52 = 0;
    a->mUnk_64 = 0;
    a->mUnk_65 = 0;
    a->mUnk_66 = 0;
    a->mUnk_67 = 1;
    a->mUnk_68 = 0;
    __cxa_vec_ctor((u8 *) a->mUnk_214, 10, 40, (void (*)(void *)) func_02045960, (void (*)(void *)) func_020138e8);
    if (c == 0) {
        c = b->vfunc_4();
    }
    a->mUnk_00 = (Unk02045748D *) func_02045984(c);
    a->mUnk_65 = a->mUnk_00->mUnk_02;
    a->mUnk_65 |= 0x40;
    if (a->mUnk_00 == 0) {
        a->mUnk_65 &= ~1;
        return a;
    }
    a->mUnk_65 |= 0x10;
    for (i = 0; i < 2; i++) {
        for (j = z; j < 4; j++) {
            a->mUnk_30[i][j] = func_02005400(b, func_020459c4(i, j));
        }
    }
    func_020b1468(&v, 0x10000, 0x10000, 0x1000);
    for (i = 0; i < a->mUnk_00->mUnk_00; i++) {
        s32 o;
        s32 m;
        u32 n;
        u32 k;
        a->mUnk_08[i] = func_02006e80((Unk02006e80 *) data_020f1888);
        a->mUnk_08[i]->mUnk_70 = v.x;
        a->mUnk_08[i]->mUnk_74 = v.y;
        a->mUnk_08[i]->mUnk_78 = v.z;
        o = i * 12;
        m = i * 40;
        func_020079b0((Unk020079b0 *) ((Unk02045748B *) ((u8 *) a->mUnk_214 + m)));
        a->mUnk_214[i].mUnk_00 = a->mUnk_08[i];
        a->mUnk_214[i].mUnk_04 = &a->mUnk_30[a->mUnk_66][*(u16 *) ((u8 *) a->mUnk_00->mUnk_08 + o)];
        a->mUnk_214[i].mUnk_00->mUnk_70 = ((Unk02045748C *) ((u8 *) a->mUnk_00->mUnk_08 + o))->mUnk_08;
        a->mUnk_214[i].mUnk_00->mUnk_74 = ((Unk02045748C *) ((u8 *) a->mUnk_00->mUnk_08 + o))->mUnk_08;
        a->mUnk_214[i].mUnk_00->mUnk_78 = 0x1000;
        if (a->mUnk_214[i].mUnk_00 != 0 && *a->mUnk_214[i].mUnk_04 != 0) {
            func_020070c8(a->mUnk_214[i].mUnk_00, (Unk02007048B *) *a->mUnk_214[i].mUnk_04);
            a->mUnk_214[i].mUnk_0a = v0;
            a->mUnk_214[i].mUnk_10 = v1;
            a->mUnk_214[i].mUnk_0e = v0;
            a->mUnk_214[i].mUnk_18 = v0;
            func_02007960((Unk02007960 *) ((Unk02045748B *) ((u8 *) a->mUnk_214 + m)));
        }
        n = func_020459a4();
        func_02007960((Unk02007960 *) ((Unk02045748B *) ((u8 *) a->mUnk_214 + m)));
        for (k = v2; k < n; k++) {
            func_0200783c((Unk0200783c *) ((Unk02045748B *) ((u8 *) a->mUnk_214 + m)));
        }
    }
    for (i = 0; i < 32; i++) {
        a->mUnk_6c[i] = 0;
    }
    {
        Vec3 *p = b->vfunc_76();
        a->mUnk_54.x = p->x;
        a->mUnk_54.y = p->y;
        a->mUnk_54.z = p->z;
    }
    return a;
}
