#include "main/code_02086e50.h"
#include "main/code_020147d4.h"
#include "main/code_02097f74.h"
#include "main/code_02090248.h"
#include "main/code_02096610.h"
#include "main/code_02096524.h"
#include "main/code_020965c8.h"
#include "main/code_0202b680.h"
#include "main/code_0201cf50.h"
#include "main/code_02074ad4.h"
#include "main/code_02020470.h"
#include "main/code_020b6714.h"
#include "main/code_0208e8bc.h"
#include "main/code_02078df0.h"
#include "main/code_020b46d8.h"
#include "main/code_0208ea0c.h"
#include "main/code_0208ea70.h"
#include "main/code_0208e6f4.h"
#include "main/code_0201a654.h"
#include "main/code_0207208c.h"
#include "main/code_0208ddd4.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_0208eb20.h"
#include "main/code_020b44a0.h"
#include "code_020c4954.h"

static inline s32 func_02086e50_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

// non-matching: regs: in the third index expression (the word at +0x60) the subtraction result is in r2 and the loaded
// word in r3 (r3 and r2 swapped, first at +0x124); 8 words differ
void UnkStruct_020873ec::func_v29() {
    u16 *a;
    u16 *f;
    u16 *b;
    u16 *c;
    u16 *d;
    u16 *e;
    Unk020f18b4 *w;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *h;
    UnkStruct_020e89dc *j;
    s32 i;
    s32 k;
    s32 m;
    u32 *q;
    Unk02096248B *r;
    FSFile s;
    u32 n;
    if (mUnk_54d0 == 0x1000) {
        return;
    }
    a = (u16 *) func_020b20e8(200);
    b = (u16 *) func_020b20e8(0x40);
    c = (u16 *) func_020b20e8(0x28);
    d = (u16 *) func_020b20e8(0x28);
    e = (u16 *) func_020b20e8(0x200);
    if (mUnk_54d0 >= 0x1039 && mUnk_54d0 < 0x1040) {
        func_020872ec(b, func_02015408(data_020f18ac, mUnk_54d0));
        func_020872ec(c, func_02097f74(data_020f474c, 5, func_02015348(data_020f18ac, mUnk_54d0)));
        func_020872ec(d, func_02015380(data_020f18ac, mUnk_54d0));
        func_020872ec(e, func_020153c4(data_020f18ac, mUnk_54d0));
        func_02090248(0, a, 0xd40003, 1);
        f = a;
    } else {
        w = data_020f18b4;
        k = mUnk_54d0 - 0x1000;
        if (k < 0) {
            k = 0;
        }
        func_020872ec(b, func_02097f74(data_020f474c, 7, *OFFSET_PTR(u32, OFFSET_PTR(u8, w->mUnk_144, k * 100), 0x50)));
        w = data_020f18b4;
        k = mUnk_54d0 - 0x1000;
        if (k < 0) {
            k = 0;
        }
        func_020872ec(c, func_02097f74(data_020f474c, 5, *OFFSET_PTR(u32, OFFSET_PTR(u8, w->mUnk_144, k * 100), 0x58)));
        w = data_020f18b4;
        i = mUnk_54d0;
        k = i - 0x1000;
        m = k;
        if (k < 0) {
            m = 0;
        }
        if (*OFFSET_PTR(u32, OFFSET_PTR(u8, w->mUnk_144, m * 100), 0x60) != 0) {
            if (k < 0) {
                k = 0;
            }
            func_020872ec(
                d, func_02097f74(data_020f474c, 9, *OFFSET_PTR(u32, OFFSET_PTR(u8, w->mUnk_144, k * 100), 0x60)));
            func_02090248(0, a, 0xd40003, 1);
            f = a;
        } else {
            func_020872ec(d, data_020e8548);
            f = d;
        }
        w = data_020f18b4;
        k = mUnk_54d0 - 0x1000;
        if (k < 0) {
            k = 0;
        }
        func_020872ec(e, func_02097f74(data_020f474c, 8, *OFFSET_PTR(u32, OFFSET_PTR(u8, w->mUnk_144, k * 100), 0x54)));
    }
    func_02096610(&mUnk_20c4, 23, 2, OFFSET_PTR(u32, this, 0x44));
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        h = data_020e89dc;
        for (i = 0; i < 1; i++) {
            j = &data_020e89dc[i];
            if (j->mUnk_00 == 0) {
                h = j;
                break;
            }
        }
        r = func_020b2118(12);
        if (r != 0) {
            u8 t = h->mUnk_0d;
            s32 u = h->mUnk_08;
            const u8 *v = h->mUnk_04;
            r->mUnk_08 = h->mUnk_0c;
            r->mUnk_09 = t;
            func_020b46d8(&s, v);
            n = func_020b4554(&s);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&s, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&s, (u8 *) u);
            n = func_020b4554(&s);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&s, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02086e50_inline(&s) != 0) {
                FS_CloseFile(&s);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468(&mUnk_20c4, g->mUnk_00);
    func_02096608(&mUnk_20c4, 2, 3, 0);
    mUnk_20c4.mUnk_00 &= ~2;
    func_020965f8(&mUnk_20c4, 0, 0);
    func_020965e8(&mUnk_20c4, 0, 5);
    func_02096524(&mUnk_20c4);
    func_020965c8(&mUnk_20c4, b);
    DC_FlushRange(mUnk_20c4.mUnk_04, mUnk_20c4.mUnk_08);
    q = mUnk_20c4.mUnk_04;
    func_020c4af4(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_38f0)) + 0x20,
                  mUnk_20c4.mUnk_08);
    func_02096610(&mUnk_20c4, 15, 2, OFFSET_PTR(u32, this, 0x44));
    func_02096608(&mUnk_20c4, 2, 4, 0);
    func_02096524(&mUnk_20c4);
    func_020965c8(&mUnk_20c4, c);
    DC_FlushRange(mUnk_20c4.mUnk_04, mUnk_20c4.mUnk_08);
    q = mUnk_20c4.mUnk_04;
    func_020c4af4(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_38f0)) + 0x5e0,
                  mUnk_20c4.mUnk_08);
    func_02096610(&mUnk_20c4, 15, 2, OFFSET_PTR(u32, this, 0x44));
    func_02096608(&mUnk_20c4, 2, 4, 0);
    func_02096524(&mUnk_20c4);
    func_020965c8(&mUnk_20c4, f);
    mUnk_20c4.mUnk_0b = 40;
    func_020965c8(&mUnk_20c4, d);
    DC_FlushRange(mUnk_20c4.mUnk_04, mUnk_20c4.mUnk_08);
    q = mUnk_20c4.mUnk_04;
    func_020c4af4(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_38f0)) + 0x9a0,
                  mUnk_20c4.mUnk_08);
    func_02096610(&mUnk_20c4, 26, 10, OFFSET_PTR(u32, this, 0x44));
    func_02096608(&mUnk_20c4, 1, 5, 0);
    func_020965e8(&mUnk_20c4, 0, 2);
    func_02096524(&mUnk_20c4);
    func_020965c8(&mUnk_20c4, e);
    DC_FlushRange(mUnk_20c4.mUnk_04, mUnk_20c4.mUnk_08);
    q = mUnk_20c4.mUnk_04;
    func_020c4af4(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_38f0)) + 0xd60,
                  mUnk_20c4.mUnk_08);
    func_020b20b0(b);
    func_020b20b0(c);
    func_020b20b0(d);
    func_020b20b0(e);
    func_020b20b0(a);
}

void UnkStruct_020873ec::func_020872ec(u16 *a, const u16 *b) {
    s32 i;
    for (i = 0;; i++) {
        a[i] = b[i];
        if (a[i] == 0) {
            break;
        }
    }
}

void UnkStruct_020873ec::func_v10() {
    func_0208ee58(&mUnk_4798, 15, 128, 96, 30, 0);
    mUnk_54d8 = -1;
}

s32 UnkStruct_020873ec::func_v9(s32 a, s32 b) {
    s32 r = func_0208ea70(&mUnk_4798, a, b);
    if (r == 0) {
        r = -1;
    }
    return r;
}

s32 UnkStruct_020873ec::func_v5() {
    if (func_02020278(this) != 0) {
        if (func_0202025c(this) != 0) {
            if (func_0208e8e8(&mUnk_4798) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

void UnkStruct_020873ec::func_v4() {
    func_0208cca4(this, 0, 1, 10, 0);
}

void UnkStruct_020873ec::func_v2() {
    if (mUnk_54dd != 0) {
        func_v29();
        func_02086bd4();
        mUnk_54dd = 0;
        func_0208cc78((UnkStruct_02074ad4 *) this, 10);
    }
    func_02086cec();
    func_02086ba4();
    func_0208e6f4(&mUnk_3940);
    func_0208ea0c(&mUnk_4798);
    func_v26();
}

UnkStruct_020873ec::~UnkStruct_020873ec() {
    s32 i;
    func_020b66c8(data_020f5008, 0x81, 0, 0);
    if (mUnk_54ec != 0) {
        delete (UnkStruct_0208802cB *) mUnk_54ec;
    }
    for (i = 0; i < 2; i++) {
        if (mUnk_54e4[i] != 0) {
            delete (UnkStruct_0208802cB *) mUnk_54e4[i];
            mUnk_54e4[i] = 0;
        }
    }
    if (mUnk_54e0 != 0) {
        func_020b20b0(mUnk_54e0);
    }
    if (mUnk_38e8 != 0) {
        func_020b20b0(mUnk_38e8);
    }
    if (mUnk_38ec != 0) {
        func_020b20b0(mUnk_38ec);
    }
}

UnkStruct_020873ec::UnkStruct_020873ec(const Unk020737c8D &a)
    : UnkStruct_02071058(a), mUnk_20c4(), mUnk_38e8(0), mUnk_38ec(0), mUnk_38f0(0), mUnk_3918(0), mUnk_3940(),
      mUnk_4798(0, 4), mUnk_4808() {
    s32 i;
    mUnk_54d0 = 0x1000;
    mUnk_54d4 = 0;
    mUnk_54d8 = -1;
    mUnk_54dc = 0;
    mUnk_54dd = 1;
    mUnk_54e0 = 0;
    mUnk_54ec = 0;
    mUnk_54f0 = 0;
    mUnk_54f2 = 0;
    mUnk_54f4 = 0;
    for (i = 0; i < 2; i++) {
        mUnk_54e4[i] = 0;
    }
}
