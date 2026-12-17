#include "main/code_02023168.h"
#include "main/code_02023760.h"
#include "main/code_0206b98c.h"
#include "main/code_02026444.h"
#include "main/code_020222a8.h"
#include "main/code_02020000.h"
#include "main/code_02007010.h"
#include "main/code_020070c8.h"
#include "main/code_02003260.h"
#include "main/code_020b132c.h"
#include "main/code_0206a390.h"
#include "main/code_0206efd8.h"
#include "main/code_02040018.h"
#include "main/code_02024a4c.h"

#pragma thumb off

void func_02023634(Unk02022808 *a, Unk02003260A *b, s32 c, Vec3 *d, s32 e, s32 f) {
    Vec3 v = *d;
    Unk020655e0C t;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (func_0206efd8(&a->mUnk_ddd8[i].mUnk_20) == 0) {
            func_0206f048((Unk0206a318C *) &t,
                          func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, c, 0, &v, 0, 0, 0xffff, 0, 0, 6));
            if (func_0206efd8(&t) != 0) {
                a->mUnk_ddd8[i].mUnk_20.mUnk_00 = t.mUnk_00;
                a->mUnk_ddd8[i].mUnk_20.mUnk_04 = t.mUnk_04;
                a->mUnk_ddd8[i].mUnk_00 = 0;
                a->mUnk_ddd8[i].mUnk_0c = e;
                a->mUnk_ddd8[i].mUnk_10 = f;
                func_02007830(&a->mUnk_ddd8[i].mUnk_18, b);
                func_0206e8b8(&t, 0);
            }
            break;
        }
    }
}

void func_0202360c(Unk02022808 *a) {
    if (a->mUnk_e1f8 == 16) {
        func_02026444(a);
        func_02023590(a);
    }
}

void func_02023590(Unk02022808 *a) {
    u32 v = a->mUnk_e200;
    switch (v) {
        case 60:
        case 120:
        case 180:
            a->mUnk_0198.vfunc_08(22);
            break;
        case 0:
            a->mUnk_0198.vfunc_08(13);
            break;
    }
}

// non-matching: size, frame: 0x24 bytes smaller (sub sp, #68 vs #92); the 12-byte member at offset 0x19ec is loaded by
// field (ldr at +0x2c, +0x34) where the other side has ldm/stm into a stack slot and two ldr from that slot, and the
// stores of the zero Vec3 followed by ldm/stm are missing; 51 words
void func_020232e0(Unk02022808 *a, s32 b, s32 c, s32 d) {
    Vec3 v;
    Vec3 v1;
    Unk0206a318C t1;
    Unk0206a318C t2;
    Unk0206a318C t3;
    Unk0206a318C t4;
    s32 i;
    UnkStruct_020f44bc_2 *p = data_020f44bc->mUnk_6f2c;
    if (p != 0) {
        v = p->mUnk_19ec;
    } else {
        Vec3 z = {0, 0, 0};
        v = z;
    }
    func_020b1468(&v1, v.x + ((b + 8) << 9), 0, v.z + ((c + 3) << 9));
    switch (a->mUnk_e1f8) {
        case 7:
            func_02024d84(a, &v1);
            break;
        case 9:
            if (d > 0x100000) {
                func_0206f048(
                    &t1, func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x160, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            } else {
                func_0206f048(&t2,
                              func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x89, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            }
            break;
        case 11:
            func_0206f048(&t3,
                          func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x8b, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            break;
        case 13:
            func_0206bbec(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x8d, 0);
            for (i = 0; i < 10; i++) {
                a->mUnk_de78[i].mUnk_00 = 0;
            }
            func_0206f048(&t4,
                          func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x8d, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            func_02023c5c(a, b, c);
            break;
    }
}

void func_02023168(Unk02022808 *a) {
    s32 x = a->mUnk_4c84;
    s32 y = a->mUnk_4c86;
    if (a->mUnk_4c80 != 0 && a->mUnk_1000 >= 0) {
        if (a->mUnk_4c81 != 0) {
            a->mUnk_55c0.x = (x - 128) << 5;
            a->mUnk_55c0.y = (y - 96) << 5;
            a->mUnk_55cc.mUnk_84 &= ~1;
            func_0200702c(&a->mUnk_55cc, &a->mUnk_55c0);
            func_020070c8(&a->mUnk_55cc, a->mUnk_5884);
            a->mUnk_55cc.mUnk_80 = -0x8000;
            a->mUnk_5888.mUnk_84 &= ~1;
            func_0200702c(&a->mUnk_5888, &a->mUnk_55c0);
            func_020070c8(&a->mUnk_5888, a->mUnk_5b40);
            a->mUnk_5888.mUnk_80 = -0x8000;
        }
        Vec3 w;
        func_020b1468(&w, (x - 128) << 5, (y - 96) << 5, 0x400);
        func_0200702c(&a->mUnk_55cc, &w);
        func_0200702c(&a->mUnk_5888, &a->mUnk_55c0);
    } else if (a->mUnk_4c82 != 0) {
        a->mUnk_55cc.mUnk_84 |= 1;
        a->mUnk_5888.mUnk_84 |= 1;
    }
}
