#include "main/code_020af688.h"
#include "main/code_02002e90.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b44a0.h"
#include "main/code_020b447c.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46fc.h"
#include "main/code_020d93b4.h"
#include "main/code_020d59ac.h"
#include "code_020d3510.h"
#include "main/code_0200568c.h"
#include "main/code_0206efd8.h"
#include "main/code_0206eb08.h"
#include "main/code_0206e888.h"
#include "main/code_0206e858.h"
#include "main/code_0206ec18.h"
#include "main/code_0206b158.h"
#include "main/code_020077e0.h"
#include "main/code_02007818.h"
#include "main/code_02006fc8.h"
#include "main/code_02007010.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_020058f0.h"
#include "main/code_020567c4.h"
#include "main/code_02046d9c.h"
#include "main/code_020053c8.h"
#include "main/code_02004058.h"
#include "main/code_0200405c.h"
#include "main/code_02004768.h"
#include "main/code_02020478.h"
#include "main/code_02017b34.h"
#include "main/code_02019288.h"
#include "main/code_0201950c.h"
#include "main/code_02070808.h"
#include "main/code_020b132c.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_02005450.h"
#include "main/code_020054e0.h"
#include "main/code_02006fb8.h"
#include "main/code_020194b0.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02096248.h"
#include "main/code_020aef18.h"
#include "main/code_020147d4.h"
#include "main/code_0207018c.h"
#include "main/code_020b0820.h"
#include "main/code_02002398.h"
#include "main/code_02058918.h"

#pragma thumb on

static inline s32 func_020b0838_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

// non-matching: size, frame: 8 bytes larger; the data_020f4fc8 load comes before the +0x48c index load, and the zero
// test and moves around the func_02005450 call differ
Unk02003260A *func_020b0364(Unk02003260A *a, Unk02040018R *b, Unk02003260C *c, Unk02003260A *d) {
    UnkStruct_020b0264 *p = (UnkStruct_020b0264 *) a;
    Unk020519ccG *g;
    Unk020f4fc8 *t;
    Unk020f4fc8B *e;
    Unk020f4fc8D *h;
    const u8 *s;
    FSFile f;
    Vec3 v;
    Unk02005450B **q;
    s32 i;
    s32 k;
    func_020058f0(a, (s32) c);
    *(const void **) p = data_020ef5b0;
    *(const void **) &p->mUnk_008 = data_020ef754;
    *(const void **) &p->mUnk_2b8 = data_020ef76c;
    *(const void **) &p->mUnk_344 = data_020ef794;
    p->mUnk_480 = 0;
    p->mUnk_484 = 0;
    p->mUnk_488 = 0;
    p->mUnk_48c = b->mUnk_00;
    p->mUnk_490 = 0;
    p->mUnk_49c = b->mUnk_10;
    p->mUnk_49e = b->mUnk_12;
    p->mUnk_4a0 = 0;
    p->mUnk_4a2 = 1;
    p->mUnk_4a3 = 0;
    p->mUnk_4a4.mUnk_00 = 0;
    p->mUnk_4ac = 0;
    p->mUnk_4b0 = 0;
    if (c != 0) {
        g = &((UnkStruct_020519cc *) c)->mUnk_19a4;
        p->mUnk_484 = g->mUnk_0000;
        if (p->mUnk_484 != 0) {
            p->mUnk_484->mUnk_488 = a;
        }
        p->mUnk_488 = 0;
        p->mUnk_480 = g;
        g->mUnk_0000 = a;
    }
    k = p->mUnk_48c;
    t = data_020f4fc8;
    if (k > 0 && k < t->mUnk_00) {
        e = &t->mUnk_10[k - 1];
    } else {
        e = 0;
    }
    p->mUnk_494 = e;
    p->mUnk_498 = p->mUnk_494->mUnk_0c;
    i = p->mUnk_48c;
    h = data_020f4fc8->mUnk_10[i - 1].mUnk_0c;
    if (h != 0) {
        s = h->mUnk_00;
    } else {
        s = 0;
    }
    func_020cbe2c(&f);
    if (func_020b45b8(&f, s) == 0) {
        s = data_020ef7b4;
    }
    if (func_020b0838_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    if (s != 0) {
        if (func_020054e0((Unk0206450cB *) &p->mUnk_45c, s, data_020df250, 2, (Unk02005450B **) p->func_020023fc()) !=
            0) {
            q = (Unk02005450B **) p->func_020023fc();
            func_02005450(p != 0 ? (Unk02005450 *) &p->mUnk_008 : (Unk02005450 *) p, q, 2, 1);
        } else {
            goto l1;
        }
    } else {
    l1:
        for (i = 0; i < 2; i++) {
            p->mUnk_4b4[i] = 0;
        }
    }
    func_02006fc8(&p->mUnk_008, 0x7fff);
    if (p->mUnk_498 != 0 && p->mUnk_498->mUnk_04 != 0) {
        p->mUnk_08f = p->mUnk_498->mUnk_04;
    }
    p->mUnk_3dc = 0x3244;
    func_020b1468(&v, 0x10000, 0x10000, 0x1000);
    p->mUnk_078 = v.x;
    p->mUnk_07c = v.y;
    p->mUnk_080 = v.z;
    p->func_02002474((Vec3 *) &b->mUnk_04);
    p->mUnk_390 = b->mUnk_04;
    p->mUnk_394 = b->mUnk_08;
    p->mUnk_398 = b->mUnk_0c;
    p->mUnk_404 = 0;
    func_020053c8((UnkStruct_020053c8 *) p, 0);
    p->mUnk_418 |= 0x10;
    if (func_020b024c(p) > 0) {
        p->mUnk_3e4 = 0x1000;
        p->mUnk_3e8 = func_020b024c(p) << 9;
        p->mUnk_2bd = 1;
        p->mUnk_2bf |= 1;
    } else {
        p->mUnk_2bf &= ~1;
    }
    ((Unk02045a44B *) &p->mUnk_344)->vfunc_2(p);
    p->mUnk_358 = 4;
    if (p->mUnk_498 != 0) {
        switch (p->mUnk_498->mUnk_11) {
            case 0:
            default:
                func_02046d9c((Unk02045a44B *) &p->mUnk_344, 0);
                p->mUnk_350 &= ~2;
                break;
            case 1:
                func_02046d9c((Unk02045a44B *) &p->mUnk_344, 1);
                p->mUnk_350 |= 2;
                p->mUnk_354 = 0;
                p->mUnk_368 = p->mUnk_498->mUnk_12 >> 1;
                break;
            case 2:
                func_02046d9c((Unk02045a44B *) &p->mUnk_344, 1);
                p->mUnk_350 |= 2;
                p->mUnk_354 = 1;
                *(u16 *) &p->mUnk_368 = p->mUnk_498->mUnk_12 >> 1;
                *((u16 *) &p->mUnk_368 + 1) = p->mUnk_498->mUnk_13 >> 1;
                break;
        }
    } else {
        func_02046d9c((Unk02045a44B *) &p->mUnk_344, 0);
        p->mUnk_350 &= ~2;
    }
    if (d != 0) {
        p->mUnk_4a3 = 1;
        func_02007830(&p->mUnk_4a4, d);
        p->mUnk_4ac = 0x200;
        p->mUnk_4b0 = 0;
        p->mUnk_350 &= ~2;
        p->mUnk_2bf &= ~1;
        p->mUnk_4a2 = 0;
        p->mUnk_490 = 2;
    }
    return a;
}

UnkStruct_020b0264 *func_020b02e4(UnkStruct_020b0264 *a) {
    *(const void **) a = data_020ef5b0;
    *(const void **) &a->mUnk_008 = data_020ef754;
    *(const void **) &a->mUnk_2b8 = data_020ef76c;
    *(const void **) &a->mUnk_344 = data_020ef794;
    if (a->mUnk_480 != 0) {
        if (a->mUnk_488 != 0) {
            a->mUnk_488->mUnk_484 = a->mUnk_484;
        }
        if (a->mUnk_484 != 0) {
            a->mUnk_484->mUnk_488 = a->mUnk_488;
        }
        if (a->mUnk_480->mUnk_0000 == (Unk02003260A *) a) {
            a->mUnk_480->mUnk_0000 = a->mUnk_484;
        }
        a->mUnk_480 = 0;
    }
    func_0200568c((Unk02003260A *) a);
    return a;
}

UnkStruct_020b0264 *func_020b0264(UnkStruct_020b0264 *a) {
    *(const void **) a = data_020ef5b0;
    *(const void **) &a->mUnk_008 = data_020ef754;
    *(const void **) &a->mUnk_2b8 = data_020ef76c;
    *(const void **) &a->mUnk_344 = data_020ef794;
    if (a->mUnk_480 != 0) {
        if (a->mUnk_488 != 0) {
            a->mUnk_488->mUnk_484 = a->mUnk_484;
        }
        if (a->mUnk_484 != 0) {
            a->mUnk_484->mUnk_488 = a->mUnk_488;
        }
        if (a->mUnk_480->mUnk_0000 == (Unk02003260A *) a) {
            a->mUnk_480->mUnk_0000 = a->mUnk_484;
        }
        a->mUnk_480 = 0;
    }
    func_0200568c((Unk02003260A *) a);
    return a;
}

s32 func_020b024c(UnkStruct_020b0264 *a) {
    if (a->mUnk_498 != 0) {
        s32 r = a->mUnk_498->mUnk_14;
        if (r != 0) {
            return r;
        }
    }
    return 0;
}

void func_020b003c(UnkStruct_020b0264 *a) {
    Vec3 v;
    Vec3 u;
    Vec3 w;
    Vec3 x;
    Vec3 y;
    Vec3 z;
    Vec3 *p;
    s32 e;
    s32 t;
    if (a->mUnk_4a3 == 0 && a->mUnk_2f8 != 0) {
        if (a->mUnk_2f8->mUnk_1a2d != 0) {
            a->mUnk_2bf &= ~1;
        } else {
            t = func_020b024c(a) > 0 ? 1 : 0;
            if (t != 0) {
                a->mUnk_2bf |= 1;
            } else {
                a->mUnk_2bf &= ~1;
            }
        }
    }
    func_02004a24((UnkStruct_02007bc4 *) a);
    func_02004768((UnkStruct_02007bc4 *) a);
    switch (a->mUnk_490) {
        case 1: {
            if (a->mUnk_4a0 < 60 && func_02007818(&a->mUnk_4a4) != 0) {
                a->mUnk_4b0 += a->mUnk_4ac;
                a->mUnk_4ac -= 17;
                p = func_020077c8(&a->mUnk_4a4);
                v.x = p->x;
                v.y = p->y;
                v.z = p->z;
                v.y += 0x4000;
                p = a->func_02002544();
                w.x = p->x;
                w.y = p->y;
                w.z = p->z;
                func_020b141c(&v, &w);
                func_020b1344(&v, 0x2000);
                p = a->func_02002544();
                x.x = p->x;
                x.y = p->y;
                x.z = p->z;
                func_020b1434(&v, &x);
                a->func_02002474(&v);
            } else {
                a->mUnk_418 |= 4;
                a->mUnk_490 = 3;
            }
            a->mUnk_4a0++;
            break;
        }
        case 2: {
            if (a->mUnk_4a0 < 60 && func_02007818(&a->mUnk_4a4) != 0) {
                e = (60 - a->mUnk_4a0) << 12;
                p = func_020077c8(&a->mUnk_4a4);
                u.x = p->x;
                u.y = p->y;
                u.z = p->z;
                u.y += 0x5000;
                p = a->func_02002544();
                y.x = p->x;
                y.y = p->y;
                y.z = p->z;
                func_020b141c(&u, &y);
                func_020b1344(&u, e);
                p = a->func_02002544();
                z.x = p->x;
                z.y = p->y;
                z.z = p->z;
                func_020b1434(&u, &z);
                a->func_02002474(&u);
            } else {
                a->mUnk_490 = 4;
            }
            a->mUnk_4a0++;
            break;
        }
        case 0:
        case 3:
        case 4:
            break;
    }
}

void func_020b0018(UnkStruct_020b0264 *a) {
    if (a->mUnk_4b4[a->mUnk_3f8] != 0) {
        a->UnkStruct_0200568c::func_020045d4();
    }
}

// non-matching: size: the halfword at +0x410 is in r4 and the byte at +0x412 in r6, not r6 and r4; the masked halves of
// the halfword at +4 of the +0x480 member stay in registers, with no stores to sp+16, sp+20 and sp+28; 8 bytes smaller
void func_020afdf0(UnkStruct_020b0264 *a) {
    Vec3 v;
    Vec3 *p;
    u32 f;
    u8 n;
    u16 c;
    s32 t;
    s32 d;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 r;
    s32 g;
    s32 v7;
    u16 k;
    Unk020519ccG *q;
    f = a->mUnk_418;
    if ((f & 3) == 0) {
        return;
    }
    if ((f & 0xe000) != 0) {
        return;
    }
    if (a->mUnk_498 == 0) {
        return;
    }
    a->mUnk_0a2 = a->mUnk_40c;
    a->mUnk_08c |= 0x100;
    func_02006fc8(&a->mUnk_008, a->mUnk_40e);
    if (a->mUnk_494 != 0 && a->mUnk_494->mUnk_12 == 1) {
        c = a->mUnk_410;
        n = a->mUnk_412;
        if (a->mUnk_4a2 != 0 && (a->mUnk_2f8 != 0 ? a->mUnk_2f8->mUnk_1a2d : 0) == 0) {
            q = a->mUnk_480;
            t = q->mUnk_0006;
            d = (t << 14) / (t + n);
            v1 = c & 0x1f;
            v2 = (c & 0x3e0) >> 5;
            v3 = (c & 0x7c00) >> 10;
            k = q->mUnk_0004;
            v4 = k;
            v4 &= 0x1f;
            v5 = k;
            v5 &= 0x3e0;
            v5 >>= 5;
            v6 = (k & 0x7c00) >> 10;
            r = v1 + (((v4 - v1) * d) >> 14);
            g = v2 + (((v5 - v2) * d) >> 14);
            v7 = v3 + (((v6 - v3) * d) >> 14);
            if (r > 31) {
                r = 31;
            } else if (r < 0) {
                r = 0;
            }
            if (g > 31) {
                g = 31;
            } else if (g < 0) {
                g = 0;
            }
            if (v7 > 31) {
                v7 = 31;
            } else if (v7 < 0) {
                v7 = 0;
            }
            c = (v7 << 10) | (g << 5) | r;
            if (n > t) {
                n = (u8) n;
            } else {
                n = (u8) t;
            }
        }
        a->mUnk_0a4 = c;
        a->mUnk_0a0 = n;
        a->mUnk_08c |= 0x100;
    }
    p = a->func_02002544();
    v = *p;
    v.y += a->mUnk_4b0;
    func_0200702c(&a->mUnk_008, &v);
    func_020071f8(&a->mUnk_008, 0, 0, 3, 1, a->mUnk_41f, 0);
    if (a->mUnk_490 != 0) {
        func_02007484(&a->mUnk_008, v.z, 3);
    } else if (a->mUnk_498->mUnk_10 == 1) {
        func_02007484(&a->mUnk_008, v.z, 3);
    } else if (a->mUnk_498->mUnk_10 == 0) {
        func_02007484(&a->mUnk_008, v.z - 0x1f4000, 3);
    }
}

void func_020afddc(UnkStruct_020b0264 *a, UnkStruct_B *b) {
    if (b->mUnk_04 == 1) {
        func_020afb60(a, b->mUnk_34);
    }
}

s32 func_020afdcc(UnkStruct_020b0264 *a) {
    func_02004058();
    return 1;
}

s32 func_020afd70(UnkStruct_020b0264 *a, s32 b) {
    if (a->UnkStruct_0200568c::func_02003e88(b) != 0) {
        return 1;
    }
    if (a->mUnk_494->mUnk_18 != 0 && func_0200405c(a) != 0 && data_020f18b8 != 0) {
        data_020f18c8->vfunc_30(b, a->mUnk_494->mUnk_18, a);
        return 1;
    }
    return 0;
}

void func_020afd14(UnkStruct_020b0264 *a) {
    if (a->mUnk_2f8 != 0) {
        Unk02040018F t = func_020567c4(&a->mUnk_2f8, a->func_02002544());
        a->mUnk_35c = t.mUnk_00;
        a->mUnk_360 = t.mUnk_04;
        a->mUnk_364 = a->func_02002544()->z;
    }
}

void func_020afc34(UnkStruct_020b0264 *a, UnkStruct_02007bc4 *b) {
    s32 i;
    s32 e;
    Unk020194b0 *m;
    Unk020194b0 *n;
    i = b->vfunc_34();
    m = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[i]];
    func_02019448(m, a->func_020022a4());
    if (a->mUnk_494->mUnk_22 == 1) {
        e = a->mUnk_494->mUnk_24;
        func_02017b34(&data_020f18ac->mUnk_60dc[i])->vfunc_130();
        UnkStruct_020b7ac8 o;
        o.UnkStruct_020b7ac8::func_v2(0x38);
        n = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[i]];
        func_02019920(n, n->mUnk_9e4 + e);
        func_02070884(data_020f4724, data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[i]].mUnk_9e4);
    }
}

void func_020afb60(UnkStruct_020b0264 *a, UnkStruct_02007bc4 *b) {
    s32 v;
    s32 x;
    UnkStruct_020f18c8 *l;
    a->mUnk_2bf &= ~1;
    v = a->mUnk_494->mUnk_20;
    if (v == 0) {
        func_020afc34(a, b);
        a->mUnk_418 |= 4;
        a->mUnk_490 = 3;
        a->mUnk_4a0 = 0;
    } else if (v == 1) {
        func_020afc34(a, b);
        func_02007830(&a->mUnk_4a4, b);
        a->mUnk_4ac = 0x200;
        a->mUnk_4b0 = 0;
        a->mUnk_490 = 1;
        a->mUnk_4a0 = 0;
    } else if (v == 2) {
        func_020afc34(a, b);
        a->mUnk_490 = 4;
        a->mUnk_4a0 = 0;
        l = data_020f18c8;
        x = b->vfunc_34();
        l->vfunc_61(x, a->func_020022a4());
        a->mUnk_418 |= 4;
    }
}

Unk020519ccG::Unk020519ccG() {
    mUnk_0000 = 0;
    mUnk_0004 = 0x7fff;
    mUnk_0006 = 0;
    mUnk_0008 = 0;
}

Unk020519ccG::~Unk020519ccG() {
    while (mUnk_0000 != 0) {
        if (mUnk_0000 != 0) {
            mUnk_0000->vfunc_04();
        }
    }
}

void func_020afaf4(Unk020519ccG *a) {
    Unk02003260A *p;
    for (p = a->mUnk_0000; p != 0; p = p->mUnk_484) {
        p->vfunc_ac();
    }
    for (p = a->mUnk_0000; p != 0; p = p->mUnk_484) {
        p->vfunc_108();
    }
}

void func_020afacc(Unk020519ccG *a) {
    Unk02003260A *p;
    func_020afa7c(a);
    for (p = a->mUnk_0000; p != 0; p = p->mUnk_484) {
        p->vfunc_114();
    }
}

void func_020afaa8(Unk020519ccG *a) {
    Unk02003260A *p;
    for (p = a->mUnk_0000; p != 0; p = p->mUnk_484) {
        p->vfunc_118();
    }
}

void func_020afa7c(Unk020519ccG *a) {
    if (a->mUnk_0008 > 0) {
        a->mUnk_0008--;
        return;
    }
    if (a->mUnk_0006 != 0) {
        a->mUnk_0006 = 0;
        a->mUnk_0008 = 0x12c;
        return;
    }
    a->mUnk_0006 = 31;
    a->mUnk_0008 = 2;
}

Unk02005450B **func_020afa70(UnkStruct_020b0264 *a) {
    return a->mUnk_4b4;
}

void func_020afa6c(UnkStruct_020b0264 *a) {}

s32 func_020afa60(UnkStruct_020b0264 *a) {
    return a->mUnk_494->mUnk_08;
}

s32 func_020afa54(UnkStruct_020b0264 *a) {
    return a->mUnk_48c;
}

s32 func_020afa48(UnkStruct_020b0264 *a) {
    return a->mUnk_48c;
}

Unk020af558A::Unk020af558A() {
    mUnk_b8 = 0;
    mUnk_bc = 0;
}

Unk020af558A::~Unk020af558A() {
    func_020af558(this);
}

// non-matching: size, frame: the loop counter is at sp+0, not sp+20; the pointer from func_0206b314 is at sp+8, not
// sp+16; the 0x800 additions take a register or an immediate, not a zero word loaded from sp+64 to sp+92; 12 bytes
// larger
void func_020af688(Unk020af558A *a) {
    s32 c = a->mUnk_b8;
    s32 d;
    s32 p1;
    s32 p2;
    s32 p3;
    Unk020655e0B *f;
    s32 i;
    s32 v1;
    s32 v2;
    s32 n;
    Unk020655e0C *e;
    s64 m;
    u32 h;
    s32 x;
    s32 g;
    u16 s;
    Vec3 v;
    Vec3 *p;
    u32 k;
    for (i = 0; i < a->mUnk_bc; i++) {
        e = &a->mUnk_00[i].mUnk_00_b;
        if (func_0206efd8(e) != 0 && c >= 0) {
            f = func_0206b314(&func_0200780c(&a->mUnk_a0)->mUnk_19b0, e);
            if (f == 0) {
                continue;
            }
            p = func_0200780c(&a->mUnk_a0)->vfunc_15();
            v.x = p->x;
            v.y = p->y;
            v.z = p->z;
            p = func_020077c8(&a->mUnk_a0);
            v1 = p->x;
            v2 = p->z;
            v.z -= 0x1000;
            s = i * a->mUnk_be;
            if (a->mUnk_bc == 2) {
                s += 0xc000;
            }
            p1 = 0x1000;
            p2 = 30;
            p3 = f->mUnk_80;
            if (c < 30) {
                d = 30 - c;
                s += ((d * d) & 0xfff) << 4;
                x = (s >> 4) << 1;
                m = d * d * 0x40 + 0x8000;
                v.x += MUL_FIXED12_ROUNDED_S64(data_020df688[x], m);
                v.z -= MUL_FIXED12_ROUNDED_S64(data_020df688[x + 1], m);
                p2 = (u16) ((c * 30) / 30);
                p3 = (u16) (((u32) d << 27) >> 16);
                a->mUnk_c0 = a->mUnk_b8 + 1;
                if (c == 29) {
                    a->mUnk_a8.func_v2(0x12);
                }
            } else {
                k = a->mUnk_c0;
                if ((u32) c < k + 50) {
                    x = (s >> 4) << 1;
                    v.x += (s32) ((((s64) data_020df688[x] << 15) + 0x800) >> 12);
                    v.z -= (s32) ((((s64) data_020df688[x + 1] << 15) + 0x800) >> 12);
                    p3 = 0;
                } else {
                    h = k;
                    h += 60;
                    if ((u32) c < h) {
                        x = (s >> 4) << 1;
                        v.x += (s32) ((((s64) data_020df688[x] << 15) + 0x800) >> 12);
                        v.z -= (s32) ((((s64) data_020df688[x + 1] << 15) + 0x800) >> 12);
                        g = (u16) ((((s32) h - c) << 15) / 10);
                        g = g >> 4;
                        p1 = 0x1000 + data_020df688[g * 2];
                        p3 = (u16) (p3 - 0x800);
                    } else if ((u32) c < k + 100) {
                        n = (k + 100) - c;
                        x = (s >> 4) << 1;
                        v.x += (s32) ((((s64) data_020df688[x] << 15) + 0x800) >> 12);
                        v.z -= (s32) ((((s64) data_020df688[x + 1] << 15) + 0x800) >> 12);
                        d = 40 - n;
                        v.x = (v.x * n + v1 * d) / 40;
                        v.z = (v.z * n + (v2 - 0x1000) * d) / 40;
                        p1 = (n << 12) / 40;
                        p3 = (u16) (p3 - 0x800);
                    }
                }
            }
            func_0206ec18(e, &v);
            func_0206eb08(e, p1);
            func_0206e928(e, p2);
            f->mUnk_80 = p3;
            if (c == a->mUnk_c0 + 100) {
                func_0206e858((Unk0206b4acB *) e);
            }
        }
        s = s + a->mUnk_be;
        c -= 10;
    }
    a->mUnk_b8 = a->mUnk_b8 + 1;
}
