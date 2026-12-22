#include "main/code_02037290.h"
#include "main/code_02041584.h"
#include "main/code_020414fc.h"
#include "main/code_020413cc.h"
#include "main/code_02042b4c.h"
#include "main/code_02041324.h"
#include "main/code_02042b68.h"
#include "main/code_02040d7c.h"
#include "main/code_02041714.h"
#include "main/code_02040018.h"
#include "main/code_0202d20c.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fe8c.h"
#include "main/code_02042d84.h"
#include "main/code_02044934.h"
#include "main/code_020446f0.h"
#include "main/code_0204487c.h"
#include "main/code_020020d4.h"
#include "main/code_02042e7c.h"

#pragma thumb on

void UnkStruct_020346f0::func_0203750c(Vec3 *b) {
    Vec3 d;
    Vec3 c;
    s32 e;
    s32 f;

    switch (mUnk_61a) {
        case 0:
            func_02040d7c(&c, this);
            d.x = c.x;
            d.y = c.y;
            d.z = c.z;
            mUnk_6c0 = func_0204487c(func_020414c8(&d));
            if (func_02041714() == 8) {
                mUnk_61a = 2;
            } else {
                mUnk_61a = 1;
            }
            break;
        case 1:
            e = func_02044728(mUnk_6bc, mUnk_6c0, 0x3243);
            if (e < 0) {
                e = -e;
            }
            if (e < 0x648) {
                func_0203fd6c(8);
                break;
            }
            f = mUnk_6bc;
            mUnk_6bc = func_0204487c(f + func_02044728(f, mUnk_6c0, func_02042b68()));
            func_020415bc();
            break;
        case 2:
            if (func_020020d4(&mUnk_2a8, mUnk_38)) {
                mUnk_6bc = mUnk_6c0;
                func_020415bc();
                func_0203fd6c(8);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02037400(Vec3 *b) {
    u32 c;

    switch (mUnk_61a) {
        case 0:
            mUnk_6c8 += mUnk_604;
            b->y = mUnk_6c8;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                func_02042e3c(1);
                mUnk_624 = 0;
                c = mUnk_4a8;
                if (c & 0x80) {
                    ((Unk0202d20cE *) &mUnk_4fc)->mUnk_00[0].func_v2(0x54);
                } else if (c & 0x40) {
                    ((Unk0202d20cE *) &mUnk_4fc)->mUnk_00[0].func_v2(0x40);
                }
                mUnk_61c = 10;
                mUnk_61a = 1;
            }
            break;
        case 1:
            if (mUnk_61c == 0) {
                if (mUnk_4a0 == 0) {
                    func_0203fe8c();
                    Vec3 *p = func_02044934();
                    mUnk_688 = p->x;
                    mUnk_68c = p->y;
                    mUnk_690 = p->z;
                    mUnk_653 = 1;
                    func_0203fd6c(3);
                } else {
                    func_0203fd6c(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_02037290(Vec3 *b) {
    s32 c;

    switch (mUnk_61a) {
        case 0:
            func_02041584();
            func_02042e7c();
            mUnk_6bc = func_020414fc();
            func_020415bc();
            if (mUnk_618 == 16 || mUnk_618 == 18) {
                if (mUnk_618 == 16) {
                    mUnk_6c8 = 0;
                } else {
                    mUnk_6c8 = 0x1000;
                }
                mUnk_6cc = func_020413e4(this, 0x1000);
                mUnk_710 = func_020413cc(this, 0x400);
            } else {
                mUnk_6c8 = func_02042b4c();
                mUnk_6cc = mUnk_604;
                mUnk_710 = func_02041324();
            }
            mUnk_61a = 1;
            break;
        case 1:
            b->y = mUnk_6c8;
            func_0203a91c(b, mUnk_710, mUnk_6bc);
            mUnk_6c8 += mUnk_6cc;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                func_02042e3c(1);
                mUnk_624 = 0;
                if (mUnk_618 == 18) {
                    mUnk_6c0 = func_02041540();
                    mUnk_61a = 2;
                } else {
                    func_0203fd6c(2);
                }
            }
            break;
        case 2:
            mUnk_6bc = mUnk_6c0;
            func_020415bc();
            c = func_02044728(mUnk_6bc, mUnk_6c0, 0x3243);
            if (c < 0) {
                c = -c;
            }
            if (c < 0x648) {
                func_0203fd6c(2);
            }
            break;
    }
}
