#include "main/code_02045bc0.h"
#include "main/code_02019288.h"
#include "main/code_02001000.h"
#include "main/code_02019000.h"
#include "main/code_02045000.h"
#include "main/code_02046000.h"
#include "main/unk_020dd000.h"
#include "main/code_020194b0.h"
#include "main/code_020147d4.h"
#include "main/code_02046e3c.h"

enum Unk02045bc0A { Unk02045bc0A_0, Unk02045bc0A_1 };

#pragma thumb off

// non-matching: frame, pool, regs, order: the add at +0x54 from r2 vs ldr of data_020f18ac and data_020f1878 before it;
// the loop counter in r6 vs r5; ldr r2, [r3, #20] at +0x108 vs ldr r3, [r1, #132]; the flag f in r4 vs fp;
// 240 words differ (first +0x54)
void UnkStruct_02045bc0::func_02045bc0(s32 a) {
    u32 r8;
    s32 v1;
    u32 r7;
    u32 r6;
    s32 i;
    Unk020346f0D v;
    Unk020346f0D w;
    Unk02001af4 *o;
    u8 *p;
    for (i = 0; i < data_020f18ac->mUnk_56e2; i++) {
        if (a == (data_020f18ac->mUnk_56e6 + 1)[i]) {
            goto found;
        }
    }
    i = 1;
found:
    if (i < 1) {
        r8 = func_02001af4(&data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]]) & 0x4000;
        r7 = func_02001af0(&data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]]) & 0x4000;
        r6 = func_02001af8(&data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]]) & 0x4000;
        o = &data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]];
        v = o->mUnk_14;
        u32 f = func_02046518(this, a) == 0;
        v1 = a * 0x8c;
        if (mUnk_08[a].mUnk_02 == 0) {
            if (f) {
                mUnk_08[a].mUnk_02 = 1;
                *(u32 *) ((u8 *) this + 0x90 + v1) = r6;
            }
        } else if (*(u32 *) ((u8 *) this + 0x90 + v1) != 0) {
            *(u32 *) ((u8 *) this + 0x90 + v1) = 0;
        } else if (r8 == 0 && r6 == 0 && r7 == 0) {
            mUnk_08[a].mUnk_02 = 0;
        }
        if (mUnk_08[a].mUnk_02 != 0) {
            r8 = 0;
            r6 = r8;
            r7 = *(u32 *) ((u8 *) this + 0x90 + v1);
        } else if (f) {
            r8 = 0;
            r7 = r8;
            r6 = r8;
        }
        p = &mUnk_08[a].mUnk_00;
        if (*p != 0) {
            o = &data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]];
            u32 t = func_02001af8(o);
            if (t & func_02001ba4(o)) {
                r6 |= 0x4000;
            } else {
                o = &data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]];
                if (func_02001af0(o) & func_02001ba4(o)) {
                    *p = 0;
                    r7 |= 0x4000;
                }
            }
            v.mUnk_00 = ((Unk02045bc0B *) ((u8 *) this + v1))->mUnk_88;
            v.mUnk_04 = ((Unk02045bc0B *) ((u8 *) this + v1))->mUnk_8c;
            func_020460e4(this, a, &v, r8, r6, r7, 0, 0);
        } else if (func_02045a9c(this, a, 4)) {
            if ((r8 | r7 | r6) & 0x4000) {
                func_020460e4(this, a, &v, r8, r6, r7, 0, 0);
            } else if (func_02001a04(&data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]])) {
                if (func_020193c8(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[i], 12)) {
                    if (func_020465b4(this, i)) {
                        func_020460e4(this, a, &v, r8 | 0x4000, r6, r7, 1, 0);
                    }
                }
            } else {
                o = &data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]];
                u32 t = func_02001af4(o);
                if ((t & func_02001ba4(o)) && f == 0) {
                    s32 k;
                    Unk02045bc0A z0 = Unk02045bc0A_0;
                    Unk02045bc0A z1 = Unk02045bc0A_1;
                    for (k = 0; k < 5; k++) {
                        if (func_02046638(i, &w, data_020dd96c[k])) {
                            r8 |= 0x4000;
                            if (func_020460e4(this, a, &w, r8, r6, r7, z0, z1)) {
                                *p = 1;
                                ((Unk02045bc0B *) ((u8 *) this + v1))->mUnk_88 = w.mUnk_00;
                                ((Unk02045bc0B *) ((u8 *) this + v1))->mUnk_8c = w.mUnk_04;
                            }
                            break;
                        }
                    }
                }
            }
        } else {
            func_020460e4(this, a, &v, 0, 0,
                          func_02001af0(&data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]]) & 0x4000, 0, 0);
        }
    }
    vfunc_10(a);
}
