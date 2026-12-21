#include "main/code_0207acdc.h"
#include "main/code_0207932c.h"
#include "main/code_02078df0.h"
#include "main/code_020878ac.h"
#include "main/code_020901d4.h"
#include "main/code_0209026c.h"
#include "main/code_020b20e8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b45b8.h"
#include "main/code_02096610.h"
#include "main/code_02096524.h"
#include "main/code_020965c8.h"
#include "main/code_020b6714.h"
#include "main/code_0201cf50.h"
#include "main/code_0202b680.h"
#include "file_archive_access_7.h"
#include "main/code_0207890c.h"
#include "main/code_02079d88.h"
#include "main/code_02090c28.h"
#include "main/code_020701e4.h"
#include "main/code_0207208c.h"
#include "main/code_02097f74.h"
#include "main/code_020147d4.h"
#include "main/code_02090248.h"
#include "main/code_02003260.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline void func_0207acdc_inline(Unk02096248 *a, u8 *p, u32 o) {
    o = o << 5;
    o &= ~3;
    func_02096610(a, 19, 2, (u32 *) (p + o));
}

static inline Unk020f4fd0 *func_0207acdc_inline2() {
    FSFile f;
    u32 n;
    s32 s;
    const u8 *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = func_020b2118(12);
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (u8 *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if ((f.mStat & 0x10) != 0 ? 1 : 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

// non-matching: size, frame: ldrh from sp+124 plus str to [sp, #32] at +0x18c vs ldrh [r0, #10] at the use; the zero
// stores at +0x18: [sp, #80] vs [sp, #72]; copy destination add r2, sp, #124 vs #120; 4 bytes smaller
void MenuFile::func_0207acdc() {
    Unk020f4fd0 *g;
    u16 *p;
    u16 *o;
    s32 a;
    s32 b;
    s32 i;
    s32 t;
    u16 v1;
    u16 v;
    Unk0207e554C c;
    Unk0207e554B d;
    u16 *w;
    u32 q;
    w = (u16 *) func_020b20e8(200);
    a = 63;
    b = 0;
    for (i = 0; i < 7; i++) {
        func_0207acdc_inline(&mUnk_3f90, (u8 *) this + 0x1bd0, b);
        g = func_0207acdc_inline2();
        func_02096468(&mUnk_3f90, g->mUnk_00);
        if (((mUnk_81a0 + i) & 1) != 0) {
            func_02096608(&mUnk_3f90, 1, 2, 3);
        } else {
            func_02096608(&mUnk_3f90, 1, 2, 4);
        }
        mUnk_3f90.mUnk_00 &= ~2;
        v1 = mUnk_7fca[mUnk_81a0 + i];
        if (v1 != 0) {
            if (mUnk_8178 < 11) {
                Unk0207e554C c2 = mUnk_7150.mUnk_04[v1];
                c = c2;
                if (v1 != 0) {
                    t = func_02090248(func_020901d4(func_02090248(0, w, 0xd4007e, 0), w, v1, 3, 1, 0), w, 0xd40071, 0);
                    if (func_0207a018(v1) != 0 || func_02079fbc(v1) != 0) {
                        if (c.mUnk_02 == 213) {
                            p = func_02098000(data_020f474c, c.mUnk_02, mUnk_81ac);
                        } else {
                            p = func_02098000(data_020f474c, c.mUnk_02, 0);
                        }
                        func_0209026c(t, w, p, 1);
                    } else {
                        func_02090248(t, w, 0xd40070, 1);
                    }
                } else {
                    func_0209026c(0, w, data_020e8548, 1);
                }
            } else {
                d = mUnk_7150.mUnk_08[v1];
                if (v1 != 0) {
                    t = func_02090248(func_020901d4(0, w, v1, 2, 1, 0), w, 0xd40071, 0);
                    p = func_02097f74(data_020f474c, 1, data_020f4734->mUnk_04[d.mUnk_00].mUnk_04);
                    func_0209026c(t, w, p, 1);
                } else {
                    func_0209026c(0, w, data_020e8548, 1);
                }
            }
            o = w;
        } else {
            o = data_020e8548;
        }
        func_020965f8(&mUnk_3f90, 16, 0);
        func_020965e8(&mUnk_3f90, 0, 3);
        func_02096524(&mUnk_3f90);
        func_020965c8(&mUnk_3f90, o);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        v = mUnk_3f90.mUnk_08;
        q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_6fec));
        func_020b6674(data_020f5008, 64, (s32) mUnk_3f90.mUnk_04, (a << 5) + q, v);
        a += 38;
        b += 38;
    }
    func_020b20b0(w);
}
