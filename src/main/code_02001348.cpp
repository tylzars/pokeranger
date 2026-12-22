#include "main/hsn.h"

#pragma thumb on

inline HSN::ObjLinkM<HSN::HeapBase>::~ObjLinkM() {
    func_v8();
}

void HSN::ObjLinkM<HSN::HeapBase>::func_v8() {
    HSN::ObjLinkM<HSN::HeapBase> *b = mUnk_08;
    if (b == 0) {
        mUnk_04->mUnk_08 = mUnk_0c;
        Mgr *c = mUnk_04;
        HSN::ObjLinkM<HSN::HeapBase> *d = c->mUnk_08;
        if (d != 0) {
            d->mUnk_08 = 0;
        }
    } else {
        b->mUnk_0c = mUnk_0c;
    }
    HSN::ObjLinkM<HSN::HeapBase> *e = mUnk_0c;
    if (e == 0) {
        mUnk_04->mUnk_0c = mUnk_08;
        Mgr *f = mUnk_04;
        HSN::ObjLinkM<HSN::HeapBase> *g = f->mUnk_0c;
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

void HSN::ObjLinkM<HSN::HeapBase>::func_v7(Mgr *b) {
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

void HSN::ObjLinkM<HSN::HeapBase>::func_v6(Mgr *b) {
    mUnk_04 = b;
    HSN::ObjLinkM<HSN::HeapBase> *c = b->mUnk_08;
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

void HSN::ObjLinkM<HSN::HeapBase>::func_v5(Mgr *b) {
    func_v7(b);
}

HSN::ObjLinkM<HSN::HeapBase> *HSN::ObjLinkM<HSN::HeapBase>::func_v4() {
    return mUnk_0c;
}

HSN::ObjLinkM<HSN::HeapBase> *HSN::ObjLinkM<HSN::HeapBase>::func_v3() {
    return mUnk_08;
}

static void func_02001348_inline(HSN::ObjLinkM<HSN::HeapBase> *a) {
    a->~ObjLinkM();
}

#pragma thumb off
