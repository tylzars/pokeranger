#include "main/code_02046ed8.h"
#include "main/code_020669d0.h"
#include "main/code_02027124.h"
#include "main/code_020070c8.h"
#include "main/code_01ff8000.h"
#include "main/code_020b4d5c.h"
#include "main/code_020d93b4.h"
#include "main/code_02066a68.h"
#include "main/code_02066a88.h"
#include "main/code_02066c98.h"
#include "main/unk_020dd000.h"
#include "code_020c1504.h"
#include "code_020c1734.h"
#include "main/code_02007010.h"

#pragma thumb on

UnkStruct_02047104::UnkStruct_02047104() {
    mUnk_00 = 0;
    mUnk_01 = 0;
    mUnk_02 = 0;
    mUnk_03 = 0;
    mUnk_04 = 16;
    func_020b4d5c(mUnk_08);
    mUnk_64 = 0;
    func_02066c98((Unk02007048 *) mUnk_68);
    func_02066c98((Unk02007048 *) mUnk_320);
    func_02066aa8((UnkStruct_02066b4c *) mUnk_320, (char *) data_020e6af4);
    func_020070c8((Unk02007048 *) mUnk_320, func_02066a88((UnkStruct_02066b4c *) mUnk_320, 1));
    func_020669d0((UnkStruct_02066b4c *) mUnk_320, 30);
    ((Unk020655e0B *) mUnk_320)->mUnk_70 = 0x1000;
    ((Unk020655e0B *) mUnk_320)->mUnk_74 = 0x1000;
    ((Unk020655e0B *) mUnk_320)->mUnk_78 = 0x1000;
    func_02066aa8((UnkStruct_02066b4c *) mUnk_68, (char *) data_020e6b08);
    func_020070c8((Unk02007048 *) mUnk_68, func_02066a88((UnkStruct_02066b4c *) mUnk_68, 0));
    func_020669d0((UnkStruct_02066b4c *) mUnk_68, 30);
    ((Unk020655e0B *) mUnk_68)->mUnk_70 = 0x1000;
    ((Unk020655e0B *) mUnk_68)->mUnk_74 = 0x1000;
    ((Unk020655e0B *) mUnk_68)->mUnk_78 = 0x1000;
    Vec3 v = {0, 0, 0};
    mUnk_58 = v;
    Vec3 *t = &mUnk_58;
    mUnk_4c = *t;
    Vec4 w = data_020dd980;
    mUnk_48 = 2;
    mUnk_38 = w.x;
    mUnk_3c = w.y;
    mUnk_40 = w.z;
    mUnk_44 = w.wComponent;
}

// non-matching: size, frame: add r2, sp, #68 and #80 at +0x46 and +0x54 vs sp, #40 and #52; adds r7, r0, #0 at +0x86 vs
// str r0, [sp, #28]; str r0 at [sp, #44], [sp, #48] and [sp, #52] vs [sp, #64], [sp, #68] and [sp, #72]; 8 bytes
// larger; 84 words differ (first +0x28)
void UnkStruct_02047104::func_02046ed8() {
    s32 j;
    s32 k;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    s32 i;
    s32 l;
    s32 n;
    s32 q;
    s32 m;
    s32 o;
    s32 p;
    Vec3 c;
    Vec3 d;
    if (mUnk_01 == 0) {
        if (mUnk_02 != 0) {
            if (mUnk_04 != 0) {
                mUnk_04--;
            }
        } else {
            mUnk_04 = 0;
        }
    }
    if (mUnk_00 != 0) {
        return;
    }
    if (mUnk_04 == 0) {
        return;
    }
    if (((Unk02046ed8A *) mUnk_08)->vfunc_0() == 0) {
        return;
    }
    Vec3 a = mUnk_4c;
    Vec3 b = mUnk_58;
    a.x >>= 7;
    a.y >>= 7;
    b.x >>= 7;
    b.y >>= 7;
    p = a.x - 0x1000;
    l = ((a.y - 0xc00) << 8) / 0x100;
    c.x = b.x - 0x1000;
    c.y = ((b.y - 0xc00) << 8) / 0x100;
    c.z = 0;
    reg_G3_TEXIMAGE_PARAM = 0x20000000;
    reg_G3_POLYGON_ATTR = 0x001e00c0;
    j = p - c.x;
    k = l - c.y;
    o = (s32) (((s64) j * j + 0x800) >> 12) + (s32) (((s64) k * k + 0x800) >> 12);
    if (o > 40) {
        func_02066a68((UnkStruct_02066b4c *) mUnk_320);
        func_0200702c((Unk02007048 *) mUnk_320, &c);
        func_01ff838c((Unk02007048 *) mUnk_320);
    }
    if (o > 140) {
        q = FX_Sqrt(o);
        s32 r;
        s32 s;
        o = func_020c1734(j, q);
        e = func_020c1734(k, q);
        if (mUnk_02 != 0) {
            if (mUnk_01 != 0) {
                mUnk_68[0x87] = 0;
            } else {
                mUnk_68[0x87] = 1;
            }
        } else {
            mUnk_68[0x87] = 2;
        }
        func_02066a68((UnkStruct_02066b4c *) mUnk_68);
        r = 0x400;
        f = func_020c1734(o, 0x8000);
        g = func_020c1734(e, 0x8000);
        p -= f;
        o = l - g;
        n = mUnk_64;
        h = f / 32 * n;
        i = g / 32 * n;
        for (; r <= q; r += 0x200) {
            d.x = p - h;
            d.y = o - i;
            d.z = 0;
            p -= f;
            o -= g;
            func_0200702c((Unk02007048 *) mUnk_68, &d);
            func_01ff838c((Unk02007048 *) mUnk_68);
        }
        mUnk_64 += 4;
        if (mUnk_64 > 32) {
            mUnk_64 -= 32;
        }
    }
}
