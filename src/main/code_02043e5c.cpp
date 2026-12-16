#include "main/code_02043e5c.h"
#include "main/unk_types.h"
#include "main/code_0202cb30.h"
#include "main/code_0203ce74.h"
#include "main/code_0203e94c.h"
#include "main/code_0203f27c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fdf4.h"
#include "main/code_02003260.h"
#include "main/code_02042d84.h"
#include "main/code_02044ab4.h"
#include "main/code_0206a390.h"

#pragma thumb on

void func_02043e5c(UnkStruct_020346f0 *a) {
    if ((s32) a->mUnk_640 > 0) {
        return;
    }
    if ((a->mUnk_4a8 & 0x10) != 0) {
        return;
    }
    if (a->mUnk_66a != 0) {
        return;
    }
    if (func_0203d5a4(a) != 0) {
        return;
    }
    switch (a->mUnk_618) {
        case 8:
        case 9:
        case 10:
        case 11:
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x13:
        case 0x16:
        case 0x18:
        case 0x22:
        case 0x23:
        case 0x25:
        case 0x27:
        case 0x2c:
        case 0x2d:
        case 0x2e:
        case 0x2f:
        case 0x30:
        case 0x31:
        case 0x34:
        case 0x35:
        case 0x38:
        case 0x39:
        case 0x3a:
        case 0x3b:
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4a:
        case 0x57:
        case 0x58:
        case 0x59:
        case 0x5a:
        case 0x5b:
        case 0x5c:
        case 0x5d:
        case 0x5e:
        case 0x5f:
        case 0x60:
        case 0x61:
        case 0x62:
            return;
    }
    if (a->vfunc_4() == 0xdb) {
        if (a->vfunc_76()->y == 0) {
            return;
        }
    }
    a->mUnk_640 = 1;
}

int func_02043f8c(UnkStruct_020346f0 *a) {
    u8 r5;
    if (func_0203fdf4(a) != 0) {
        return 0;
    }
    r5 = a->mUnk_63f;
    if (func_02044044(a) > r5) {
        return 1;
    }
    return 0;
}

void func_02043fbc(UnkStruct_020346f0 *a) {
    Vec3 v;
    Vec3 *p = a->vfunc_80();
    v.x = p->x;
    v.y = p->y;
    v.z = p->z;
    Unk0206a318C q;
    s32 r1;
    if (func_02042e0c(a) != 0) {
        r1 = 0xeb;
    } else if (func_02042e24(a) != 0) {
        r1 = 0xe9;
    } else {
        r1 = 0xea;
    }
    func_0206f048(&q, func_0206a390((u8 *) data_020f44bc->mUnk_6f2c + 0x19b0, r1, 0, &v, 0, 0, 0xffff, 0, 0, 6));
}

s32 func_02044038(UnkStruct_020346f0 *a) {
    return a->mUnk_4b8->mUnk_1f;
}

int func_02044044(UnkStruct_020346f0 *a) {
    if ((s32) a->mUnk_63d >= (s32) a->mUnk_63e) {
        return 100;
    }
    return 0;
}

s32 func_02044060(UnkStruct_020346f0 *a) {
    return 0;
}

s32 func_02044064(UnkStruct_020346f0 *a) {
    return a->mUnk_66a;
}

s32 func_02044070(UnkStruct_020346f0 *a) {
    if ((a->mUnk_4a8 & 0x10) != 0) {
        return 1;
    }
    return a->mUnk_66a;
}

int func_02044090(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 == 1) {
        return 1;
    }
    return 0;
}

int func_020440a4(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 == 0x65) {
        return 1;
    }
    return 0;
}

int func_020440b8(UnkStruct_020346f0 *a) {
    switch (a->mUnk_618) {
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x12:
            return 0;
    }
    return 1;
}

void func_020440e4(UnkStruct_020346f0 *a) {
    a->mUnk_718++;
    a->mUnk_71c++;
    if (a->mUnk_718 > a->mUnk_720) {
        a->mUnk_720 = a->mUnk_718;
    }
    if (func_02044044(a) >= 100) {
        if (a->mUnk_718 <= 1) {
            a->mUnk_728 = 1;
        } else {
            a->mUnk_728++;
        }
    } else {
        a->mUnk_728 = 0;
    }
}

void func_02044148(UnkStruct_020346f0 *a, s32 b) {
    if (a->mUnk_639 == 0) {
        a->mUnk_63f = b;
    }
}

void func_02044160(UnkStruct_020346f0 *a) {
    if (a->mUnk_639 != 0) {
        return;
    }
    if (a->mUnk_63d == 0) {
        return;
    }
    switch (a->vfunc_4()) {
        case 8:
            if (a->mUnk_618 == 0x5f) {
                return;
            }
            a->mUnk_640 = 0;
            func_0203e94c(a);
            func_0202cd68(a, 6);
            func_0203fd6c(a, 0x5f);
            return;
        case 0xdb:
            if (a->vfunc_76()->y != 0) {
                return;
            }
            a->mUnk_640 = 0;
            func_0203e94c(a);
            a->mUnk_6f0 = func_02044ab4(0x3c) + 0x258;
            a->mUnk_623 = 1;
    }
}
