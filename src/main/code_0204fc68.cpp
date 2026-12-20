#include "main/code_0204fc68.h"
#include "main/code_02007bc4.h"
#include "main/code_020346f0.h"
#include "main/code_020a2fb4.h"
#include "main/code_0201b854.h"
#include "main/code_020b132c.h"
#include "main/code_0204efa8.h"
#include "main/code_0204fef8.h"
#include "main/code_02056854.h"

#pragma thumb off

s32 func_0204fc68(Unk02040018E *a, s32 b) {
    Unk0204fc68A *r = func_0204fd28(a, 0x100);
    if (b == 0) {
        if (r != 0) {
            return r->mUnk_08[0];
        }
        return 0;
    }
    if (r != 0) {
        return r->mUnk_08[b + 1];
    }
    return 0;
}

u16 func_0204fca8(void *a, u32 b) {
    Unk0204fc68A *r = func_0204fd28(a, b);
    if (r != 0) {
        return r->mUnk_06;
    }
    return 0;
}

Unk0200db4cA func_0204fcc8(Unk02040018E *a, s32 b) {
    Unk0200db4cA v;
    Unk0204fc68A *r = func_0204fd28(a, b);
    if (r != 0) {
        v.mUnk_00 = r->mUnk_02;
        v.mUnk_02 = r->mUnk_04;
    } else {
        v.mUnk_02 = 0;
        v.mUnk_00 = 0;
    }
    return v;
}

s32 func_0204fd08(UnkStruct_020519cc *a, s32 b) {
    Unk0204fc68A *r = func_0204fd28(a, b);
    if (r != 0) {
        return r->mUnk_00;
    }
    return 2;
}

Unk0204fc68A *func_0204fd28(void *a, u32 b) {
    if (b != 0) {
        s32 i = 0;
        for (; i < 32; i++) {
            if ((b & 1) != 0) {
                return &((Unk0204fc68A *) ((u8 *) a + 0x14))[i];
            }
            b >>= 1;
        }
    }
    return 0;
}

Vec3 func_0204fd64(Unk02040018E *a) {
    Unk0201b854G *g = a->mUnk_354;
    s32 n = g != 0 ? g->mUnk_18 : 0;
    if (n > 1) {
        return func_02050244(a, func_0205687c((u8 *) a + 4, 1));
    }
    Vec3 v;
    v.x = a->mUnk_19f8.x;
    v.y = a->mUnk_19f8.y;
    v.z = a->mUnk_19f8.z;
    func_020b13b4(&v, 0x800);
    Vec3 w;
    w.x = a->mUnk_19ec.x;
    w.y = a->mUnk_19ec.y;
    w.z = a->mUnk_19ec.z;
    func_020b1434(&v, &w);
    v.y = 0;
    return v;
}
