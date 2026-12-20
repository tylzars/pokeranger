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

void UnkStruct_0200568c::func_0200426c() {
    u16 h;
    Vec3 *p;
    func_01ff838c((Unk02007048 *) ((u8 *) this + 8));
    if ((mUnk_418 & 0x3e0) != 0) {
        s32 r = func_0200446c(this);
        if (r != 0) {
            mUnk_48 = r;
            p = (Vec3 *) &mUnk_4c;
            Vec3 v = *p;
            Vec3 w = v;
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
            mUnk_48 = 0;
            func_0200702c((Unk02007010 *) ((u8 *) this + 8), &v);
        }
    }
}

void func_02004238(UnkStruct_0200568c *a) {
    if ((a->mUnk_418 & 0xe000) != 0) {
        a->UnkStruct_02046e18::mUnk_0c &= ~2;
    } else {
        a->UnkStruct_02046e18::mUnk_0c |= 2;
    }
}
