#include "main/code_020079d4.h"
#include "main/code_0200f410.h"

#pragma thumb off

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

void func_02007b20(Unk02003260G *a) {
    Unk02003260A *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_484) {
        p->vfunc_10c();
    }
}

void func_02007afc(Unk02003260G *a) {
    Unk02003260A *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_484) {
        func_02009b68(p);
    }
}

void func_02007ad0(Unk02003260G *a) {
    Unk02003260A *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_484) {
        p->vfunc_114();
    }
}

void func_02007aa4(Unk02003260G *a) {
    Unk02003260A *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_484) {
        p->vfunc_118();
    }
}

void func_02007a80(Unk02003260G *a) {
    Unk02003260A *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_484) {
        DrawCharacterShadow(p);
    }
}

Unk02007048B **Player::func_020023fc() {
    return (Unk02007048B **) &mUnk_574;
}

void Player::func_02002458(s32 a, s32 b, s32 c) {
    Vec3 v;
    v.x = a;
    v.y = b;
    v.z = c;
    func_02002474(&v);
}

void Player::func_020022f8(s32 a) {
    if (mUnk_48c != 1) {
        mUnk_558 = a;
    }
}

s32 Player::func_020022f4() {
    return mUnk_558;
}

s32 Player::func_020022f0() {
    return 0;
}

s32 Player::func_020022e4() {
    return mUnk_48c == 2 ? mUnk_560 : -1;
}

s32 Player::func_020022cc() {
    return 0;
}

s32 Player::func_020022a4() {
    return mUnk_48c == 1 ? (s32) mUnk_554 : mUnk_55a;
}

s32 Player::func_02002290() {
    return mUnk_48c == 1 ? 1 : 2;
}
