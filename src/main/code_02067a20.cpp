#include "main/code_02067a20.h"
#include "main/code_02066000.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020b6480.h"
#include "main/code_020b6494.h"
#include "main/code_02003260.h"
#include "main/code_0206549c.h"

#pragma thumb off

Unk02067a20::~Unk02067a20() {
    func_020b6480(OFFSET_PTR(Unk02007558, this, 0x10));
}

Unk020f46b0::~Unk020f46b0() {
    s32 i;
    for (i = 0; i < 3; i++) {
        func_020b20b0(mUnk_0f00[i].mUnk_00);
        func_020b20b0(mUnk_0f00[i].mUnk_04);
    }
    func_020b20b0(mUnk_0f64);
    func_020b20b0(mUnk_0f60);
    data_020f46b0 = 0;
    __cxa_vec_cleanup(mUnk_0f70, 2, 12, (void (*)(void *)) func_020b6480);
}

Unk020f46b0::Unk020f46b0() {
    s32 i;
    __cxa_vec_ctor(mUnk_0f70, 2, 12, (void (*)(void *)) func_020b6494, (void (*)(void *)) func_020b6480);
    data_020f46b0 = this;
    mUnk_0f60 = func_020b20e8(32);
    mUnk_0f64 = func_020b20e8(32);
    for (i = 0; i < 3; i++) {
        mUnk_0f00[i].mUnk_00 = func_020b20e8(1024);
        mUnk_0f00[i].mUnk_04 = func_020b20e8(32);
        mUnk_0f00[i].mUnk_1c = -1;
    }
    func_02066efc(this);
}

Unk02067a20::Unk02067a20() {
    func_020b6494(OFFSET_PTR(Unk020b6494, this, 0x10));
}

PolygonEffect::PolygonEffect() {
    mUnk_30 = 0;
    mUnk_34 = 0;
    mUnk_35 = 0;
    mUnk_130.mUnk_00 = 0;
    mUnk_130.mUnk_04 = 0;
    mUnk_138.mUnk_00 = 0;
}

void func_02067c20(Unk02067cf4 *a, Vec3 *b) {
    PolygonEffect *p = func_02066ea4(data_020f46b0->mUnk_0000, a->mUnk_04);
    if (p == 0) {
        return;
    }
    if (p->mUnk_35 != 2) {
        return;
    }
    p->mUnk_50.x = b->x;
    p->mUnk_50.y = b->y;
    p->mUnk_50.z = b->z;
}

BOOL func_02067c70(Unk02067cf4 *a) {
    PolygonEffect *p = func_02066ea4(data_020f46b0->mUnk_0000, a->mUnk_04);
    if (p != 0 && p->mUnk_35 == 2 && p->mUnk_3c >= 70) {
        return TRUE;
    }
    return FALSE;
}
