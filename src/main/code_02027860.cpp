#include "main/code_02027860.h"
#include "main/code_02022808.h"
#include "main/code_02027124.h"
#include "main/code_02027f94.h"
#include "main/code_02053f40.h"
#include "main/code_02002970.h"
#include "main/code_0206facc.h"
#include "main/code_020b6494.h"
#include "main/code_020b6480.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020b46d8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b20e8.h"
#include "main/code_020b5f7c.h"
#include "main/code_020b5fcc.h"
#include "main/code_020b62ac.h"
#include "main/code_020b494c.h"
#include "main/code_020b132c.h"
#include "main/code_02006fb8.h"
#include "main/code_02007010.h"
#include "main/code_020070c8.h"
#include "main/code_02066774.h"
#include "main/code_0206450c.h"
#include "main/code_02006e80.h"
#include "main/code_02028004.h"
#include "main/code_020200e8.h"
#include "main/code_02064494.h"
#include "registers.h"
#include "code_020d3510.h"
#include "code_020d339c.h"

#pragma thumb on

// non-matching: size: 20 bytes larger; cmp r7, #0 / beq before each of the member constructor calls vs no cmp;
// the zero-store loops: the pointer registers r2 and r3 swapped, the start address recomputed vs kept; str r7, [sp, #0]
// twice at the call after the loop over data_020e62dc vs ldr r0, [sp, #8] then two str
Unk02022808 *func_02027860(Unk02022808 *a) {
    Vec3 v2;
    Vec3 v3;
    Unk020b4f84 u;
    Vec3 v0;
    Vec3 v1;
    Vec3 v4;
    char s[32];
    FSFile f;
    UnkStruct_020b4d5c *c;
    Unk02022808M *m;
    Unk02022808N *n;
    Unk02027124B *p;
    Unk02026ff0B *q;
    Unk02022808L *l;
    Unk02022808H *h;
    Unk02022808J *j;
    Unk020655e0C *k;
    s32 i;
    *(void **) a = data_020e62d4;
    c = new ((void *) &a->mUnk_0004) UnkStruct_020b4d5c;
    a->mUnk_48 = 0;
    func_020dab14((u8 *) a->mUnk_0094, 0x13, 0xc, (void (*)(void *)) func_020b6494, (void (*)(void *)) func_020b6480);
    func_020dab14(a->mUnk_0178, 4, 0x20, (void (*)(void *)) func_02013910, (void (*)(void *)) func_02002970);
    new ((void *) &a->mUnk_01f8) UnkStruct_0206facc;
    a->mUnk_1000 = -1;
    a->mUnk_1004 = -1;
    a->mUnk_1008 = 0;
    a->mUnk_100c = 0xb000;
    a->mUnk_1010 = 100;
    a->mUnk_4c78 = 0;
    a->mUnk_4c7c = 5;
    a->mUnk_4c80 = 0;
    a->mUnk_4c81 = 0;
    a->mUnk_4c82 = 0;
    a->mUnk_4c83 = 0;
    a->mUnk_4c88 = 0;
    a->mUnk_4c8c = 0;
    a->mUnk_4c90 = 0;
    a->mUnk_4c94 = 0;
    a->mUnk_4c98 = 0;
    a->mUnk_4c9c = 0;
    func_020b1468(&a->mUnk_4ca0, 0, 0, 0);
    func_020b1468(&a->mUnk_4cac, 0, 0, 0);
    q = a->mUnk_4cb8;
    do {
        q->mUnk_00.mUnk_00 = 0;
        q++;
    } while (q != a->mUnk_4d30);
    q = a->mUnk_4d30;
    do {
        q->mUnk_00.mUnk_00 = 0;
        q++;
    } while (q != &a->mUnk_4d30[10]);
    a->mUnk_4da8 = 0;
    a->mUnk_4dac = 0;
    a->mUnk_4db0 = 0;
    a->mUnk_4db4 = 0;
    a->mUnk_4dbc = 0;
    func_020b1468(&a->mUnk_55c0, 0, 0, 0x400);
    m = (Unk02022808M *) new ((void *) &a->mUnk_55cc) UnkStruct_02066b4c((const void *) 0x898, 0);
    *(void **) m = data_020e639c;
    func_020b62ac((Unk020b62ac *) func_02006fb8((Unk02006fb8 *) m), 0x2800, 0x200);
    func_020669d8(m, 0x15);
    func_020669d0(m, 0x1e);
    sprintf(s, data_020e6414, data_020e3ec4[0]);
    p = (Unk02027124B *) m->mUnk_2b0->mUnk_00;
    func_02064494();
    if (p) {
        p->mUnk_52 |= 1;
    }
    func_02066aa8(m, s);
    p = (Unk02027124B *) m->mUnk_2b0->mUnk_00;
    func_02064494();
    if (p) {
        p->mUnk_52 &= ~1;
    }
    a->mUnk_5884 = func_02066a98(m, data_020e6404);
    func_020070c8(m, a->mUnk_5884);
    func_020b1468(&v0, 0, 0, 0x800);
    func_0200702c(m, &v0);
    n = (Unk02022808N *) new ((void *) &a->mUnk_5888) UnkStruct_02066b4c(data_020e63f8);
    *(void **) n = data_020e636c;
    func_02006fb8((Unk02006fb8 *) n)->mUnk_00 |= 0x20;
    func_020669d8(n, 0x15);
    func_020669d0(n, 0x1e);
    a->mUnk_5b40 = func_02066a98(n, data_020e63e8);
    a->mUnk_5b44 = func_02066a98(n, data_020e63dc);
    func_020070c8(n, a->mUnk_5b40);
    func_020b1468(&v1, 0, 0, 0x800);
    func_0200702c(n, &v1);
    func_02028b1c(&a->mUnk_5b48);
    a->mUnk_dd48 = 0;
    a->mUnk_dd4c = 0;
    func_020b1468((Vec3 *) &a->mUnk_dd50, -100, -100, 0);
    a->mUnk_dd5c = 0;
    l = a->mUnk_dd60;
    do {
        l->mUnk_08.x = l->mUnk_08.y = l->mUnk_08.z = 0;
        l->mUnk_14.mUnk_00 = 0;
        l->mUnk_14.mUnk_04 = 0;
        l++;
    } while (l != (Unk02022808L *) &a->mUnk_ddd0);
    a->mUnk_ddd0.mUnk_00 = 0;
    a->mUnk_ddd0.mUnk_04 = 0;
    h = a->mUnk_ddd8;
    do {
        h->mUnk_18.mUnk_00 = 0;
        h->mUnk_20.mUnk_00 = 0;
        h->mUnk_20.mUnk_04 = 0;
        h++;
    } while (h != (Unk02022808H *) a->mUnk_de78);
    j = a->mUnk_df40;
    do {
        j->mUnk_04.mUnk_00 = 0;
        j->mUnk_04.mUnk_04 = 0;
        j++;
    } while (j != a->mUnk_dfa0);
    j = a->mUnk_dfa0;
    do {
        j->mUnk_04.mUnk_00 = 0;
        j->mUnk_04.mUnk_04 = 0;
        j++;
    } while (j != a->mUnk_e018);
    j = a->mUnk_e018;
    do {
        j->mUnk_04.mUnk_00 = 0;
        j->mUnk_04.mUnk_04 = 0;
        j++;
    } while (j != a->mUnk_e078);
    j = a->mUnk_e078;
    do {
        j->mUnk_04.mUnk_00 = 0;
        j->mUnk_04.mUnk_04 = 0;
        j++;
    } while (j != a->mUnk_e0f0);
    j = a->mUnk_e0f0;
    do {
        j->mUnk_04.mUnk_00 = 0;
        j->mUnk_04.mUnk_04 = 0;
        j++;
    } while (j != (Unk02022808J *) a->mUnk_e138);
    k = a->mUnk_e138;
    do {
        k->mUnk_00 = 0;
        k->mUnk_04 = 0;
        k++;
    } while (k != a->mUnk_e168);
    k = a->mUnk_e168;
    do {
        k->mUnk_00 = 0;
        k->mUnk_04 = 0;
        k++;
    } while (k != a->mUnk_e198);
    k = a->mUnk_e198;
    do {
        k->mUnk_00 = 0;
        k->mUnk_04 = 0;
        k++;
    } while (k != (Unk020655e0C *) &a->mUnk_e1c8);
    a->mUnk_e1c8 = 0;
    a->mUnk_e1cc = 0;
    a->mUnk_e1d0 = 0;
    a->mUnk_e1d4.x = a->mUnk_e1d4.y = a->mUnk_e1d4.z = 0;
    a->mUnk_e1e0.x = a->mUnk_e1e0.y = a->mUnk_e1e0.z = 0;
    a->mUnk_e1ec.x = a->mUnk_e1ec.y = a->mUnk_e1ec.z = 0;
    a->mUnk_e2a8 = 0;
    a->mUnk_e2ac = 1;
    a->mUnk_e2b0 = 0;
    a->mUnk_e2b4 = 0;
    a->mUnk_e2b8 = 0;
    a->mUnk_e2bc = 0;
    a->mUnk_e2c0 = 0;
    a->mUnk_e3b0 = 2;
    a->mUnk_e3b4 = 3;
    a->mUnk_e3b8 = 0;
    a->mUnk_e3bc = 0;
    a->mUnk_e3c0 = 1;
    a->mUnk_e3c4 = 0;
    a->mUnk_e3c8 = 4;
    a->mUnk_44 = 2;
    a->mUnk_34 = data_020dd754[0];
    a->mUnk_38 = data_020dd754[1];
    a->mUnk_3c = data_020dd754[2];
    a->mUnk_40 = data_020dd754[3];
    func_020b1468(&v2, 0, 0, 0x1000);
    func_020b49e0(c, &v2);
    func_020b1468(&v3, 0, 0, 0);
    v4 = v3;
    func_020b144c(&c->mUnk_10, &v4);
    func_020b46d8(&f, data_020e6324);
    a->mUnk_48 = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    func_020b44a0(&f, a->mUnk_48, 0);
    DC_FlushRange(a->mUnk_48, func_020b4554(&f));
    func_020b5124(&u);
    func_020b5148(&u, a->mUnk_48, func_020b4554(&f));
    for (i = 0; i < 18; i++) {
        a->mUnk_004c[i] = data_020e62dc[i] ? (u32) func_020b4fb0(&u, data_020e62dc[i]) : 0;
    }
    for (i = 0; i < 18; i++) {
        if (a->mUnk_004c[i]) {
            Unk02007048B *q = (Unk02007048B *) a->mUnk_004c[i];
            func_020b5f7c((Unk020b60f8 *) &a->mUnk_0094[i], (s32) q->mUnk_0c->mUnk_00, q->mUnk_0c->mUnk_04);
            func_020b5fcc((Unk020b60f8 *) &a->mUnk_0094[i], 3, q->mUnk_08->mUnk_00->mUnk_00,
                          q->mUnk_08->mUnk_00->mUnk_04, 0, 0);
        }
    }
    func_020b5f7c((Unk020b60f8 *) &a->mUnk_016c, (s32) data_020dd764, 0x20);
    a->mUnk_4c86 = 0;
    a->mUnk_4c84 = a->mUnk_4c86;
    func_020d342c(a->mUnk_0400, 0, 0xc00);
    func_020d342c(a->mUnk_1014, 0, 0x3c00);
    func_020d342c(a->mUnk_4c14, 0, 100);
    func_020d342c(a->mUnk_4cb8, 0, 0x78);
    func_020d342c(a->mUnk_4d30, 0, 0x78);
    func_020d342c(a->mUnk_4dc0, 0, 0x800);
    func_020d342c(&a->pad_e2c4, 0, 0xec);
    func_020d342c(a->mUnk_de78, 0, 0xc8);
    for (i = 0; i < 5; i++) {
        a->mUnk_4c14[i].mUnk_00 = -1;
    }
    a->mUnk_55cc.mUnk_84 |= 1;
    a->mUnk_5888.mUnk_84 |= 1;
    ((vu8 *) &reg_G2_MOSAIC)[0] = 0;
    reg_G2_BG3CNT |= 0x40;
    a->mUnk_e3cc = func_020200e8(data_020f18c8);
    func_020273bc(a, 0, 0, 0);
    if ((f.mStat & 0x10) != 0 ? 1 : 0) {
        FS_CloseFile(&f);
    }
    return a;
}
