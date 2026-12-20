#include "main/code_020438f4.h"
#include "main/code_0202d20c.h"
#include "main/code_02007818.h"
#include "main/code_02040018.h"
#include "main/code_0202cb30.h"
#include "main/code_02040fe0.h"
#include "main/code_02041624.h"
#include "main/code_02041724.h"
#include "main/code_02041d88.h"
#include "main/code_02042acc.h"
#include "main/code_02042d84.h"
#include "main/code_02042e7c.h"
#include "main/code_02044000.h"
#include "main/code_02044844.h"
#include "main/code_020415d8.h"
#include "main/code_0203e94c.h"
#include "main/code_0203f27c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0205675c.h"
#include "main/code_02007bc4.h"

#pragma thumb on

int func_02043d10(UnkStruct_020346f0 *a) {
    if (a->mUnk_4a0 == 0) {
        return a->mUnk_4b8->mUnk_2c->mUnk_1a * 0x47;
    }
    if (a->mUnk_4a0 == 2) {
        return a->mUnk_4b8->mUnk_30->mUnk_1f * 0x47;
    }
    return 0;
}

int func_02043cf8(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 == 0 || a->mUnk_618 == 0x15) {
        return 0;
    }
    return 1;
}

int func_02043cc0(UnkStruct_020346f0 *a) {
    if (a->mUnk_626 != 0 && a->mUnk_65d != 0) {
        return 1;
    }
    if (a->mUnk_665 != 0 && (a->mUnk_8c & 1) != 0) {
        return 1;
    }
    return 0;
}

void func_02043cb4(UnkStruct_020346f0 *a) {
    a->mUnk_622 = 1;
}

void func_02043c7c(UnkStruct_020346f0 *a) {
    a->mUnk_622 = 0;
    s32 b = a->mUnk_682;
    if (b < 240) {
        a->mUnk_682 = 240;
    }
    if (a->mUnk_4a4 == 9) {
        func_02041724(a, 0);
    }
}

int func_02043c60(UnkStruct_020346f0 *a) {
    if (a->vfunc_36()) {
        return func_02043c40(a);
    }
    return 0;
}

int func_02043c40(UnkStruct_020346f0 *a) {
    return a->mUnk_70a + (a->mUnk_4b8->mUnk_1a + a->mUnk_70c);
}

int func_02043c00(UnkStruct_020346f0 *a, Unk02003260A *b) {
    if (a->mUnk_4a0 == 1) {
        func_02007830((Unk02003260G *) &a->mUnk_608, b);
        func_02040fe0(a, 0);
        a->mUnk_65c = 1;
        func_0203fd6c(a, 0x4f);
        return 1;
    }
    return 0;
}

int func_02043bcc(UnkStruct_020346f0 *a, s32 b) {
    if (a->mUnk_4a0 == 1) {
        func_020448d8(a->vfunc_13(), a);
        func_02042e3c(a, 0);
        func_0203fd6c(a, 0x1f);
        return 1;
    }
    return 0;
}

void func_02043ba8(UnkStruct_020346f0 *a) {
    if (a->mUnk_4a0 == 1) {
        func_02007830((Unk02003260G *) &a->mUnk_608, 0);
    }
}

void func_02043b6c(UnkStruct_020346f0 *a, Unk02003260A *b) {
    if (a->mUnk_4a0 != 1) {
        a->mUnk_65b = 0;
        func_02007830((Unk02003260G *) &a->mUnk_608, b);
        if (a->mUnk_618 != 0x1e) {
            func_0203fd6c(a, 0x1e);
        }
    }
}

void func_02043b2c(UnkStruct_020346f0 *a) {
    if (a->mUnk_4e8 != 0) {
        func_02041624(a, 0);
        a->mUnk_6bc = func_02044844(func_020415d8(a));
        func_02041724(a, 0xb);
        func_02042e7c(a);
        func_0203fd6c(a, 0x2a);
    }
}

void func_02043af4(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 10) {
        if (a->mUnk_4dc != 0) {
            func_02041724(a, 8);
        }
        a->mUnk_640 = 0;
        func_0203fd6c(a, 10);
    }
}

void func_02043a78(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 c;
    s32 d;
    Vec3 e;
    switch (a->mUnk_618) {
        case 3:
        case 4:
            a->mUnk_669 = 1;
            a->mUnk_710 = 0;
            func_0203fd6c(a, 0x16);
            if (func_02040868(a, &e, &c, &d) != 0) {
                a->mUnk_688 = e.x;
                a->mUnk_68c = e.y;
                a->mUnk_690 = e.z;
            } else {
                a->mUnk_688 = b->x;
                a->mUnk_68c = b->y;
                a->mUnk_690 = b->z;
            }
            break;
    }
}

void func_02043a2c(UnkStruct_020346f0 *a) {
    if (a->mUnk_632 != 0) {
        a->mUnk_632 = 0;
        func_02041d88(a);
        a->mUnk_41f = 2;
    }
    func_02042acc(a);
    func_0203e94c(a);
    a->mUnk_2be = 0;
    func_02042e3c(a, 0);
    func_0203fd6c(a, 0x1f);
}

void func_020439cc(UnkStruct_020346f0 *a) {
    UnkStruct_020346f0 *b;
    for (b = a->mUnk_48c->mUnk_00; b != 0; b = b->mUnk_490) {
        if (b != a && (b->mUnk_418 & 0x10) != 0 && b->mUnk_4a0 == 2) {
            if (a->vfunc_4() == 0x52) {
                func_0202cd68(a, 0x51);
            }
            b->mUnk_66d = 1;
        }
    }
}

int func_0204399c(UnkStruct_020346f0 *a, Unk02003260A *b) {
    func_02007830((Unk02003260G *) &a->mUnk_608, b);
    a->mUnk_2be = 0;
    func_02041724(a, 5);
    func_0203fd6c(a, 0x4e);
    return 1;
}

// non-matching: frame, regs, order: the loads from the stack at +0x32..+0x36 are batched before the stores at
// +0x3a..+0x42; sequential load/store pairs are needed
int func_020438f4(UnkStruct_020346f0 *a, Unk02003260A *b) {
    Vec3 c;
    if (a->mUnk_618 == 0x4c && a->mUnk_61a == 1) {
        func_02007830((Unk02003260G *) &a->mUnk_608, b);
        c = func_0205675c(&a->mUnk_2f8, a->vfunc_10());
        a->mUnk_688 = c.x;
        a->mUnk_68c = c.y;
        a->mUnk_690 = c.z;
        a->mUnk_2be = 0;
        if (a->mUnk_4e4 != 0) {
            func_02041724(a, 10);
        } else {
            func_02041724(a, 5);
        }
        ((Unk0202d20cE *) &a->mUnk_4fc)->mUnk_00[0].func_v2(0x41);
        a->mUnk_61a = 2;
        return 1;
    }
    return 0;
}
