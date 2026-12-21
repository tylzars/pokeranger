#include "main/code_02000f90.h"

#pragma thumb on

inline UnkStruct_0200103c::~UnkStruct_0200103c() {
    func_v8();
}

void UnkStruct_0200103c::func_v8() {
    UnkStruct_0200103c *b = mUnk_08;
    if (b == 0) {
        mUnk_04->mUnk_08 = mUnk_0c;
        Unk02001378B *c = mUnk_04;
        UnkStruct_0200103c *d = c->mUnk_08;
        if (d != 0) {
            d->mUnk_08 = 0;
        }
    } else {
        b->mUnk_0c = mUnk_0c;
    }
    UnkStruct_0200103c *e = mUnk_0c;
    if (e == 0) {
        mUnk_04->mUnk_0c = mUnk_08;
        Unk02001378B *f = mUnk_04;
        UnkStruct_0200103c *g = f->mUnk_0c;
        if (g != 0) {
            g->mUnk_0c = 0;
        }
    } else {
        e->mUnk_08 = mUnk_08;
    }
    mUnk_0c = 0;
    mUnk_08 = mUnk_0c;
    mUnk_04->mUnk_04--;
    mUnk_04 = 0;
}

void UnkStruct_0200103c::func_v7(Unk02001378B *b) {
    mUnk_04 = b;
    if (b->mUnk_08 != 0) {
        mUnk_08 = b->mUnk_0c;
        b->mUnk_0c->mUnk_0c = this;
        b->mUnk_0c = this;
    } else {
        b->mUnk_0c = this;
        b->mUnk_08 = b->mUnk_0c;
    }
    b->mUnk_04++;
}

void UnkStruct_0200103c::func_v6(Unk02001378B *b) {
    mUnk_04 = b;
    UnkStruct_0200103c *c = b->mUnk_08;
    if (c != 0) {
        mUnk_0c = c;
        b->mUnk_08->mUnk_08 = this;
        b->mUnk_08 = this;
    } else {
        b->mUnk_0c = this;
        b->mUnk_08 = b->mUnk_0c;
    }
    b->mUnk_04++;
}

void UnkStruct_0200103c::func_v5(Unk02001378B *b) {
    func_v7(b);
}

UnkStruct_0200103c *UnkStruct_0200103c::func_v4() {
    return mUnk_0c;
}

UnkStruct_0200103c *UnkStruct_0200103c::func_v3() {
    return mUnk_08;
}

#pragma thumb off
