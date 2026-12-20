#include "ov002/code_020fa3a0_ov002.h"
#include "ov002/code_020fb90c.h"
#include "ov002/code_020ff9c8.h"
#include "main/code_02007818.h"
#include "main/code_02006dbc.h"
#include "main/code_02006e80.h"
#include "main/code_020147d4.h"
#include "main/code_0201b854.h"
#include "main/code_0206450c.h"
#include "main/code_02092d04.h"
#include "ov002/code_0210b2c0.h"
#include "main/code_020a2fb4.h"
#include "itcm/code_01ff8a34.h"
#include "main/code_02001afc.h"
#include "main/code_02006e10.h"
#include "main/code_02007340.h"
#include "main/code_02013eb4.h"
#include "main/code_0201dba4.h"
#include "main/code_020201f0.h"
#include "main/code_020202dc.h"
#include "main/code_020203f8.h"
#include "main/code_02046d9c.h"
#include "main/code_020621c0.h"
#include "main/code_02062970.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_020a604c.h"
#include "main/code_020a6d18.h"
#include "main/code_020b494c.h"
#include "file_archive_access_7.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02099bd8.h"
#include "main/code_020b2690.h"
#include "main/code_0207018c.h"
#include "main/code_0209af3c.h"
#include "main/code_020a5df4.h"
#include "main/code_02049e1c.h"
#include "main/code_0209a708.h"
#include "main/code_02000b88.h"
#include "main/code_0200a0d8.h"
#include "main/code_0201f8d4.h"
#include "main/code_02002708.h"
#include "main/code_02085d20.h"
#include "main/code_02001af4.h"
#include "main/code_02016f20.h"
#include "main/code_02017b34.h"
#include "main/code_020201cc.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_0204f568.h"
#include "main/code_020701e4.h"
#include "main/code_0209abc0.h"
#include "main/code_0209b2f0.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"

static inline s32 func_ov002_020fae10_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void Unk020fb90c::func_ov002_020fb908(s32 b) {}

void Unk020fb90c::func_ov002_020fb8f4() {
    mUnk_5ec = data_020f18b8->mUnk_24;
}

void Unk020fb90c::func_ov002_020fb898(s32 a, Unk02003260A *b, u8 c) {
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        if (a == mUnk_19c[i].mUnk_04) {
            return;
        }
    }
    for (j = 0; j < 4; j++) {
        if (mUnk_19c[j].mUnk_04 == NULL) {
            mUnk_19c[j].mUnk_04 = a;
            mUnk_19c[j].mUnk_08 = b;
            mUnk_19c[j].mUnk_00 = c;
            break;
        }
    }
}

void Unk020fb90c::func_ov002_020fb854(BOOL a) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (a == 0 || mUnk_19c[i].mUnk_00 != 0) {
            mUnk_19c[i].mUnk_04 = NULL;
            mUnk_19c[i].mUnk_08 = NULL;
            mUnk_19c[i].mUnk_00 = 0;
        }
    }
}

BOOL Unk020fb90c::func_ov002_020fb82c() {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mUnk_19c[i].mUnk_04 != NULL) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Unk020fb90c::func_ov002_020fb780() {
    s32 i = 0;
    BOOL r7 = 0;
    s32 z = 0;
    s32 j;
    s32 y;
    for (i = 0; i < 4; i++) {
        if (mUnk_19c[i].mUnk_04 != 0 && mUnk_19c[i].mUnk_00 == 0) {
            func_0209b2f0((Unk0209b1a4 *) data_020f475c, mUnk_19c[i].mUnk_04, mUnk_0c, mUnk_19c[i].mUnk_08);
            r7 = 1;
            mUnk_19c[i].mUnk_04 = z;
            mUnk_19c[i].mUnk_08 = (Unk02003260A *) z;
            mUnk_19c[i].mUnk_00 = z;
        }
    }

    if (r7) {
        func_ov002_020fb854(1);
        goto done;
    }
    j = 0;
    y = 0;
    for (j = 0; j < 4; j++) {
        if (mUnk_19c[j].mUnk_04 != 0 && mUnk_19c[j].mUnk_00 != 0) {
            func_0209b2f0((Unk0209b1a4 *) data_020f475c, mUnk_19c[j].mUnk_04, mUnk_0c, mUnk_19c[j].mUnk_08);
            r7 = 1;
            mUnk_19c[j].mUnk_04 = y;
            mUnk_19c[j].mUnk_08 = (Unk02003260A *) y;
            mUnk_19c[j].mUnk_00 = y;
        }
    }

done:
    return r7;
}

void UnkStruct_020fb778::func_ov002_020fb778() {
    mUnk_15 = 1;
}

void Unk020fb90c::func_ov002_020fb74c() {
    if (mUnk_1cB != NULL) {
        UnkStruct_020346f0 *p = mUnk_1cB->vfunc_10()->mUnk_00;
        while (p != NULL) {
            func_020401cc(p);
            p = p->mUnk_490;
        }
    }
}

void UnkStruct_020fb560::func_ov002_020fb6f8(Unk02003260A *a, Vec3 *b, s16 c) {
    Vec3 *r;
    func_02007830(this, a);
    mUnk_08 = 0;
    mUnk_0a = c;
    mUnk_0c = -(c * 10);
    r = a->vfunc_130();
    mUnk_10.x = r->x;
    mUnk_10.y = r->y;
    mUnk_10.z = r->z;
    mUnk_1c.x = b->x;
    mUnk_1c.y = b->y;
    mUnk_1c.z = b->z;
    mUnk_28 = 0x44c;
    mUnk_2c = 0;
}

void UnkStruct_020fb560::func_ov002_020fb560() {
    UnkStruct_02007bc4 *r4;
    Vec3 v0;
    Vec3 d1;
    Vec3 d2;
    Vec3 d3;
    Vec3 d4;
    Vec3 d5;
    s32 r6;
    if (func_02007818(this) == 0) {
        return;
    }
    if (mUnk_08 != 0) {
        return;
    }
    if (func_02007818(this) != 0) {
        r4 = (UnkStruct_02007bc4 *) mUnk_00;
    } else {
        r4 = NULL;
    }
    mUnk_0c = mUnk_0c + 1;
    if (mUnk_0c <= 0) {
        return;
    }
    if (mUnk_0a == 0 && mUnk_0c == 1) {
        mUnk_30.vfunc_08(47);
    }
    v0.z = 0;
    v0.y = 0;
    v0.x = 0;
    d1.x = mUnk_1c.x;
    d1.y = mUnk_1c.y;
    d1.z = mUnk_1c.z;
    d2.x = mUnk_10.x;
    d2.y = mUnk_10.y;
    d2.z = mUnk_10.z;
    func_020b141c(&d1, &d2);
    if (mUnk_0c < 45) {
        if (VEC_Mag(&d1) > 0) {
            func_020b144c(&v0, &d1);
            func_020b13b4(&v0, mUnk_0c * 91);
            d3.x = mUnk_10.x;
            d3.y = mUnk_10.y;
            d3.z = mUnk_10.z;
            func_020b1434(&v0, &d3);
        } else {
            d4.x = mUnk_1c.x;
            d4.y = mUnk_1c.y;
            d4.z = mUnk_1c.z;
            func_020b144c(&v0, &d4);
        }
    } else {
        d5.x = mUnk_1c.x;
        d5.y = mUnk_1c.y;
        d5.z = mUnk_1c.z;
        func_020b144c(&v0, &d5);
    }
    mUnk_2c = mUnk_2c + mUnk_28;
    if (mUnk_2c < 0) {
        mUnk_2c = 0;
    }
    mUnk_28 = mUnk_28 - 50;
    v0.y = v0.y + mUnk_2c;
    d1.y = 0;
    if (func_020b126c(&d1) > 0) {
        func_020b132c(&d1);
        r6 = func_020c1b28(-d1.x, -d1.z);
    } else {
        r6 = 0;
    }
    if (mUnk_0c == 1 && r4->vfunc_08() == 1) {
        r4->func_0200828c();
    }
    r4->vfunc_128(&v0);
    r4->vfunc_134(r6);
    r4->mUnk_2fc = 1;
    if (mUnk_0c >= 45 && mUnk_2c == 0) {
        r4->mUnk_2fc = 0;
        mUnk_08 = 1;
        if (r4->vfunc_08() == 1) {
            r4->func_0200827c();
        }
    }
}

// non-matching: order: no ldr r0, [r5, #0] before the call to func_02020450 vs ldr r0, [r5, #0]; 10 words differ from
// +0x17c
void Unk020fb90c::func_ov002_020fb350() {
    Unk0210b9d8D s;
    Unk020fae10B a;
    s32 r6 = mUnk_3f4.mUnk_04 * 40;
    s32 r7;
    s32 r4;
    UnkStruct_020fae10 *q;
    if (OFFSET_PTR(Unk020f4fbcB, data_020f4fbc->mUnk_0c, r6)->mUnk_17 == 0) {
        func_020644a0(func_02064494(), 1);
    }
    u8 z = 0;
    mUnk_414 = z;
    mUnk_415 = z;
    if (OFFSET_PTR(Unk020f4fbcB, data_020f4fbc->mUnk_0c, r6)->mUnk_15 != 0) {
        z = 1;
    }
    mUnk_416 = z;
    mUnk_417 = 0;
    r7 = data_020f18c8->vfunc_86();
    mUnk_428 = new UnkStruct_020a7828(&mUnk_3f4);
    func_020a77a8(mUnk_428);
    r4 = mUnk_428->mUnk_2e0;
    if (OFFSET_PTR(Unk020f4fbcB, data_020f4fbc->mUnk_0c, r6)->mUnk_0a != 0) {
        switch (OFFSET_PTR(Unk020f4fbcB, data_020f4fbc->mUnk_0c, r6)->mUnk_0a) {
            case 1:
                if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mUnk_0c]].mUnk_000 == 0) {
                    a.mUnk_00 = 0;
                } else {
                    a.mUnk_00 = 1;
                }
                break;
            case 2:
                a.mUnk_00 = 2;
                break;
        }
        a.mUnk_04 = mUnk_1cB;
        a.mUnk_08 = func_020a60fc(mUnk_428);
        if (r4 != -65536) {
            a.mUnk_0c = r4;
        } else {
            a.mUnk_0c = 0xe100d;
        }
        {
            Vec3 *w = mUnk_1cB->vfunc_15();
            a.mUnk_10 = w->x;
            a.mUnk_14 = w->y;
            a.mUnk_18 = w->z;
        }
        a.mUnk_1c = 0;
        {
            UnkStruct_020346f0 *l = (UnkStruct_020346f0 *) *a.mUnk_08->func_v10();
            while (l != NULL) {
                if (l->mUnk_4a0 != 3) {
                    a.mUnk_1c = l->vfunc_12();
                    break;
                }
                l = l->mUnk_490;
            }
        }
        a.mUnk_20 = OFFSET_PTR(Unk020f4fbcB, data_020f4fbc->mUnk_0c, r6)->mUnk_0c;
        s.mUnk_00 = 0;
        UnkStruct_020b2690 *t = data_020f1864->mUnk_00;
        s.mUnk_04 = t;
        s.mUnk_01 = 4;
        s.mUnk_08 = func_020621c0(&t->mUnk_20, &s.mUnk_01);
        s.mUnk_09 = func_020621cc(&t->mUnk_22, &s.mUnk_00);
        q = new UnkStruct_020fae10(&a);
        s.mUnk_04->mUnk_22 = s.mUnk_09;
        s.mUnk_04->mUnk_20 = s.mUnk_08;
        mUnk_1e8 = q;
    } else {
        mUnk_42c = r4;
        if (func_02020450(mUnk_00) == 0) {
            func_02020214(mUnk_00, 60);
        }
        if (r4 != -65536 && r7 != r4) {
            mUnk_00->func_v85(40);
        }
    }
}

// non-matching: size, frame: 4 bytes larger; str of a zero word at +12 vs no str at +12; locals above at 4 bytes higher
// offsets vs lower
void Unk020fb90c::func_ov002_020fb14c() {
    s32 i;
    Unk02017a30 *p;
    s32 n;
    func_020644a0(func_02064494(), 1);
    UnkStruct_020519cc *g = mUnk_1cB;
    g->mUnk_1a1c = 2;
    g->mUnk_1a20 = 0;
    func_020a5f58(data_020f4fb4, 0);
    data_020f1908 = 1;
    data_020f1904 = 0;
    func_020707c8(mUnk_00->mUnk_bfa8);
    Vec3 v = data_020f18ac->mUnk_60dc[mUnk_0c].mUnk_04;
    Unk0204efa8A b = func_020479ac(mUnk_0c, mUnk_1cB, &v);
    b.mUnk_25 = 0;
    b.mUnk_26 = 0;
    b.mUnk_2c = 1;
    p = &data_020f18ac->mUnk_60dc[mUnk_0c];
    n = p->mUnk_20;
    for (i = 0; i < n; i++) {
        UnkStruct_02007bc4 *q = func_02017b74(p, i);
        if (q != NULL) {
            if (q->vfunc_08() == 4) {
                if (func_02017a5c(&data_020f18ac->mUnk_60dc[mUnk_0c], i) == 0) {
                    if (func_02017a30(&data_020f18ac->mUnk_60dc[mUnk_0c], i) == 0) {
                        b.mUnk_134[b.mUnk_30].mUnk_00 = q->vfunc_14(0);
                        b.mUnk_134[b.mUnk_30].mUnk_04 = 0;
                        b.mUnk_134[b.mUnk_30].mUnk_06 = i;
                        b.mUnk_30++;
                    }
                }
            }
        }
    }
    mUnk_5dc = func_0204774c(data_020f44bc, &b);
    Vec3 t = mUnk_5dc->mUnk_19ec;
    Vec3 u;
    u.x = t.x;
    u.y = t.y;
    u.z = t.z;
    u.x = u.x + 0x11000;
    u.z = u.z + 0xc800;
    ((UnkStruct_02053f40 *) data_020f44bc->mUnk_6f18)->func_02053adc(&u, 0);
    mUnk_5e0 = data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mUnk_0c]].mUnk_9ee <
                       func_020178c4(&data_020f18ac->mUnk_60dc[mUnk_0c])
                   ? 1
                   : 0;
}

s32 Unk020fb90c::func_ov002_020fb128() {
    if (mUnk_5dc != NULL) {
        return mUnk_5dc->vfunc_12c();
    }
    return 0;
}

UnkStruct_020fae10::UnkStruct_020fae10(Unk020fae10B *a)
    : Unk020fae10B(*a), mUnk_24(NULL), mUnk_28(NULL), mUnk_2c(NULL), mUnk_30(NULL), mUnk_34(NULL), mUnk_38(NULL) {
    Unk020fae10F t;
    Unk020b4f84 h;
    Unk020b4f84 k;
    Vec3 v1;
    Vec3 v2;
    Vec3 v4;
    Vec3 v3;
    Vec3 v5;
    FSFile f;
    FSFile g;
    u32 n;
    u8 *r6;
    u8 *r4;
    func_02007340(mUnk_80);
    mUnk_9c = 0;
    mUnk_a0 = 0;
    func_020a5f58(data_020f4fb4, 0);
    func_0201ff94(data_020f18c8, 0);
    data_020f18c8->vfunc_84(0x51009, 0);
    mUnk_08->mUnk_1a31 = 1;
    const u8 *r7 = data_ov002_0210c870;
    t = data_ov002_0210c4e4;
    r4 = (u8 *) t.mUnk_00[mUnk_00];
    mUnk_3c.mUnk_40 = 2;
    mUnk_3c.mUnk_30 = 125;
    mUnk_3c.mUnk_34 = -6019;
    mUnk_3c.mUnk_38 = 0;
    mUnk_3c.mUnk_3c = 0x2000;
    func_020b1468(&v1, 0, 0, 256);
    func_020b49e0(&mUnk_3c, &v1);
    func_020b1468(&v2, 0, 0, -255);
    v3.x = v2.x;
    v3.y = v2.y;
    v3.z = v2.z;
    func_020b144c(&mUnk_3c.mUnk_10, &v3);
    func_020b1468(&v4, 0, 256, 0);
    v5.x = v4.x;
    v5.y = v4.y;
    v5.z = v4.z;
    func_020b144c(&mUnk_3c.mUnk_1c, &v5);
    func_020cbe2c(&f);
    func_020b45b8(&f, r4);
    n = func_020b4554(&f);
    mUnk_34 = (u8 *) func_020b20e8(n);
    func_020b44a0(&f, mUnk_34, 0);
    DC_FlushRange(mUnk_34, n);
    r4 = mUnk_34;
    func_020b5124(&h);
    func_020b5148(&h, r4, n);
    r6 = func_020b4fb0(&h, data_ov002_0210c884);
    r4 = func_020b4fb0(&h, data_ov002_0210c894);
    mUnk_28 = func_02006e10((Unk02006e80 *) data_020f1888, (Unk02007048B *) r4);
    mUnk_28->mUnk_84 |= 1;
    mUnk_28->mUnk_2a0.mUnk_0f |= 1;
    mUnk_28->mUnk_4c = 0x1000;
    mUnk_28->mUnk_50 = -0x1000;
    mUnk_28->mUnk_54 = 0;
    mUnk_2c = func_02006e10((Unk02006e80 *) data_020f1888, (Unk02007048B *) r4);
    mUnk_2c->mUnk_84 |= 1;
    mUnk_2c->mUnk_2a0.mUnk_0f |= 1;
    mUnk_2c->mUnk_4c = 0x1000;
    mUnk_2c->mUnk_50 = -0x1000;
    mUnk_2c->mUnk_54 = 0;
    mUnk_24 = func_02006e10((Unk02006e80 *) data_020f1888, (Unk02007048B *) r6);
    mUnk_24->mUnk_84 |= 1;
    mUnk_24->mUnk_2a0.mUnk_0f |= 1;
    mUnk_24->mUnk_4c = 0x2600;
    mUnk_24->mUnk_50 = -0x1400;
    mUnk_24->mUnk_54 = 0;
    if (func_ov002_020fae10_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    func_020cbe2c(&g);
    func_020b45b8(&g, r7);
    n = func_020b4554(&g);
    mUnk_38 = (u8 *) func_020b20e8(n);
    func_020b44a0(&g, mUnk_38, 0);
    DC_FlushRange(mUnk_38, n);
    r4 = mUnk_38;
    func_020b5124(&k);
    func_020b5148(&k, r4, n);
    mUnk_30 = func_02006e10((Unk02006e80 *) data_020f1888, (Unk02007048B *) func_020b4fb0(&k, data_ov002_0210c550));
    mUnk_30->mUnk_84 |= 1;
    mUnk_30->mUnk_2a0.mUnk_0f |= 1;
    mUnk_30->mUnk_4c = 0x1800;
    mUnk_30->mUnk_50 = -0x1000;
    mUnk_30->mUnk_54 = 0;
    if (func_ov002_020fae10_inline(&g) != 0) {
        FS_CloseFile(&g);
    }
    UnkStruct_020519cc *p = mUnk_04;
    p->mUnk_1a1c = 2;
    p->mUnk_1a20 = 30;
}

UnkStruct_020fae10 *UnkStruct_020fae10::func_ov002_020fad98() {
    func_02006dbc(data_020f1888, (Unk02006dbc *) mUnk_24);
    func_02006dbc(data_020f1888, (Unk02006dbc *) mUnk_30);
    func_02006dbc(data_020f1888, (Unk02006dbc *) mUnk_2c);
    func_02006dbc(data_020f1888, (Unk02006dbc *) mUnk_28);
    func_020b20b0(mUnk_34);
    func_020b20b0(mUnk_38);
    func_0204f9b8(mUnk_04, 0, 0);
    func_020b6714(data_020f5008, 88, 2);
    if (mUnk_04->mUnk_1a68->mUnk_17 == 1) {
        func_020b6714(data_020f5008, 87, 1);
    }
    return this;
}

BOOL UnkStruct_020fae10::func_ov002_020fad88() {
    if (mUnk_9c > 248) {
        return TRUE;
    }
    return FALSE;
}

void UnkStruct_020fae10::func_ov002_020faa4c() {
    UnkStruct_02053f40 *r4 = (UnkStruct_02053f40 *) data_020f44bc->mUnk_6f18;
    if (mUnk_9c == 0) {
        func_020201cc(data_020f18c8, 5);
    } else if (mUnk_9c == 6) {
        func_020202dc(data_020f18c8, 5);
    }
    if (mUnk_9c == 12) {
        func_020201cc(data_020f18c8, 5);
    } else if (mUnk_9c == 18) {
        func_020202dc(data_020f18c8, 5);
    }
    if (mUnk_9c == 30) {
        UnkStruct_020519cc *p = mUnk_04;
        func_0204f9b8(p, 1, 20);
        p = mUnk_04;
        p->mUnk_1a1c = 2;
        p->mUnk_1a20 = 20;
        data_020f4724->mUnk_0b4.mUnk_130 = 1;
        if (data_020f4724->mUnk_208.mUnk_60 != -1) {
            data_020f4724->mUnk_208.mUnk_61 = 3;
        }
    }
    if (mUnk_9c == 60) {
        Vec3 b;
        Vec3 a = mUnk_08->mUnk_19ec;
        b.x = a.x;
        b.y = a.y;
        b.z = a.z;
        b.x = b.x + 0x11000;
        b.z = b.z + 0xc800;
        r4->func_02053adc(&b, 0);
        data_020f18c8->vfunc_39(0);
    }
    if (mUnk_9c >= 110 && mUnk_9c <= 118) {
        s32 c = (mUnk_9c - 110) * 480 + 256;
        Unk02007048 *p;
        mUnk_28->mUnk_4c = 0x1000;
        mUnk_28->mUnk_50 = -0x1000;
        p = mUnk_28;
        p->mUnk_70 = 0x1000;
        p->mUnk_74 = c;
        p->mUnk_78 = 0x1000;
        mUnk_28->mUnk_84 &= ~1;
        mUnk_2c->mUnk_4c = 0x1000;
        mUnk_2c->mUnk_50 = -0x1000;
        p = mUnk_2c;
        p->mUnk_70 = 0x1000;
        p->mUnk_74 = -c;
        p->mUnk_78 = 0x1000;
        mUnk_2c->mUnk_84 &= ~1;
    }
    if (mUnk_9c >= 138 && mUnk_9c <= 153) {
        mUnk_24->mUnk_4c = ((mUnk_9c - 138) * -17 + 304) << 5;
        mUnk_24->mUnk_50 = -0x1400;
        mUnk_24->mUnk_84 &= ~1;
    } else if (mUnk_9c >= 203 && mUnk_9c <= 218) {
        mUnk_24->mUnk_4c = ((mUnk_9c - 203) * -17 + 48) << 5;
        mUnk_24->mUnk_50 = -0x1400;
    }
    if (mUnk_9c == 218) {
        mUnk_28->mUnk_84 |= 1;
        mUnk_2c->mUnk_84 |= 1;
        mUnk_24->mUnk_84 |= 1;
    }
    if (mUnk_9c == 218) {
        mUnk_30->mUnk_84 |= 1;
    }
    if (mUnk_9c == 118) {
        func_0209ac38(4, mUnk_20, mUnk_1c, 0, 0, 0);
    } else if (mUnk_9c == 218) {
        func_0209abe0(4);
    }
    if (mUnk_9c == 154) {
        func_0201e6f0(&data_020f18c8->mUnk_08);
        func_0201e584(&data_020f18c8->mUnk_08, 10);
        data_020f18c8->vfunc_85(0);
        func_0201ff94(data_020f18c8, 127);
        data_020f18c8->vfunc_84(mUnk_0c, 0);
    }
    if (func_ov002_020fad88() == 0) {
        if (mUnk_9c >= 30 && mUnk_9c <= 155) {
            Unk02001af4 *p = &data_020f1878->mUnk_38;
            s32 r = func_02001af4(p);
            if (r & func_02001b84(p)) {
                mUnk_a0 = 1;
            }
        }
        if (mUnk_9c == 155) {
            if (mUnk_a0 != 0) {
                mUnk_24->mUnk_2a0.mUnk_0f &= ~1;
                mUnk_30->mUnk_84 &= ~1;
                mUnk_30->mUnk_2a0.mUnk_0f &= ~1;
                mUnk_9c = mUnk_9c + 1;
            }
        } else {
            mUnk_9c = mUnk_9c + 1;
        }
    }
}

void UnkStruct_020fae10::func_ov002_020fa95c() {
    func_020b6714(data_020f5008, 88, 2);
    if (mUnk_04->mUnk_1a68->mUnk_17 == 1) {
        func_020b6714(data_020f5008, 87, 2);
    }
    if (mUnk_24 != NULL) {
        func_01ff8b04(mUnk_24);
        if (func_020020d4(&mUnk_24->mUnk_2a0, mUnk_24->mUnk_30)) {
            mUnk_24->mUnk_2a0.mUnk_0f |= 1;
        }
    }
    if (mUnk_30 != NULL) {
        func_01ff8b04(mUnk_30);
        if (func_020020d4(&mUnk_30->mUnk_2a0, mUnk_30->mUnk_30)) {
            mUnk_30->mUnk_2a0.mUnk_0f |= 1;
        }
    }
    if (mUnk_28 != NULL) {
        func_01ff8b04(mUnk_28);
    }
    if (mUnk_2c != NULL) {
        func_01ff8b04(mUnk_2c);
    }
    mUnk_3c.func_v0();
    reg_G3_POLYGON_ATTR = 0x031e00c0;
    if (mUnk_24 != NULL) {
        mUnk_24->vfunc_0c();
    }
    if (mUnk_30 != NULL) {
        mUnk_30->vfunc_0c();
    }
    if (mUnk_28 != NULL) {
        mUnk_28->vfunc_0c();
    }
    if (mUnk_2c != NULL) {
        mUnk_2c->vfunc_0c();
    }
    mUnk_3c.func_v1();
}

// non-matching: order: the store of data_ov002_0210c5f4 into the first word before the call to func_02046e8c vs after
// it
UnkStruct_020fa928::UnkStruct_020fa928() {
    func_02046e8c((Unk02046e8c *) this);
    func_02046d9c((Unk02045a44B *) this, 1);
    mUnk_0c |= 2;
    mUnk_14 = 1;
    mUnk_0c |= 4;
    mUnk_10 = 2;
}

UnkStruct_020fa8f8::~UnkStruct_020fa8f8() {}

s32 UnkStruct_0210b9d8::func_ov002_020fa8e4(s32 a, s32 b) {
    return func_02062d28(&data_020f4724->mUnk_0b4, a, b);
}

s32 UnkStruct_0210b9d8::func_ov002_020fa88c(s32 a, s32 b) {
    if (b == 0) {
        s32 r;
        UnkStruct_02007bc4 *p = func_02017b34(&data_020f18ac->mUnk_60dc[a]);
        if (p == NULL) {
            r = 0;
        } else {
            r = func_02014038(p);
        }
        if (r == 0) {
            return 0;
        }
        return data_020f18c8->vfunc_34(a, 1);
    }
    return 0;
}

void UnkStruct_0210b9d8::func_ov002_020fa860(s32 a) {
    mUnk_b9b8[a].mUnk_01 = 1;
    mUnk_b9b8[a].mUnk_03 = 0;
    mUnk_b9b8[a].mUnk_04 = 16;
}

void UnkStruct_0210b9d8::func_ov002_020fa84c(s32 a, u8 b) {
    mUnk_b9b8[a].mUnk_02 = b;
}

void UnkStruct_0210b9d8::func_ov002_020fa834(s32 a) {
    mUnk_b9b8[a].mUnk_01 = 0;
}

void UnkStruct_0210b9d8::func_ov002_020fa81c(s32 a) {
    mUnk_b9b8[a].mUnk_01 = 0;
}

void UnkStruct_0210b9d8::func_ov002_020fa808(s32 a, u8 b) {
    mUnk_b9b8[a].mUnk_03 = b;
}

void UnkStruct_0210b9d8::func_ov002_020fa7d0(s32 a, Vec3 *b) {
    if (mUnk_b9b8[a].mUnk_03 == 0) {
        mUnk_b9b8[a].mUnk_4c.x = b->x;
        mUnk_b9b8[a].mUnk_4c.y = b->y;
        mUnk_b9b8[a].mUnk_4c.z = b->z;
    }
}

void UnkStruct_0210b9d8::func_ov002_020fa798(s32 a, Vec3 *b) {
    if (mUnk_b9b8[a].mUnk_03 == 0) {
        mUnk_b9b8[a].mUnk_58.x = b->x;
        mUnk_b9b8[a].mUnk_58.y = b->y;
        mUnk_b9b8[a].mUnk_58.z = b->z;
    }
}

void UnkStruct_0210b9d8::func_ov002_020fa77c(s32 a) {
    mUnk_b9b8[a].func_02046ed8();
}

void UnkStruct_0210b9d8::func_ov002_020fa778() {}

void UnkStruct_0210b9d8::func_ov002_020fa764(s32 a, u8 b) {
    mUnk_b9b8[a].mUnk_00 = b;
}

void UnkStruct_0210b9d8::func_ov002_020fa748(s32 a) {
    if (mUnk_bfa4[a] != NULL) {
        mUnk_bfa4[a]->func_ov002_020fb8f4();
    }
}

BOOL UnkStruct_0210b9d8::func_ov002_020fa720(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != NULL) {
        if (p->mUnk_63c == 0) {
            return TRUE;
        }
        return FALSE;
    }
    return TRUE;
}

void UnkStruct_0210b9d8::func_ov002_020fa6f4(s32 a, s32 b, u8 c) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != NULL) {
        p->mUnk_63c += b;
        p->mUnk_642 = c;
    }
}

u8 UnkStruct_0210b9d8::func_ov002_020fa6e8() {
    return mUnk_b99a;
}

void UnkStruct_0210b9d8::func_ov002_020fa6dc(u8 a) {
    mUnk_b99a = a;
}

void UnkStruct_0210b9d8::func_ov002_020fa6cc(Unk02003260A *a) {
    func_02007830(&mUnk_b990, a);
}

void UnkStruct_0210b9d8::func_ov002_020fa6c0(u8 a) {
    mUnk_b998 = a;
}

void UnkStruct_0210b9d8::func_ov002_020fa6b4(u8 a) {
    mUnk_b999 = a;
}

void UnkStruct_0210b9d8::func_ov002_020fa6a8(s32 a) {
    mUnk_b974 = a;
}

void UnkStruct_0210b9d8::func_ov002_020fa68c(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != NULL) {
        p->mUnk_5f0 = 1;
    }
}

void UnkStruct_0210b9d8::func_ov002_020fa670(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != NULL) {
        p->mUnk_4dc = 1;
    }
}

s32 UnkStruct_0210b9d8::func_ov002_020fa664() {
    return mUnk_b984;
}

s32 UnkStruct_0210b9d8::func_ov002_020fa658() {
    return mUnk_b980;
}

void UnkStruct_0210b9d8::func_ov002_020fa640(s32 a, s32 b) {
    mUnk_bfa4[a]->mUnk_638 = b;
}

void UnkStruct_0210b9d8::func_ov002_020fa628(s32 a, s32 b) {
    mUnk_bfa4[a]->mUnk_634 = b;
}

s32 UnkStruct_0210b9d8::func_ov002_020fa610(s32 a) {
    return mUnk_bfa4[a]->mUnk_198;
}

void UnkStruct_0210b9d8::func_ov002_020fa5f0(s32 a, s32 b, s32 c) {
    Unk020fb90c *p = mUnk_bfa4[a];
    p->mUnk_194 = c;
    p->mUnk_198 = b;
}

s32 UnkStruct_0210b9d8::func_ov002_020fa5d8(s32 a) {
    return mUnk_bfa4[a]->mUnk_188;
}

void UnkStruct_0210b9d8::func_ov002_020fa59c(s32 a, s32 b, s32 c, u8 d) {
    Unk020fb90c *p = mUnk_bfa4[a];
    p->mUnk_190 = p->mUnk_18c = c;
    p->mUnk_188 = b;
    p->mUnk_184 = d;
}

s32 UnkStruct_0210b9d8::func_ov002_020fa584(s32 a) {
    return mUnk_bfa4[a]->mUnk_1d0;
}

void UnkStruct_0210b9d8::func_ov002_020fa564(s32 a, s32 b, u8 c) {
    Unk020fb90c *p = mUnk_bfa4[a];
    p->mUnk_1d0 = b;
    p->mUnk_1cc = c;
}

void UnkStruct_0210b9d8::func_ov002_020fa544(s32 a, u8 b) {
    Unk020fb90c *p = mUnk_bfa4[a];
    p->mUnk_61b = 1;
    p->mUnk_61c = b;
}

void UnkStruct_0210b9d8::func_ov002_020fa524(s32 a, s32 b) {
    Unk020fb90c *p = mUnk_bfa4[a];
    p->mUnk_61a = 1;
    p->mUnk_62c = b;
}

void UnkStruct_0210b9d8::func_ov002_020fa50c(s32 a, s32 b) {
    mUnk_bfa4[a]->func_ov002_020fe580(b);
}

s32 UnkStruct_0210b9d8::func_ov002_020fa4f8(s32 a) {
    return mUnk_bfa4[a]->func_ov002_020fe5a0();
}

void UnkStruct_0210b9d8::func_ov002_020fa4e0(s32 a, s32 b) {
    mUnk_bfa4[a]->func_ov002_020fe5c0(b);
}

u8 *UnkStruct_0210b9d8::func_ov002_020fa4c8(s32 a) {
    return &mUnk_bfa4[a]->mUnk_60c;
}

u8 UnkStruct_0210b9d8::func_ov002_020fa4b0(s32 a) {
    return mUnk_bfa4[a]->mUnk_3f0;
}

u8 *UnkStruct_0210b9d8::func_ov002_020fa498(s32 a) {
    return &mUnk_bfa4[a]->mUnk_414;
}

s32 UnkStruct_0210b9d8::func_ov002_020fa488() {
    return func_ov002_02100084(mUnk_bfa4[0]);
}

u8 UnkStruct_0210b9d8::func_ov002_020fa478(s32 a) {
    return mUnk_bfa4[a]->mUnk_10;
}

s32 *UnkStruct_0210b9d8::func_ov002_020fa460(s32 a) {
    return &mUnk_bfa4[a]->mUnk_2bcB;
}

void UnkStruct_0210b9d8::func_ov002_020fa454() {
    mUnk_b98f = 1;
}

s32 UnkStruct_0210b9d8::func_ov002_020fa444(s32 a) {
    return mUnk_bfa4[0]->func_ov002_020fe4ec(a);
}

s32 UnkStruct_0210b9d8::func_ov002_020fa434(s32 a) {
    return mUnk_bfa4[0]->func_ov002_020fe510(a);
}

s32 UnkStruct_0210b9d8::func_ov002_020fa424(s32 a) {
    return mUnk_bfa4[0]->func_ov002_020fe558(a);
}

s32 UnkStruct_0210b9d8::func_ov002_020fa40c(s32 a, s32 b) {
    return func_ov002_02106d04(mUnk_bfa4[a], b);
}

s32 UnkStruct_0210b9d8::func_ov002_020fa3fc(s32 a) {
    return mUnk_bfa4[a]->mUnk_20;
}

s32 UnkStruct_0210b9d8::func_ov002_020fa3e8(s32 a) {
    return func_ov002_0210009c(mUnk_bfa4[a]);
}

void UnkStruct_0210b9d8::func_ov002_020fa3d0() {
    mUnk_b98d = mUnk_b98e = 0;
}

void UnkStruct_0210b9d8::func_ov002_020fa3b8() {
    mUnk_b98d = 0;
    mUnk_b98e = 1;
}

void UnkStruct_0210b9d8::func_ov002_020fa3a0() {
    mUnk_b98d = 1;
    mUnk_b98e = 0;
}
