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

void func_02037290(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 c;

    switch (a->mUnk_61a) {
        case 0:
            func_02041584(a);
            func_02042e7c(a);
            a->mUnk_6bc = func_020414fc(a);
            func_020415bc(a);
            if (a->mUnk_618 == 16 || a->mUnk_618 == 18) {
                if (a->mUnk_618 == 16) {
                    a->mUnk_6c8 = 0;
                } else {
                    a->mUnk_6c8 = 0x1000;
                }
                a->mUnk_6cc = func_020413e4(a, 0x1000);
                a->mUnk_710 = func_020413cc(a, 0x400);
            } else {
                a->mUnk_6c8 = func_02042b4c(a);
                a->mUnk_6cc = a->mUnk_604;
                a->mUnk_710 = func_02041324(a);
            }
            a->mUnk_61a = 1;
            break;
        case 1:
            b->y = a->mUnk_6c8;
            func_0203a91c(a, b, a->mUnk_710, a->mUnk_6bc);
            a->mUnk_6c8 += a->mUnk_6cc;
            if (b->y + a->vfunc_76()->y < 0) {
                b->y = -a->vfunc_76()->y;
                func_02042e3c(a, 1);
                a->mUnk_624 = 0;
                if (a->mUnk_618 == 18) {
                    a->mUnk_6c0 = func_02041540(a);
                    a->mUnk_61a = 2;
                } else {
                    func_0203fd6c(a, 2);
                }
            }
            break;
        case 2:
            a->mUnk_6bc = a->mUnk_6c0;
            func_020415bc(a);
            c = func_02044728(a->mUnk_6bc, a->mUnk_6c0, 0x3243);
            if (c < 0) {
                c = -c;
            }
            if (c < 0x648) {
                func_0203fd6c(a, 2);
            }
            break;
    }
}

void func_02037400(UnkStruct_020346f0 *a, Vec3 *b) {
    u32 c;

    switch (a->mUnk_61a) {
        case 0:
            a->mUnk_6c8 += a->mUnk_604;
            b->y = a->mUnk_6c8;
            if (b->y + a->vfunc_76()->y < 0) {
                b->y = -a->vfunc_76()->y;
                func_02042e3c(a, 1);
                a->mUnk_624 = 0;
                c = a->mUnk_4a8;
                if (c & 0x80) {
                    ((Unk0202d20cE *) &a->mUnk_4fc)->mUnk_00[0].func_v2(0x54);
                } else if (c & 0x40) {
                    ((Unk0202d20cE *) &a->mUnk_4fc)->mUnk_00[0].func_v2(0x40);
                }
                a->mUnk_61c = 10;
                a->mUnk_61a = 1;
            }
            break;
        case 1:
            if (a->mUnk_61c == 0) {
                if (a->mUnk_4a0 == 0) {
                    func_0203fe8c(a);
                    Vec3 *p = func_02044934();
                    a->mUnk_688 = p->x;
                    a->mUnk_68c = p->y;
                    a->mUnk_690 = p->z;
                    a->mUnk_653 = 1;
                    func_0203fd6c(a, 3);
                } else {
                    func_0203fd6c(a, 2);
                }
            }
            break;
    }
}

void func_0203750c(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 d;
    Vec3 c;
    s32 e;
    s32 f;

    switch (a->mUnk_61a) {
        case 0:
            func_02040d7c(&c, a);
            d.x = c.x;
            d.y = c.y;
            d.z = c.z;
            a->mUnk_6c0 = func_0204487c(func_020414c8(a, &d));
            if (func_02041714(a) == 8) {
                a->mUnk_61a = 2;
            } else {
                a->mUnk_61a = 1;
            }
            break;
        case 1:
            e = func_02044728(a->mUnk_6bc, a->mUnk_6c0, 0x3243);
            if (e < 0) {
                e = -e;
            }
            if (e < 0x648) {
                func_0203fd6c(a, 8);
                break;
            }
            f = a->mUnk_6bc;
            a->mUnk_6bc = func_0204487c(f + func_02044728(f, a->mUnk_6c0, func_02042b68(a)));
            func_020415bc(a);
            break;
        case 2:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38)) {
                a->mUnk_6bc = a->mUnk_6c0;
                func_020415bc(a);
                func_0203fd6c(a, 8);
            }
            break;
    }
}
