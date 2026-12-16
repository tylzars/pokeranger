#include "main/code_0201f150.h"
#include "registers.h"

#pragma thumb on

s32 func_0201f500() {
    return func_020c22f0() != 0;
}

s32 func_0201f4e8() {
    return func_020c2300() != 0;
}

// non-matching: regs, sched: the 0 store value is in r1 and the end pointer in r2, with the `movs` after the end
// pointer sum; the zero is in r2 and the end pointer in r1 with the `movs r2, #0` before it
UnkStruct_0201f3d0 *func_0201f4d4(UnkStruct_0201f3d0 *a) {
    Unk0201f3d0B *p = a->mUnk_30;
    Unk0201f3d0B *q = &a->mUnk_30[8];
    do {
        p->mUnk_0c = 0;
        p++;
    } while (p != q);
    return a;
}

// non-matching: sched: `movs r4, #0` is after the end pointer sum (adds r2, #208) where it is before it (+0x8); the
// loads at +0x3c and +0x40 of the last copy are each followed by their store where both loads come first
UnkStruct_0201f3d0::UnkStruct_0201f3d0(const UnkStruct_0201f3d0 &a) {
    s32 i;
    Unk0201f3d0B *p = mUnk_30;
    Unk0201f3d0B *q = &mUnk_30[8];
    do {
        p->mUnk_0c = 0;
        p++;
    } while (p != q);
    mUnk_00 = a.mUnk_00;
    mUnk_02 = a.mUnk_02;
    mUnk_04 = a.mUnk_04;
    mUnk_06 = a.mUnk_06;
    mUnk_08 = a.mUnk_08;
    mUnk_0c = a.mUnk_0c;
    mUnk_10 = a.mUnk_10;
    mUnk_14 = a.mUnk_14;
    mUnk_18 = a.mUnk_18;
    mUnk_1c = a.mUnk_1c;
    mUnk_20 = a.mUnk_20;
    mUnk_24 = a.mUnk_24;
    mUnk_26 = a.mUnk_26;
    mUnk_27 = a.mUnk_27;
    mUnk_28 = a.mUnk_28;
    mUnk_29 = a.mUnk_29;
    mUnk_2a = a.mUnk_2a;
    mUnk_2b = a.mUnk_2b;
    mUnk_2c = a.mUnk_2c;
    mUnk_2d = a.mUnk_2d;
    mUnk_2e = a.mUnk_2e;
    mUnk_2f = a.mUnk_2f;
    for (i = 0; i < 8; i++) {
        mUnk_30[i].mUnk_00 = a.mUnk_30[i].mUnk_00;
        mUnk_30[i].mUnk_04 = a.mUnk_30[i].mUnk_04;
        mUnk_30[i].mUnk_08 = a.mUnk_30[i].mUnk_08;
        mUnk_30[i].mUnk_09 = a.mUnk_30[i].mUnk_09;
        mUnk_30[i].mUnk_0c = a.mUnk_30[i].mUnk_0c;
        mUnk_30[i].mUnk_10 = a.mUnk_30[i].mUnk_10;
    }
}

UnkStruct_0201f360 *func_0201f3a4(UnkStruct_0201f360 *a) {
    func_0201f134((Unk0201f034 *) ((u8 *) a + 8));
    *(void **) a = data_020e5454;
    *(s32 *) ((u8 *) a + 4) = -0x10000;
    func_02020474(a);
    *(void **) a = data_020e562c;
    return a;
}

UnkStruct_0201f360::~UnkStruct_0201f360() {}

void func_0201f15c(Unk0201f158 *a) {
    void **p;
    p = (void **) func_020b2118(4);
    if (p != NULL) {
        *p = data_020e606c;
        *p = data_020e6028;
        data_020f18fc = (Unk020f18fc *) p;
        *p = data_020e5ff8;
    }
    p = (void **) func_020b2118(4);
    if (p != NULL) {
        *p = data_020e606c;
        *p = data_020e5fb4;
        data_020f18f8 = (Unk020f18f8 *) p;
        *p = data_020e5f84;
    }
    p = (void **) func_020b2118(4);
    if (p != NULL) {
        *p = data_020e606c;
        *p = data_020e5f34;
        data_020f18f4 = (Unk020f18f4 *) p;
        *p = data_020e5f00;
    }
    p = (void **) func_020b2118(4);
    if (p != NULL) {
        *p = data_020e606c;
        *p = data_020e5eb0;
        data_020f18f0 = (s32) p;
        *p = data_020e5e7c;
    }
    p = (void **) func_020b2118(4);
    if (p != NULL) {
        *p = data_020e606c;
        *p = data_020e5e34;
        data_020f18ec = (Unk020f18ec *) p;
        *p = data_020e5e04;
    }
    p = (void **) func_020b2118(4);
    if (p != NULL) {
        *p = data_020e606c;
        *p = data_020e5dbc;
        data_020f18e8 = (Unk020f18e8 *) p;
        *p = data_020e5d88;
    }
    p = (void **) func_020b2118(4);
    if (p != NULL) {
        *p = data_020e606c;
        *p = data_020e5d3c;
        data_020f18e4 = (s32) p;
        *p = data_020e5d08;
    }
    p = (void **) func_020b2118(4);
    if (p != NULL) {
        *p = data_020e606c;
        *p = data_020e5cc0;
        data_020f18e0 = (Unk020f18e0 *) p;
        *p = data_020e5c90;
    }
    p = (void **) func_020b2118(4);
    if (p != NULL) {
        *p = data_020e606c;
        *p = data_020e5c44;
        data_020f18dc = (Unk020f18dc *) p;
        *p = data_020e5c10;
    }
    p = (void **) func_020b2118(4);
    if (p != NULL) {
        *p = data_020e606c;
        *p = data_020e5bbc;
        data_020f18d8 = (Unk020f18d8 *) p;
        *p = data_020e5b84;
    }
    p = (void **) func_020b2118(4);
    if (p != NULL) {
        *p = data_020e606c;
        *p = data_020e5b34;
        data_020f18d4 = (Unk020f18d4 *) p;
        *p = data_020e5afc;
    }
    p = (void **) func_020b2118(4);
    if (p != NULL) {
        *p = data_020e606c;
        *p = data_020e5ab8;
        data_020f18d0 = (s32) p;
        *p = data_020e5a88;
    }
    p = (void **) func_020b2118(4);
    if (p != NULL) {
        *p = data_020e606c;
        *p = data_020e5a38;
        data_020f18cc = (Unk020f18cc *) p;
        *p = data_020e5a04;
    }
    func_0201f150(a, data_020f18d4);
}

void func_0201f158(Unk0201f158 *a, void *b) {
    a->mUnk_6c = b;
}

void func_0201f150(Unk0201f158 *a, void *b) {
    func_0201f158(a, b);
}
