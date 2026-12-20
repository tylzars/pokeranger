#include "main/code_02004238.h"
#include "main/code_01ff8000.h"
#include "main/code_02003260.h"
#include "main/code_02007010.h"
#include "main/code_02007484.h"
#include "main/code_020043f4.h"
#include "main/code_02006fc8.h"
#include "main/code_02002398.h"

#pragma thumb on

void func_02004388(UnkStruct_0200568c *a) {
    if (a->func_020043f4(a->func_02002544(), a->mUnk_3ec) != 0) {
        a->mUnk_418 &= 0xfdffffff;
    } else {
        a->mUnk_418 |= 0x2000000;
    }
}

// non-matching: size, frame: the two 12-byte copies at +0x24 and +0x34 are three ldr/str pairs (r2, r1, r0) instead of
// ldmia/stmia of r0, r1 followed by an ldr/str pair; the pointer to the member at +0x54 is in r0 instead of r4; 4 bytes
// smaller
void UnkStruct_0200568c::func_0200426c() {
    Vec3 v;
    Vec3 w;
    u16 h;
    Vec3 *p;
    func_01ff838c((Unk02007048 *) ((u8 *) this + 8));
    if ((mUnk_418 & 0x3e0) != 0) {
        s32 r = func_0200446c(this);
        if (r != 0) {
            mUnk_050 = r;
            p = &mUnk_054;
            v = *p;
            w = v;
            h = func_02006fc0((Unk02006fc8 *) ((u8 *) this + 8));
            func_02006fc8((Unk02006fc8 *) ((u8 *) this + 8), 0x7fff);
            mUnk_408 = data_020f1884->mUnk_2c;
            w.x = w.x + mUnk_408;
            func_0200702c((Unk02007010 *) ((u8 *) this + 8), &w);
            func_01ff838c((Unk02007048 *) ((u8 *) this + 8));
            w.x = v.x;
            w.y = v.y;
            w.z = v.z;
            w.y = w.y + mUnk_408;
            func_0200702c((Unk02007010 *) ((u8 *) this + 8), &w);
            func_01ff838c((Unk02007048 *) ((u8 *) this + 8));
            w.x = v.x;
            w.y = v.y;
            w.z = v.z;
            w.x = w.x - mUnk_408;
            func_0200702c((Unk02007010 *) ((u8 *) this + 8), &w);
            func_01ff838c((Unk02007048 *) ((u8 *) this + 8));
            w.x = v.x;
            w.y = v.y;
            w.z = v.z;
            w.y = w.y - mUnk_408;
            func_0200702c((Unk02007010 *) ((u8 *) this + 8), &w);
            func_01ff838c((Unk02007048 *) ((u8 *) this + 8));
            func_02006fc8((Unk02006fc8 *) ((u8 *) this + 8), h);
            mUnk_050 = 0;
            func_0200702c((Unk02007010 *) ((u8 *) this + 8), &v);
        }
    }
}

void func_02004238(UnkStruct_0200568c *a) {
    if ((a->mUnk_418 & 0xe000) != 0) {
        a->mUnk_350 &= ~2;
    } else {
        a->mUnk_350 |= 2;
    }
}
