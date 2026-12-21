#include "main/code_020079d4.h"

#pragma thumb off

s32 UnkStruct_02007bc4::func_020079d4() {
    return mUnk_48c == 1 ? 1 : 2;
}

s32 UnkStruct_02007bc4::func_020079e8() {
    return mUnk_48c == 1 ? (s32) mUnk_554 : mUnk_55a;
}

s32 UnkStruct_02007bc4::func_02007a00() {
    return 0;
}

s32 UnkStruct_02007bc4::func_02007a08() {
    return mUnk_48c == 2 ? mUnk_560 : -1;
}

s32 UnkStruct_02007bc4::func_02007a1c() {
    return 0;
}

s32 UnkStruct_02007bc4::func_02007a24() {
    return mUnk_558;
}

void UnkStruct_02007bc4::func_02007a30(s32 a) {
    if (mUnk_48c != 1) {
        mUnk_558 = a;
    }
}

s32 UnkStruct_02007bc4::func_02007a44(s32 a, s32 b, s32 c) {
    Vec3 v;
    v.x = a;
    v.y = b;
    v.z = c;
    vfunc_128(&v);
}

Unk02005450B **UnkStruct_02007bc4::func_02007a70() {
    return (Unk02005450B **) &mUnk_574;
}

void func_02007a80(Unk02003260G *a) {
    Unk02003260A *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_484) {
        func_01ff9620(p);
    }
}

void func_02007aa4(Unk02003260G *a) {
    Unk02003260A *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_484) {
        p->vfunc_118();
    }
}

void func_02007ad0(Unk02003260G *a) {
    Unk02003260A *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_484) {
        p->vfunc_114();
    }
}

void func_02007afc(Unk02003260G *a) {
    Unk02003260A *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_484) {
        func_02009b68(p);
    }
}

void func_02007b20(Unk02003260G *a) {
    Unk02003260A *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_484) {
        p->vfunc_10c();
    }
}

void func_02007b4c(Unk02003260G *a) {
    Unk02003260A *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_484) {
        p->vfunc_ac();
    }
    for (p = a->mUnk_00; p != 0; p = p->mUnk_484) {
        ((UnkStruct_02007bc4 *) p)->func_02008ae4();
    }
    for (p = a->mUnk_00; p != 0; p = p->mUnk_484) {
        p->vfunc_108();
    }
}
