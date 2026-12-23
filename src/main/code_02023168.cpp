#include "main/code_02023168.h"
#include "main/code_02023760.h"
#include "main/code_0206b98c.h"
#include "main/code_02026444.h"
#include "main/code_020222a8.h"
#include "main/code_0201f8d4.h"
#include "main/code_02007010.h"
#include "main/code_020070c8.h"
#include "main/code_02003260.h"
#include "main/code_020b132c.h"
#include "main/code_0206a390.h"
#include "main/code_0206efd8.h"
#include "main/code_02040018.h"
#include "main/code_02024a4c.h"
#include "main/code_02007818.h"
#include "main/code_02047210.h"

#pragma thumb off

void func_02023634(CaptureLine *a, Unk02003260A *b, s32 c, Vec3 *d, s32 e, s32 f) {
    Vec3 v = *d;
    Unk0206a318C t;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (IsEffectAlive(&a->mUnk_ddd8[i].mUnk_20) == 0) {
            SetEffectHandle(&t, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, c, 0, &v, 0, 0, 0xffff, 0, 0, 6));
            if (IsEffectAlive(&t) != 0) {
                a->mUnk_ddd8[i].mUnk_20.mUnk_00 = t.mUnk_00;
                a->mUnk_ddd8[i].mUnk_20.mUnk_04 = t.mUnk_04;
                a->mUnk_ddd8[i].mUnk_00 = 0;
                a->mUnk_ddd8[i].mUnk_0c = e;
                a->mUnk_ddd8[i].mUnk_10 = f;
                SetCharacterHandle(&a->mUnk_ddd8[i].mUnk_18, b);
                SetEffectViewCull(&t, 0);
            }
            break;
        }
    }
}

void func_0202360c(CaptureLine *a) {
    if (a->mUnk_e1f8 == 16) {
        func_02026444(a);
        func_02023590(a);
    }
}

void func_02023590(CaptureLine *a) {
    u32 v = a->mUnk_e200;
    switch (v) {
        case 60:
        case 120:
        case 180:
            a->mUnk_0178[1].func_v2(22);
            break;
        case 0:
            a->mUnk_0178[1].func_v2(13);
            break;
    }
}

void func_020232e0(CaptureLine *a, s32 b, s32 c, s32 d) {
    Vec3 v1;
    Vec3 v;
    Unk0206a318C t1;
    Unk0206a318C t2;
    Unk0206a318C t3;
    Unk0206a318C t4;
    s32 i;
    v = func_02024a4c_inline();
    func_020b1468(&v1, v.x + ((b + 8) << 9), 0, v.z + ((c + 3) << 9));
    switch (a->mUnk_e1f8) {
        case 9:
            if (d > 0x100000) {
                SetEffectHandle(
                    &t1, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x160, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            } else {
                SetEffectHandle(&t2,
                                SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x89, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            }
            break;
        case 11:
            SetEffectHandle(&t3,
                            SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x8b, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            break;
        case 13:
            RequestEffectFinishByIdOwner(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x8d, 0);
            for (i = 0; i < 10; i++) {
                a->mUnk_de78[i].mUnk_00 = 0;
            }
            SetEffectHandle(&t4,
                            SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x8d, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            func_02023c5c(a, b, c);
            break;
        case 7:
            func_02024d84(a, &v1);
            break;
    }
}

void func_02023168(CaptureLine *a) {
    s32 x = a->mUnk_4c84;
    s32 y = a->mUnk_4c86;
    if (a->mUnk_4c80 != 0 && a->mUnk_1000 >= 0) {
        if (a->mUnk_4c81 != 0) {
            a->mUnk_55c0.x = (x - 128) << 5;
            a->mUnk_55c0.y = (y - 96) << 5;
            a->mUnk_55cc.mUnk_84 &= ~1;
            SetBillboardPosition(&a->mUnk_55cc, &a->mUnk_55c0);
            SetBillboardDataAndRestart(&a->mUnk_55cc, a->mUnk_55cc.mUnk_2b8);
            a->mUnk_55cc.mUnk_80 = -0x8000;
            a->mUnk_5888.mUnk_84 &= ~1;
            SetBillboardPosition(&a->mUnk_5888, &a->mUnk_55c0);
            SetBillboardDataAndRestart(&a->mUnk_5888, a->mUnk_5888.mUnk_2b8);
            a->mUnk_5888.mUnk_80 = -0x8000;
        }
        Vec3 w;
        func_020b1468(&w, (x - 128) << 5, (y - 96) << 5, 0x400);
        SetBillboardPosition(&a->mUnk_55cc, &w);
        SetBillboardPosition(&a->mUnk_5888, &a->mUnk_55c0);
    } else if (a->mUnk_4c82 != 0) {
        a->mUnk_55cc.mUnk_84 |= 1;
        a->mUnk_5888.mUnk_84 |= 1;
    }
}
