#include "main/code_02043e5c.h"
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
#include "main/code_02047210.h"

#pragma thumb on

void UnkStruct_020346f0::func_02044160() {
    if (mUnk_639 != 0) {
        return;
    }
    if (mUnk_63d == 0) {
        return;
    }
    switch (vfunc_4()) {
        case 8:
            if (mUnk_618 == 0x5f) {
                return;
            }
            mUnk_640 = 0;
            func_0203e94c();
            func_0202cd68(this, 6);
            func_0203fd6c(0x5f);
            return;
        case 0xdb:
            if (vfunc_76()->y != 0) {
                return;
            }
            mUnk_640 = 0;
            func_0203e94c();
            mUnk_6f0 = func_02044ab4(0x3c) + 0x258;
            mUnk_623 = 1;
    }
}

void UnkStruct_020346f0::func_02044148(s32 b) {
    if (mUnk_639 == 0) {
        mUnk_63f = b;
    }
}

void UnkStruct_020346f0::func_020440e4() {
    mUnk_718++;
    mUnk_71c++;
    if (mUnk_718 > mUnk_720) {
        mUnk_720 = mUnk_718;
    }
    if (func_02044044() >= 100) {
        if (mUnk_718 <= 1) {
            mUnk_728 = 1;
        } else {
            mUnk_728++;
        }
    } else {
        mUnk_728 = 0;
    }
}

int UnkStruct_020346f0::func_020440b8() {
    switch (mUnk_618) {
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x12:
            return 0;
    }
    return 1;
}

int UnkStruct_020346f0::func_020440a4() {
    if (mUnk_618 == 0x65) {
        return 1;
    }
    return 0;
}

int UnkStruct_020346f0::func_02044090() {
    if (mUnk_618 == 1) {
        return 1;
    }
    return 0;
}

s32 UnkStruct_020346f0::func_02044070() {
    if ((mUnk_4a8 & 0x10) != 0) {
        return 1;
    }
    return mUnk_66a;
}

s32 UnkStruct_020346f0::func_02044064() {
    return mUnk_66a;
}

s32 UnkStruct_020346f0::func_02044060() {
    return 0;
}

int UnkStruct_020346f0::func_02044044() {
    if ((s32) mUnk_63d >= (s32) mUnk_63e) {
        return 100;
    }
    return 0;
}

s32 UnkStruct_020346f0::func_02044038() {
    return mUnk_4b8->mUnk_1f;
}

void UnkStruct_020346f0::func_02043fbc() {
    Vec3 v;
    Vec3 *p = vfunc_80();
    v.x = p->x;
    v.y = p->y;
    v.z = p->z;
    Unk0206a318C q;
    s32 r1;
    if (func_02042e0c() != 0) {
        r1 = 0xeb;
    } else if (func_02042e24() != 0) {
        r1 = 0xe9;
    } else {
        r1 = 0xea;
    }
    func_0206f048(&q, func_0206a390((u8 *) data_020f44bc->mUnk_6f2c + 0x19b0, r1, 0, &v, 0, 0, 0xffff, 0, 0, 6));
}

int UnkStruct_020346f0::func_02043f8c() {
    u8 r5;
    if (func_0203fdf4() != 0) {
        return 0;
    }
    r5 = mUnk_63f;
    if (func_02044044() > r5) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02043e5c() {
    if ((s32) mUnk_640 > 0) {
        return;
    }
    if ((mUnk_4a8 & 0x10) != 0) {
        return;
    }
    if (mUnk_66a != 0) {
        return;
    }
    if (func_0203d5a4(this) != 0) {
        return;
    }
    switch (mUnk_618) {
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
    if (vfunc_4() == 0xdb) {
        if (vfunc_76()->y == 0) {
            return;
        }
    }
    mUnk_640 = 1;
}
