#include "main/code_02007610.h"
#include "main/code_02007818.h"

#pragma thumb on

s32 func_02007610(Unk02003260G *a) {
    if (func_02007818(a) == 0 || a->mUnk_00->vfunc_b0() != 0) {
        return 1;
    }
    return 0;
}

void func_02007634(Unk02003260G *a, s32 b) {
    if (func_02007818(a) != 0) {
        a->mUnk_00->mUnk_34 = b;
    }
}

void func_02007650(Unk02003260G *a, s32 b) {
    if (func_02007818(a) != 0) {
        Unk02003260A *p = a->mUnk_00;
        if (b != 0) {
            p->mUnk_418 |= 0x80;
        } else {
            p->mUnk_418 &= ~0x80;
        }
    }
}

void func_02007688(Unk02003260G *a, s32 b) {
    if (func_02007818(a) != 0) {
        Unk02003260A *p = a->mUnk_00;
        if (b != 0) {
            p->mUnk_418 |= 0x40;
        } else {
            p->mUnk_418 &= ~0x40;
        }
    }
}

void func_020076c0(Unk02003260G *a, s32 b) {
    if (func_02007818(a) != 0) {
        Unk02003260A *p = a->mUnk_00;
        if (b != 0) {
            p->mUnk_418 |= 0x20;
        } else {
            p->mUnk_418 &= ~0x20;
        }
    }
}

s32 func_020076f8(Unk02003260G *a) {
    return a->mUnk_00->vfunc_30();
}

s32 func_02007708(Unk02003260G *a) {
    return a->mUnk_00->vfunc_78();
}

void func_02007718(Unk02003260G *a) {
    a->mUnk_00->vfunc_70();
}

s32 func_02007728(Unk02003260G *a) {
    return a->mUnk_00->vfunc_64();
}

s32 func_02007738(Unk02003260G *a) {
    return a->mUnk_00->vfunc_60();
}

void func_02007748(Unk02003260G *a, s32 b, s32 c, s32 d) {
    a->mUnk_00->vfunc_6c(b, c, d);
}

void func_02007754(Unk02003260G *a) {
    a->mUnk_00->vfunc_58();
}

void func_02007764(Unk02003260G *a) {
    a->mUnk_00->vfunc_54();
}

s32 func_02007774(Unk02003260G *a) {
    return a->mUnk_00->vfunc_50();
}

void func_02007784(Unk02003260G *a, s32 b, s32 c) {
    a->mUnk_00->vfunc_4c(b, c);
}

void func_02007794(Unk02003260G *a) {
    a->mUnk_00->vfunc_84();
}

s32 func_020077a8(Unk02003260G *a) {
    return a->mUnk_00->vfunc_48();
}

s32 func_020077b8(Unk02003260G *a) {
    return a->mUnk_00->vfunc_44();
}
