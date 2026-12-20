#include "main/code_0206facc.h"
#include "main/code_0207018c.h"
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
#include "main/code_0208e8bc.h"
#include "main/code_0202a074.h"
#include "main/code_02079d88.h"
#include "main/code_02075fcc.h"
#include "main/code_02077398.h"
#include "main/code_0207f60c.h"
#include "main/code_02085d20.h"
#include "main/code_020883b0.h"
#include "main/code_02089174.h"
#include "main/code_0208acc4.h"

#pragma thumb on

void UnkStruct_0206facc::func_0206facc(Vec3 *a, Vec3 *b) {
    mUnk_08[mUnk_00].func_0206fb6c((u8 *) data_020f44bc->mUnk_6f2c + 0x19b0, a, b);
    mUnk_00 = mUnk_00 + 1;
    if (mUnk_00 >= 8) {
        mUnk_00 = 0;
    }
}

UnkStruct_0206facc::~UnkStruct_0206facc() {}

UnkStruct_0206facc::UnkStruct_0206facc() : mUnk_00(0), mUnk_04(0) {}

void UnkStruct_0206fb6c::func_0206fb58() {
    if (func_0206efd8(&mUnk_00_b)) {
        func_0206e858(&mUnk_00_c);
    }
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

UnkStruct_0206fb6c::~UnkStruct_0206fb6c() {
    func_0206fb58();
}

UnkStruct_0206fb6c::UnkStruct_0206fb6c() {
    mUnk_00.mUnk_00 = 0;
    mUnk_00.mUnk_04 = 0;
    mUnk_3c = 0;
}

void UnkStruct_0206fd84::func_v4() {
    if (func_02029e68(this) == 0) {
        Unk020295fc::vfunc_10();
    }
}

UnkStruct_0206fdb4::~UnkStruct_0206fdb4() {}

UnkStruct_0206fdf4::~UnkStruct_0206fdf4() {
    func_020b20b0(mUnk_4c);
}

void UnkStruct_0206fdf4::func_v4() {
    Unk020295fc::vfunc_10();
}

UnkStruct_0206fe3c::~UnkStruct_0206fe3c() {}

void UnkStruct_0208c8b4::func_v3() {}

s32 UnkStruct_0208c8b4::func_v6() {
    return 1;
}

BOOL func_0206fe98(void *a) {
    return func_0208e8e8(OFFSET_PTR(UnkStruct_0208eebc, a, 0x870));
}

s32 UnkStruct_0208c8b4::func_v19() {
    return mUnk_08e0;
}

void UnkStruct_0208b4d8::func_v27() {}

void UnkStruct_0208bf1c::func_v3() {}

s32 UnkStruct_0208bf1c::func_v6() {
    return 2;
}

BOOL func_0206fec0(void *a) {
    return func_0208e8e8(OFFSET_PTR(UnkStruct_0208eebc, a, 0x592c));
}

s32 func_0206fed0(void *a) {
    return *OFFSET_PTR(s32, a, 0x599c);
}

void UnkStruct_02089174::func_v3() {}

s32 UnkStruct_02089174::func_v6() {
    return 3;
}

void UnkStruct_0208880c::func_v3() {}

s32 UnkStruct_0208880c::func_v6() {
    return 4;
}

s32 func_0206feec(void *a) {
    return 5;
}

s32 func_0206fef0(void *a) {
    return 6;
}

void func_0206fef4(void *a) {}

s32 UnkStruct_02086828::func_v6() {
    return 5;
}

UnkStruct_0206fefc::~UnkStruct_0206fefc() {}

s32 UnkStruct_0206fefc::func_v6() {
    return 22;
}

UnkStruct_0206ff30::~UnkStruct_0206ff30() {}

s32 UnkStruct_0206ff30::func_v6() {
    return 23;
}

void UnkStruct_020873ec::func_v3() {}

s32 UnkStruct_020873ec::func_v19() {
    return *OFFSET_PTR(s32, this, 0x54d8);
}

UnkStruct_0206ff74::~UnkStruct_0206ff74() {}

s32 UnkStruct_0206ff74::func_v6() {
    return 24;
}

UnkStruct_0206ffa8::~UnkStruct_0206ffa8() {}

s32 UnkStruct_0206ffa8::func_v6() {
    return 25;
}

void UnkStruct_02085adc::func_v3() {}

s32 UnkStruct_02085adc::func_v19() {
    return *OFFSET_PTR(s32, this, 0x480c);
}

UnkStruct_0206ffec::~UnkStruct_0206ffec() {}

void UnkStruct_02085060::func_v3() {}

s32 UnkStruct_02085060::func_v6() {
    return 21;
}

s32 func_02070024(void *a) {
    return 0;
}

s32 func_02070028(void *a) {
    return *OFFSET_PTR(s32, a, 0x5fe8);
}

s32 func_02070034(void *a) {
    return *OFFSET_PTR(s32, a, 0x5fd8);
}

s32 UnkStruct_020806b0::func_v6(s32 a, s32 b, s32 c) {
    return 18;
}

s32 UnkStruct_020806b0::func_v26() {
    return 18;
}

s32 UnkStruct_0207fbd0::func_v6(s32 a, s32 b, s32 c) {
    return 19;
}

void UnkStruct_020837b4::func_v3() {}

s32 UnkStruct_020837b4::func_v19() {
    return *OFFSET_PTR(s32, this, 0x5148);
}

s32 UnkStruct_020837b4::func_v18() {
    return *OFFSET_PTR(u8, this, 0x5fbd);
}

void UnkStruct_0207e554::func_v3() {}

s32 UnkStruct_0207e554::func_v6() {
    return 3;
}

void func_02070070(void *a) {}

void func_02070074(void *a) {}

void func_02070078(void *a) {}

void UnkStruct_02077694::func_v3() {}

s32 UnkStruct_02077694::func_v6() {
    return 20;
}

BOOL func_02070084(void *a) {
    return func_0208e8e8(OFFSET_PTR(UnkStruct_0208eebc, a, 0x3d48));
}

s32 func_02070094(void *a) {
    return *OFFSET_PTR(s32, a, 0x3db8);
}

void UnkStruct_02076100::func_v3() {}

s32 UnkStruct_02076100::func_v6() {
    return 28;
}

void UnkStruct_02076100::func_v15() {}

BOOL func_020700ac(void *a) {
    return func_0208e8e8(OFFSET_PTR(UnkStruct_0208eebc, a, 0x13c4));
}

s32 func_020700bc(void *a) {
    return *OFFSET_PTR(s32, a, 0x1434);
}

void func_020700c8(void *a) {}

s32 func_020700cc(void *a) {
    return 27;
}

void UnkStruct_020737c8::func_v3() {}

s32 UnkStruct_020737c8::func_v6() {
    return 29;
}

s32 func_020700d8(void *a) {
    return 0;
}

void func_020700dc(Unk020700dcB *a, Unk020700dc *b) {
    b->mUnk_00 = a->mUnk_14;
    b->mUnk_04 = a->mUnk_18;
    b->mUnk_06 = a->mUnk_1a;
    b->mUnk_08 = a->mUnk_1c;
    b->mUnk_0a = a->mUnk_1e;
    b->mUnk_0c = a->mUnk_20;
    b->mUnk_10 = a->mUnk_24;
    b->mUnk_14 = a->mUnk_28;
    b->mUnk_18 = a->mUnk_2c;
    b->mUnk_1c = a->mUnk_30;
    b->mUnk_1d = a->mUnk_31;
    b->mUnk_1e = a->mUnk_32;
    b->mUnk_1f = a->mUnk_33;
    b->mUnk_20 = a->mUnk_34;
    b->mUnk_21 = a->mUnk_35;
    b->mUnk_22 = a->mUnk_36;
}

s32 func_02070148(void *a) {
    return -1;
}

void func_02070150(void *a) {}

void func_02070154(void *a) {}

s32 func_02070158(void *a) {
    return 0;
}

void func_0207015c(void *a) {}

void func_02070160(void *a) {}

void func_02070164(void *a) {}

void func_02070168(void *a) {}

void func_0207016c(void *a) {}

void func_02070170(void *a) {}

s32 func_02070174(Unk0207018c *a) {
    if (a->mUnk_a8 != 0) {
        return func_0202a074(a->mUnk_a8);
    }
    return 1;
}

#pragma thumb off
