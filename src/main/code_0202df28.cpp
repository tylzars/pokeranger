#include "main/code_0202df28.h"
#include "main/code_0203ea1c.h"
#include "main/code_0203fd6c.h"
#include "main/code_020426a4.h"
#include "main/code_02065658.h"
#include "main/code_020b132c.h"
#include "main/code_02047210.h"
#include "main/code_020519cc.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_0202c42c.h"
#include "main/code_0200568c.h"
#include "itcm/code_01ffe930.h"
#include "main/code_02064a28.h"
#include "main/code_020654c4.h"
#include "main/code_02065610.h"
#include "main/code_020b1218.h"
#include "main/code_0202dc08.h"
#include "main/code_0202dee8.h"
#include "main/code_020346f0.h"
#include "main/code_0206549c.h"
#include "main/code_0202e1d0.h"
#include "main/code_0202decc.h"
#include "main/code_0202dea0.h"
#include "main/code_0202de84.h"
#include "main/code_0202de68.h"
#include "main/code_0202de3c.h"
#include "main/code_0202cb30.h"
#include "main/code_0202de20.h"
#include "main/code_0202de04.h"
#include "main/code_0202dbec.h"
#include "main/code_0202d20c.h"

#pragma thumb on

s32 Pokemon::func_02003e88(s32 a) {
    if (Character::func_02003e88(a) != 0) {
        return 1;
    }
    switch (mUnk_4a0) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            switch (mUnk_618) {
                case 100:
                case 109:
                case 110:
                case 111:
                case 112:
                case 113:
                    break;
                case 101:
                case 102:
                case 103:
                case 104:
                case 105:
                case 106:
                case 107:
                case 108:
                default:
                    if (data_020f18c8->vfunc_76(a, (UnkStruct_020346f0 *) this) != 0) {
                        return 1;
                    }
                    break;
            }
            break;
    }
    return 0;
}

void Pokemon::func_v2(CollCommon *a) {
    Vec3 v;
    Vec3 u;
    Vec3 w;
    switch (a->mUnk_04) {
        case 1:
        case 16:
        case 32:
        case 64:
            v = *a->vfunc_4();
            w = *vfunc_4();
            u = *func_020b141c(&w, &v);
            func_020b144c(&v, &u);
            if (func_020b1228(&v) == 0) {
                func_020b132c(&v);
                func_020b13b4(&v, 0x800);
                mUnk_370 = v.x;
                mUnk_374 = v.y;
                mUnk_378 = v.z;
            }
            break;
    }
}

s32 func_0202dfa0(UnkStruct_020346f0 *a) {
    s32 n;
    Unk0206549c *p;
    s32 f;
    UnkStruct_020346f0 *z;
    s32 y;
    u8 b;
    if ((a->mUnk_2bf & 1) == 0) {
        return 0;
    }
    if (a->mUnk_639 != 0) {
        return 0;
    }
    if (a->mUnk_4a0 == 3) {
        return 0;
    }
    n = 0;
    z = 0;
    y = 0;
    if (&data_020f44bc->mUnk_6f2c->mUnk_798 != 0) {
        for (p = data_020f44bc->mUnk_6f2c->mUnk_798.mUnk_00; p != 0; p = func_020655d8(p)) {
            if ((p->mUnk_44 & 1) != 0) {
                f = (((func_02007818(&p->mUnk_2c) != 0) ? ((UnkStruct_020346f0 *) p->mUnk_2c.mUnk_00) : (z)) == a)
                        ? (1)
                        : (y);
                b = p->mUnk_45;
                if (f != 0 && (b & 2) != 0 || f == 0 && (b & 4) != 0) {
                    func_02064e58((CollCommon *) ((u32 *) ((u8 *) a + 0x2b8)));
                    n++;
                    if (func_01ffea60(p, (u8 *) a + 0x2c0) != 0) {
                        func_02065610(p, (UnkStruct_02007bc4 *) a);
                        a->vfunc_83(p);
                    }
                }
            }
        }
    }
    return n;
}

void func_0202df94(UnkStruct_020346f0 *a, Unk0206549c *b) {
    a->func_0203ea1c(b->mUnk_48, (Unk020655e0 *) b);
}

void func_0202df28(UnkStruct_020346f0 *a, Unk020655e0 *b, UnkStruct_020346f0 *c) {
    if (c->vfunc_2() == 1) {
        if (func_02065658(b) == 29) {
            a->func_020426a4();
            Vec3 *v = c->vfunc_76();
            a->mUnk_688 = v->x;
            a->mUnk_68c = v->y;
            a->mUnk_690 = v->z;
            a->mUnk_653 = 1;
            a->mUnk_652 = 1;
            a->func_0203fd6c(3);
        }
    }
}

#pragma thumb off

void func_0202dedc(UnkStruct_020346f0 *a) {
    ((Pokemon *) a)->Pokemon::vfunc_14();
}

#pragma thumb off

int func_0202dec0(UnkStruct_020346f0 *a, s32 b, s32 c) {
    return ((Pokemon *) a)->Pokemon::func_v70(b, c);
}

#pragma thumb off

void func_0202de94(UnkStruct_020346f0 *a, Unk0202e094B *b) {
    ((Pokemon *) a)->Pokemon::func_v2((CollCommon *) b);
}

#pragma thumb off

void func_0202de78(UnkStruct_020346f0 *a) {
    ((Pokemon *) a)->Pokemon::vfunc_3();
}

#pragma thumb off

void func_0202de5c(UnkStruct_020346f0 *a) {
    ((Pokemon *) a)->Pokemon::vfunc_7();
}

#pragma thumb off

void func_0202de30(UnkStruct_020346f0 *a) {
    ((Pokemon *) a)->Pokemon::~Pokemon();
}

#pragma thumb off

extern "C" void _ZN7PokemonD0Ev(Pokemon *a);

void func_0202de14(UnkStruct_020346f0 *a) {
    _ZN7PokemonD0Ev((Pokemon *) a);
}
