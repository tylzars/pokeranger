#include "main/code_0206facc.h"
#include "main/code_0206fd84.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e858.h"
#include "main/code_0206ec18.h"
#include "main/code_0206a390.h"
#include "main/code_020b2bd4.h"
#include "main/code_020346f0.h"
#include "main/code_02003260.h"
#include "fixed_vector_math.h"
#include "main/code_020b20b0.h"
#include "main/code_02029e68.h"
#include "main/code_0202a074.h"
#include "main/code_02047210.h"

#pragma thumb on

UnkStruct_0206fb6c::UnkStruct_0206fb6c() {
    mUnk_00.mUnk_00 = 0;
    mUnk_00.mUnk_04 = 0;
    mUnk_3c = 0;
}

UnkStruct_0206fb6c::~UnkStruct_0206fb6c() {
    func_0206fb58();
}

BOOL UnkStruct_0206fb6c::func_0206fc5c() {
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    if (mUnk_3c == 0) {
        return 0;
    }
    Vec3 a = mUnk_24;
    c = mUnk_14;
    d = mUnk_18;
    a.x = d * ((c * (mUnk_30.x - mUnk_24.x)) >> 5);
    e = a.y = d * ((c * (mUnk_30.y - mUnk_24.y)) >> 5);
    f = a.z = d * ((c * (mUnk_30.z - mUnk_24.z)) >> 5);
    if (c < 32) {
        if (func_0206efd8(&mUnk_00_b)) {
            Vec3 b = mUnk_24;
            b.x += FX_DivS32(a.x + (0x1080 - mUnk_18) * (mUnk_18 * mUnk_08), 0x1080);
            b.y += FX_DivS32(e + (0x1080 - mUnk_18) * (mUnk_18 * mUnk_0c), 0x1080);
            b.z += FX_DivS32(f + (0x1080 - mUnk_18) * (mUnk_18 * mUnk_10), 0x1080);
            func_0206ec18(&mUnk_00_b, &b);
        }
        mUnk_14 = mUnk_14 + 1;
        mUnk_18 = mUnk_18 + (mUnk_14 << 3);
    } else if (c == 32) {
        func_0206fb58();
        mUnk_14 = mUnk_14 + 1;
    } else if (c < 36) {
        mUnk_14 = mUnk_14 + 1;
    } else {
        mUnk_3c = 0;
        return 1;
    }
    return 0;
}

void UnkStruct_0206fb6c::func_0206fb6c(void *a, Vec3 *b, Vec3 *c) {
    Unk0206a318C d;
    u16 e;
    s32 f;
    Unk020b2bfc *g;
    mUnk_20 = a;
    mUnk_24.x = b->x;
    mUnk_24.y = b->y;
    mUnk_24.z = b->z;
    mUnk_30.x = c->x;
    mUnk_30.y = c->y;
    mUnk_30.z = c->z;
    mUnk_14 = 0;
    mUnk_18 = 0;
    func_0206fb58();
    g = &data_020f44bc->mUnk_04;
    e = func_020b2bfc(g);
    f = func_020b2bd4(g, 24) + 16;
    mUnk_08 = (s32) (((s64) f * data_020df688[(e >> 4) * 2 + 1] + 0x800) >> 12);
    mUnk_10 = (s32) (((s64) f * data_020df688[(e >> 4) * 2] + 0x800) >> 12);
    mUnk_0c = 0;
    func_0206f048(&d, func_0206a390(mUnk_20, 0x145, 0, 0, 0, 0, 0xffff, 0, 0, 6));
    mUnk_00.mUnk_00 = d.mUnk_00;
    mUnk_00.mUnk_04 = d.mUnk_04;
    if (func_0206efd8(&mUnk_00_b)) {
        func_0206ec18(&mUnk_00_b, &mUnk_24);
    }
    mUnk_3c = 1;
}

void UnkStruct_0206fb6c::func_0206fb58() {
    if (func_0206efd8(&mUnk_00_b)) {
        func_0206e858(&mUnk_00_c);
    }
}

UnkStruct_0206facc::UnkStruct_0206facc() : mUnk_00(0), mUnk_04(0) {}

UnkStruct_0206facc::~UnkStruct_0206facc() {}

void UnkStruct_0206facc::func_0206facc(Vec3 *a, Vec3 *b) {
    mUnk_08[mUnk_00].func_0206fb6c((u8 *) data_020f44bc->mUnk_6f2c + 0x19b0, a, b);
    mUnk_00 = mUnk_00 + 1;
    if (mUnk_00 >= 8) {
        mUnk_00 = 0;
    }
}
