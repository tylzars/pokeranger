#include "main/code_020147d4.h"
#include "main/code_020184c8.h"
#include "main/code_0201950c.h"
#include "main/code_020878ac.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020d579c.h"
#include "main/code_020d59ac.h"
#include "main/code_020d93b4.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020555a8.h"
#include "main/code_02000ec0.h"
#include "main/code_02002000.h"
#include "main/code_02007bc4.h"
#include "main/code_02008c90.h"
#include "main/code_02015000.h"
#include "main/code_02016000.h"
#include "main/code_02017000.h"
#include "main/code_02017a30.h"
#include "main/code_02017b34.h"
#include "main/code_02017fd0.h"
#include "main/code_02018000.h"
#include "main/code_0201800c.h"
#include "main/code_02019000.h"
#include "main/code_0201a000.h"
#include "main/code_0201a654.h"
#include "main/code_0201a3d8.h"
#include "main/code_0201a5c8.h"
#include "main/code_02019218.h"
#include "main/code_02098000.h"
#include "main/code_020cf000.h"
#include "main/code_020b12fc.h"
#include "main/code_020029a8.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020179d8.h"
#include "main/code_02070000.h"
#include "cpu_copy_fill_2.h"
#include "file_archive_access_7.h"
#include "main/code_02002e6c.h"
#include "main/code_0201b854.h"
#include "main/code_0204efa8.h"
#include "main/code_02092d04.h"
#include "main/code_020982c0.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_0207018c.h"
#include "main/code_02097f74.h"
#include "main/code_020a2fb4.h"
#include "main/code_02012ef4.h"
#include "main/code_02001afc.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline u32 func_020147d4_inline(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

static inline s32 func_020147d4_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

// non-matching: size, frame: the loop body reloads the first Vec3 word and r7 holds the second; the third is spilled at
// sp+0 (the first and second are spilled at sp+0 and sp+4 and the first is held in r7); 4 bytes smaller, frame 8 bytes
// smaller
s32 func_02015c08(Unk02017a30 *a) {
    Vec3 v = a->mUnk_04;
    s32 n = a->mUnk_20;
    s32 i;
    for (i = 1; i < n; i++) {
        if (a->mUnk_24[i].mUnk_31 == 0) {
            UnkStruct_02007bc4 *o = func_02017b74(a, i);
            if (o != 0) {
                Vec3 w;
                Vec3 q;
                Vec3 *p;
                w.x = v.x;
                w.y = v.y;
                w.z = v.z;
                p = o->vfunc_130();
                q.x = p->x;
                q.y = p->y;
                q.z = p->z;
                func_020b141c(&w, &q);
                if (func_020b126c(&w) >= 0x1000) {
                    if (o->mUnk_464 == 0) {
                        return 1;
                    }
                    if (o->vfunc_b0() == 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

void func_02015b70(Unk02017a30 *a, s32 b) {
    u32 i;
    if (b != 0) {
        for (i = 1; i < a->mUnk_20; i++) {
            s32 r = 0;
            u32 k = i * 0x68;
            u8 *e = (u8 *) a + k;
            s32 s = *(s32 *) (e + 0x24);
            if (s == 1 && *(u16 *) (e + 0x32) == 0xff00) {
                r = 1;
            }
            if (r != 0) {
                s = 0;
            } else if (s == 1 && *(u16 *) (e + 0x32) == 0xff02) {
                s = 0;
            } else if (s == 1 && *(e + 0x89) == 0) {
                s = 1;
            } else {
                s = 0;
            }
            if (s != 0) {
                func_02017ce8((Unk02017a30B *) ((u8 *) a + 0x24 + k));
            }
        }
    } else {
        for (i = 1; i < a->mUnk_20; i++) {
            func_02017ce8(&a->mUnk_24[i]);
        }
    }
}

void func_02015a90(Unk02017a30 *a, s32 b) {
    Vec3 v = a->mUnk_04;
    u32 i;
    if (b != 0) {
        for (i = 1; i < a->mUnk_20; i++) {
            if (a->mUnk_24[i].mUnk_31 == 0) {
                UnkStruct_02007bc4 *o = func_02017b74(a, i);
                if (o != 0) {
                    Vec3 w;
                    Vec3 q;
                    Vec3 *p;
                    s32 t;
                    w.x = v.x;
                    w.y = v.y;
                    w.z = v.z;
                    p = o->vfunc_130();
                    q.x = p->x;
                    q.y = p->y;
                    q.z = p->z;
                    func_020b141c(&w, &q);
                    w.y = 0;
                    if (func_020b126c(&w) < 0x2000) {
                        t = 0;
                    } else {
                        t = func_020b126c(&w) / 30;
                    }
                    func_02002a50(data_020f1884, o, &v, t);
                }
            }
        }
    } else {
        for (i = 1; i < a->mUnk_20; i++) {
            if (a->mUnk_24[i].mUnk_31 == 0) {
                UnkStruct_02007bc4 *o = func_02017b74(a, i);
                if (o != 0) {
                    func_02002af4(data_020f1884, o, &v);
                }
            }
        }
    }
}

void func_02015a0c(Unk02017a30 *a) {
    s32 f = 0;
    Vec3 v;
    u32 i;
    UnkStruct_02007bc4 *o = func_02017b74(a, 0);
    Vec3 *p;
    if (o != 0) {
        p = o->vfunc_130();
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
    } else {
        p = &a->mUnk_04;
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
    }
    for (i = 1; i < a->mUnk_20; i++) {
        if (a->mUnk_24[i].mUnk_31 != 0) {
            func_02017c34(&a->mUnk_24[i], &v);
            f = 1;
        }
    }
    if (f != 0) {
        func_0201665c(a);
        a->mUnk_9e8 = 600;
    }
}

void func_0201592c(Unk02017a30 *a) {
    s32 n = a->mUnk_20;
    if (n > 0) {
        s32 i;
        s32 x;
        s32 y;
        s32 z;
        s32 u;
        s32 v;
        s32 w;
        Vec3 *p;
        Unk02017a30C *e;
        func_02015cb4(a);
        for (i = 0; i < n; i++) {
            func_02017e9c(&a->mUnk_24[i]);
        }
        if (func_02016740(a) < 1) {
            p = &a->mUnk_04;
            x = p->x;
            y = p->y;
            z = p->z;
        } else {
            s32 k;
            i = 0;
            if (func_02016740(a) <= 0) {
                i = func_02016740(a) - 1;
            }
            k = a->mUnk_9f8 - i;
            if (k < 0) {
                k += 64;
            }
            e = &a->mUnk_a00[k];
            p = &e->mUnk_0c;
            x = p->x;
            y = p->y;
            z = p->z;
        }
        u = x >> 9;
        v = y >> 9;
        w = z >> 9;
        if (u != a->mUnk_9ec || v != a->mUnk_9f0 || w != a->mUnk_9f4) {
            a->mUnk_9ec = u;
            a->mUnk_9f0 = v;
            a->mUnk_9f4 = w;
            a->mUnk_9e8 = 0;
        } else {
            a->mUnk_9e8++;
        }
        a->mUnk_9e4++;
        func_02015d6c(a);
    }
}

void func_02015834(Unk02017a30 *a) {
    Unk020f18ac *g = data_020f18ac;
    func_02070884(data_020f4724, (g->mUnk_56ec + g->mUnk_56e6[a->mUnk_00])->mUnk_9e4);
    g = data_020f18ac;
    func_02070878(data_020f4724, (g->mUnk_56ec + g->mUnk_56e6[a->mUnk_00])->mUnk_9ec);
    if (func_02017a04(a) != -1) {
        g = data_020f18ac;
        func_0207082c(data_020f4724, (g->mUnk_56ec + g->mUnk_56e6[a->mUnk_00])->mUnk_9dc);
        g = data_020f18ac;
        func_02070820(data_020f4724, (g->mUnk_56ec + g->mUnk_56e6[a->mUnk_00])->mUnk_9dd);
        g = data_020f18ac;
        func_02070814(data_020f4724, (g->mUnk_56ec + g->mUnk_56e6[a->mUnk_00])->mUnk_9e1);
    } else {
        func_0207082c(data_020f4724, 0);
        func_02070820(data_020f4724, 0);
        func_02070814(data_020f4724, 0);
    }
}

void func_02015830() {}

void func_02015814(Unk02004000 *a, Unk02014c24 *b) {
    if (a->mUnk_64 != 0) {
        a->mUnk_64->vfunc_98(b);
    }
}

void func_020157b4(Unk020f18ac *a, Unk02014c24 *b) {
    MI_CpuFill8(b, 0, 0x30d4);
    func_02019e10(b);
    data_020f18c8->vfunc_98(b);
    func_020184c8(a->mUnk_60dc, b);
    func_02019960(a->mUnk_56ec, b);
    func_0201a6cc(data_020f18b0, b);
}

void func_0201579c(Unk020f18ac *a, Unk020f18ac *b) {
    MI_CpuCopy8(a, b, 0x260c);
    b->mUnk_0004 = func_02000ec0();
}

void func_02015730(Unk020f18ac *a, Unk020f18ac *b) {
    a->mUnk_0000 = b->mUnk_0000;
    a->mUnk_0001 = b->mUnk_0001;
    a->mUnk_0002 = b->mUnk_0002;
    a->mUnk_0003 = b->mUnk_0003;
    a->mUnk_0004 = b->mUnk_0004;
    a->mUnk_0008 = b->mUnk_0008;
    a->mUnk_0009 = b->mUnk_0009;
    a->mUnk_000a = b->mUnk_000a;
    a->mUnk_000c = b->mUnk_000c;
    a->mUnk_000d = b->mUnk_000d;
    a->mUnk_000e = b->mUnk_000e;
    a->mUnk_000f = b->mUnk_000f;
    a->mUnk_0010 = b->mUnk_0010;
    a->mUnk_0014 = b->mUnk_0014;
    a->mUnk_0018 = b->mUnk_0018;
    func_02019ff8();
    func_0201a7d8(data_020f18b4);
}

s32 func_020155c8(Unk020f18ac *a, Unk020155c8 *b) {
    u8 *p = (u8 *) b + b->mUnk_10;
    u32 n = b->mUnk_14;
    Unk020982c0B *q = (Unk020982c0B *) ((u8 *) b + b->mUnk_18);
    Unk020b4f84 d;
    Unk020f18acC *v1;
    Unk020f18acC *e;
    u8 v2[12];
    u16 *r;
    u16 *s;
    s32 k;
    u32 i;
    s32 f;
    func_020b5124(&d);
    func_020b5148(&d, p, n);
    v1 = (Unk020f18acC *) func_020b4fb0(&d, data_020e5210);
    func_020d59ac(v2, func_020d579c((u8 *) v1, 0x30));
    k = 0;
    for (i = 0; i < 10; i++) {
        s32 c = (s8) v2[i];
        if (c < 48 || c > 57) {
            break;
        }
        k = k * 10 + (c - 48);
    }
    if (k - 1 >= 0 && k - 1 < 7) {
        e = &a->mUnk_0018.mUnk_00[k - 1];
        if (e->mUnk_000 != 0) {
            f = 1;
        } else {
            f = 0;
        }
        MI_CpuCopy8(v1, e, 100);
        r = e->mUnk_06c;
        if (v1->mUnk_050 != 0) {
            e->mUnk_064 = r - e->mUnk_06c;
            s = func_02098350(data_020f474c, q, v1->mUnk_050);
            while (1) {
                *r = *s;
                if (*r == 0) {
                    break;
                }
                r++;
                s++;
            }
            r++;
        } else {
            e->mUnk_064 = 0;
        }
        if (v1->mUnk_054 != 0) {
            e->mUnk_066 = r - e->mUnk_06c;
            s = func_02098350(data_020f474c, q, v1->mUnk_054);
            while (1) {
                *r = *s;
                if (*r == 0) {
                    break;
                }
                r++;
                s++;
            }
            r++;
        } else {
            e->mUnk_066 = 0;
        }
        if (v1->mUnk_060 != 0) {
            e->mUnk_068 = r - e->mUnk_06c;
            s = func_02098350(data_020f474c, q, v1->mUnk_060);
            while (1) {
                *r = *s;
                if (*r == 0) {
                    break;
                }
                r++;
                s++;
            }
            r++;
        } else {
            e->mUnk_068 = 0;
        }
        if (f == 0) {
            func_020154bc(a, k + 0x1038, 1);
        }
    }
    return k - 1;
}

void func_02015588(Unk020f18ac *a, s32 b) {
    s32 r = 0;
    if (b < 0x1039) {
    } else if (b <= 0x103f) {
        r = 1;
    }
    if (r != 0) {
        s32 d = b - 0x1039;
        if (d < 7) {
            MI_CpuFill8(&a->mUnk_0018.mUnk_00[d], 0, 0x56c);
        }
    }
}

s32 func_02015550(Unk020f18ac *a, s32 b) {
    s32 r = 0;
    if (b < 0x1039) {
    } else if (b <= 0x103f) {
        r = 1;
    }
    if (r != 0) {
        if (b == 0x1039) {
            return func_02015244(a);
        }
        return func_02015480(a, b);
    }
    return 0;
}

s32 func_02015500(Unk020f18ac *a, s32 b) {
    if (func_02015550(a, b) == 0) {
        return 0;
    }
    s32 r = 0;
    if (b < 0x1039) {
    } else if (b <= 0x103f) {
        r = 1;
    }
    if (r != 0) {
        s32 d = b - 0x1039;
        if (d < 7) {
            if ((a->mUnk_000a & (1 << d)) > 0) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

void func_020154bc(Unk020f18ac *a, s32 b, s32 c) {
    s32 r = 0;
    if (b < 0x1039) {
    } else if (b <= 0x103f) {
        r = 1;
    }
    if (r != 0) {
        s32 d = b - 0x1039;
        if (d < 7) {
            if (c != 0) {
                a->mUnk_000a |= 1 << d;
            } else {
                a->mUnk_000a &= ~(1 << d);
            }
        }
    }
}

s32 func_02015480(Unk020f18ac *a, s32 b) {
    s32 r = 0;
    if (b < 0x1039) {
    } else if (b <= 0x103f) {
        r = 1;
    }
    if (r != 0) {
        s32 d = b - 0x1039;
        if (d < 7) {
            if ((a->mUnk_000a & (1 << (d + 8))) > 0) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

void func_0201544c(Unk020f18ac *a, s32 b) {
    s32 r = 0;
    if (b < 0x1039) {
    } else if (b <= 0x103f) {
        r = 1;
    }
    if (r != 0) {
        s32 d = b - 0x1039;
        if (d < 7) {
            a->mUnk_000a |= 1 << (d + 8);
        }
    }
}

u16 *func_02015408(Unk020f18ac *a, s32 b) {
    s32 d;
    if (func_02015550(a, b) == 0) {
        return 0;
    }
    d = b - 0x1039;
    if (d < 0 || d >= 7) {
        return 0;
    }
    return &a->mUnk_0018.mUnk_00[d].mUnk_06c[a->mUnk_0018.mUnk_00[d].mUnk_064];
}

u16 *func_020153c4(Unk020f18ac *a, s32 b) {
    s32 d;
    if (func_02015550(a, b) == 0) {
        return 0;
    }
    d = b - 0x1039;
    if (d < 0 || d >= 7) {
        return 0;
    }
    return &a->mUnk_0018.mUnk_00[d].mUnk_06c[a->mUnk_0018.mUnk_00[d].mUnk_066];
}

u16 *func_02015380(Unk020f18ac *a, s32 b) {
    s32 d;
    if (func_02015550(a, b) == 0) {
        return 0;
    }
    d = b - 0x1039;
    if (d < 0 || d >= 7) {
        return 0;
    }
    return &a->mUnk_0018.mUnk_00[d].mUnk_06c[a->mUnk_0018.mUnk_00[d].mUnk_068];
}

u32 func_02015348(Unk020f18ac *a, s32 b) {
    s32 d;
    if (func_02015550(a, b) == 0) {
        return 0;
    }
    d = b - 0x1039;
    if (d < 0 || d >= 7) {
        return 0;
    }
    return a->mUnk_0018.mUnk_00[d].mUnk_058;
}

s32 func_02015338(Unk020f18ac *a) {
    return (a->mUnk_0009 & 1) > 0 ? 1 : 0;
}

void func_02015320(Unk020f18ac *a, s32 b) {
    if (b != 0) {
        a->mUnk_0009 |= 1;
    } else {
        a->mUnk_0009 &= ~1;
    }
}

s32 func_0201530c(Unk020f18ac *a) {
    if ((a->mUnk_0009 & 2) > 0) {
        return 1;
    }
    return 0;
}

void func_020152f4(Unk020f18ac *a, s32 b) {
    if (b != 0) {
        a->mUnk_0009 |= 2;
    } else {
        a->mUnk_0009 &= ~2;
    }
}

void func_020152dc(Unk020f18ac *a, s32 *b, s32 *c, s32 *d, s32 *e) {
    *b = a->mUnk_000c;
    *c = a->mUnk_000d;
    *d = a->mUnk_000e;
    *e = a->mUnk_000f;
}

void func_020152d4(Unk020f18ac *a) {
    a->mUnk_0008 = 0;
}

void func_0201529c(Unk020f18ac *a) {
    s32 v[4];
    a->mUnk_0008 = 1;
    if (func_020cf3b4(v) == 0) {
        a->mUnk_000c = v[0];
        a->mUnk_000d = v[1];
        a->mUnk_000e = v[2];
        a->mUnk_000f = v[3];
    } else {
        a->mUnk_000c = 0;
        a->mUnk_000d = 1;
        a->mUnk_000e = 1;
        a->mUnk_000f = 0;
    }
}

void func_02015294(Unk020f18ac *a) {
    a->mUnk_0008 = 2;
}

s32 func_02015280(Unk020f18ac *a) {
    s32 r = 1;
    u8 s = a->mUnk_0008;
    if (s != 0 && s != 3) {
        r = 0;
    }
    return r;
}

s32 func_02015270(Unk020f18ac *a) {
    if (a->mUnk_0008 == 1) {
        return 1;
    }
    return 0;
}

s32 func_02015260(Unk020f18ac *a) {
    if (a->mUnk_0008 == 2) {
        return 1;
    }
    return 0;
}

void func_02015254(Unk020f18ac *a) {
    if (a->mUnk_0008 == 0) {
        a->mUnk_0008 = 3;
    }
}

s32 func_02015244(Unk020f18ac *a) {
    if (a->mUnk_0008 != 0) {
        return 1;
    }
    return 0;
}

void func_02014de0(Unk020f18ac *a, s32 b) {
    Unk02014de0A l;
    Unk02014c24 *t = (Unk02014c24 *) func_020b2118(0x30d4);
    Unk02014c24 *s = func_02019d08(data_020f18ac);
    s32 i;
    s32 j;
    t->mUnk_0000 = s->mUnk_0000;
    t->mUnk_0001 = s->mUnk_0001;
    t->mUnk_0002 = s->mUnk_0002;
    t->mUnk_0003 = s->mUnk_0003;
    t->mUnk_0004 = s->mUnk_0004;
    t->mUnk_0008 = s->mUnk_0008;
    t->mUnk_000c = s->mUnk_000c;
    t->mUnk_000e = s->mUnk_000e;
    t->mUnk_0030 = s->mUnk_0030;
    t->mUnk_0430 = s->mUnk_0430;
    t->mUnk_061c = s->mUnk_061c;
    t->mUnk_0641 = s->mUnk_0641;
    t->mUnk_0642 = s->mUnk_0642;
    t->mUnk_0644 = s->mUnk_0644;
    t->mUnk_0646 = s->mUnk_0646;
    t->mUnk_0648 = s->mUnk_0648;
    t->mUnk_0649 = s->mUnk_0649;
    t->mUnk_064a = s->mUnk_064a;
    t->mUnk_064b = s->mUnk_064b;
    t->mUnk_064c = s->mUnk_064c;
    t->mUnk_0650 = s->mUnk_0650;
    t->mUnk_0654 = s->mUnk_0654;
    t->mUnk_072a = s->mUnk_072a;
    t->mUnk_07bc = s->mUnk_07bc;
    t->mUnk_0cb8 = s->mUnk_0cb8;
    t->mUnk_0cbc = s->mUnk_0cbc;
    t->mUnk_0ec4 = s->mUnk_0ec4;
    t->mUnk_14e0 = s->mUnk_14e0;
    t->mUnk_150c = s->mUnk_150c;
    t->mUnk_151c = s->mUnk_151c;
    t->mUnk_1644 = s->mUnk_1644;
    t->mUnk_1e48 = s->mUnk_1e48;
    t->mUnk_14e0.mUnk_00 = 0;
    t->mUnk_150c.mUnk_00 = 0;
    t->mUnk_1644.mUnk_000 = 0;
    t->mUnk_1e48.mUnk_0000 = 0;
    t->mUnk_0646 = 999;
    t->mUnk_0648 = 0;
    t->mUnk_0649 = 0;
    func_020d93b4(&l, 12);
    t->mUnk_0ec4.mUnk_000 = 1;
    t->mUnk_0ec4.mUnk_002 = 1;
    t->mUnk_0ec4.mUnk_01c = 1;
    t->mUnk_0ec4.mUnk_01d = 0;
    t->mUnk_0ec4.mUnk_054 = 0;
    t->mUnk_0ec4.mUnk_056 = 0;
    t->mUnk_0ec4.mUnk_058 = 0;
    t->mUnk_0ec4.mUnk_024 = 1;
    t->mUnk_0ec4.mUnk_028 = 0;
    func_020d93b4(l.mUnk_0c, 12);
    t->mUnk_0ec4.mUnk_02c = l.mUnk_0c[0];
    t->mUnk_0ec4.mUnk_02e = l.mUnk_0c[1];
    t->mUnk_0ec4.mUnk_030 = l.mUnk_0c[2];
    t->mUnk_0ec4.mUnk_032 = l.mUnk_0c[3];
    t->mUnk_0ec4.mUnk_034 = l.mUnk_0c[4];
    t->mUnk_0ec4.mUnk_036 = l.mUnk_0c[5];
    t->mUnk_0ec4.mUnk_020 = 0;
    t->mUnk_0ec4.mUnk_038 = l.mUnk_00;
    t->mUnk_0ec4.mUnk_03c = l.mUnk_04;
    t->mUnk_0ec4.mUnk_040 = l.mUnk_08;
    t->mUnk_0ec4.mUnk_044 = 0;
    t->mUnk_0ec4.mUnk_048 = t->mUnk_000c == 0 ? 1 : 2;
    t->mUnk_0ec4.mUnk_002++;
    t->mUnk_0ec4.mUnk_05c = 0;
    t->mUnk_0ec4.mUnk_05d = 0;
    t->mUnk_0ec4.mUnk_094 = 0;
    t->mUnk_0ec4.mUnk_096 = 0xff00;
    t->mUnk_0ec4.mUnk_098 = 0;
    t->mUnk_0ec4.mUnk_090 = 0;
    t->mUnk_0ec4.mUnk_091 = 0;
    {
        s32 v = 0;
        if (t->mUnk_000c == 0) {
            v = 0xc1;
        } else if (t->mUnk_000c == 1) {
            v = 0xbf;
        }
        t->mUnk_0ec4.mUnk_060 = v;
    }
    t->mUnk_0ec4.mUnk_064 = 1;
    t->mUnk_0ec4.mUnk_068 = 0;
    t->mUnk_0ec4.mUnk_06c = l.mUnk_00;
    t->mUnk_0ec4.mUnk_070 = l.mUnk_04;
    t->mUnk_0ec4.mUnk_074 = l.mUnk_08;
    t->mUnk_0ec4.mUnk_078 = 0;
    t->mUnk_0ec4.mUnk_07c = 0;
    t->mUnk_0ec4.mUnk_080 = 0;
    t->mUnk_0ec4.mUnk_084 = -1;
    t->mUnk_0ec4.mUnk_086 = -1;
    t->mUnk_0ec4.mUnk_088 = 0;
    t->mUnk_0ec4.mUnk_08c = 0;
    t->mUnk_151c.mUnk_00 = 1;
    t->mUnk_151c.mUnk_04 = b;
    t->mUnk_151c.mUnk_08 = 0;
    t->mUnk_151c.mUnk_10 = 0;
    t->mUnk_151c.mUnk_11 = 0;
    t->mUnk_151c.mUnk_0c = 0;
    t->mUnk_151c.mUnk_14 = 0;
    t->mUnk_151c.mUnk_18 = 0;
    t->mUnk_151c.mUnk_1c = 0;
    t->mUnk_151c.mUnk_20 = 0;
    t->mUnk_151c.mUnk_24 = 0;
    j = 0;
    for (i = 0; i < 32; i++) {
        t->mUnk_151c.mUnk_28[i] = j;
    }
    for (j = 0; j < 32; j++) {
        t->mUnk_151c.mUnk_a8[j] = 0;
    }
    func_02019d14(a, t);
    func_020b20cc(t);
}

s32 func_02014dc0(u32 a) {
    u32 i;
    for (i = 0; i < 4; i++) {
        if (a == data_020dd254[i]) {
            return 1;
        }
    }
    return 0;
}

void func_02014c24(Unk020f18ac *a, Unk02014c24 *b) {
    Unk02014c24 *t = (Unk02014c24 *) func_020b2118(0x30d4);
    s32 i;
    s32 j;
    func_020157b4(a, t);
    for (i = 0; i < 0x100; i++) {
        if (func_02014dc0(i) == 0) {
            b->mUnk_0030.mUnk_00[i] = t->mUnk_0030.mUnk_00[i];
        }
    }
    for (i = 0; i < 0x7b; i++) {
        b->mUnk_0430.mUnk_00[i] = t->mUnk_0430.mUnk_00[i];
    }
    for (j = 0; j < 0x25; j++) {
        b->mUnk_061c.mUnk_00[j] = t->mUnk_061c.mUnk_00[j];
    }
    b->mUnk_0641 = t->mUnk_0641;
    b->mUnk_0642 = t->mUnk_0642;
    b->mUnk_0644 = t->mUnk_0644;
    b->mUnk_064a = t->mUnk_064a;
    b->mUnk_064b = t->mUnk_064b;
    b->mUnk_064c = t->mUnk_064c;
    b->mUnk_0650 = t->mUnk_0650;
    for (j = 0; j < 0xd6; j++) {
        b->mUnk_0654.mUnk_00[j] = t->mUnk_0654.mUnk_00[j];
    }
    for (j = 0; j < 0x90; j++) {
        b->mUnk_072a.mUnk_00[j] = t->mUnk_072a.mUnk_00[j];
    }
    b->mUnk_07bc.mUnk_000 = t->mUnk_07bc.mUnk_000;
    b->mUnk_07bc.mUnk_004 = t->mUnk_07bc.mUnk_004;
    b->mUnk_07bc.mUnk_0b0 = t->mUnk_07bc.mUnk_0b0;
    b->mUnk_07bc.mUnk_0fc = t->mUnk_07bc.mUnk_0fc;
    b->mUnk_07bc.mUnk_454 = t->mUnk_07bc.mUnk_454;
    b->mUnk_07bc.mUnk_4c8 = t->mUnk_07bc.mUnk_4c8;
    for (i = 0; i < 65; i++) {
        b->mUnk_0cbc.mUnk_000[i].mUnk_00 = t->mUnk_0cbc.mUnk_000[i].mUnk_00;
        b->mUnk_0cbc.mUnk_000[i].mUnk_01 = t->mUnk_0cbc.mUnk_000[i].mUnk_01;
        b->mUnk_0cbc.mUnk_000[i].mUnk_04 = t->mUnk_0cbc.mUnk_000[i].mUnk_04;
    }
    func_020b20cc(t);
}

void func_02014c18(Unk020f18ac *a) {
    a->mUnk_7444 = 0;
}

void func_02014be4(Unk020f18ac *a) {
    if (func_0201a62c(data_020f18b0, 0x11000013) != 0) {
        func_0201a3d8(data_020f18b0, 0x11000007, a->mUnk_7444);
    }
}

void func_02014bd4(Unk020f18ac *a) {
    a->mUnk_7444++;
}

void func_02014bd0(void *a) {}

Unk02017a30 *func_02014b78(Unk02017a30 *a) {
    Unk02017a30B *p = a->mUnk_24;
    do {
        p->mUnk_04.mUnk_00 = 0;
        p->mUnk_14.mUnk_00 = 0;
        p->mUnk_14.mUnk_08 = 0;
        p->mUnk_14.mUnk_0c = 0;
        p->mUnk_14.mUnk_10.z = 0;
        p->mUnk_14.mUnk_10.y = p->mUnk_14.mUnk_10.z;
        p->mUnk_14.mUnk_10.x = p->mUnk_14.mUnk_10.y;
        func_02017fd0((Unk02017fd0 *) p);
        p++;
    } while (p != &a->mUnk_24[24]);
    func_020dab14((u8 *) a->mUnk_a00, 0x40, 0x24, (void (*)(void *)) func_02014bd0, func_02014938);
    return a;
}

Unk020f18ac *func_02014974(Unk020f18ac *a) {
    FSFile f;
    Unk020b4f84 d;
    Unk020194b0 *p;
    Unk02017a30 *q;
    s32 i;
    s32 j;
    s32 k;
    u32 s;
    u8 *t;
    a->mUnk_56e0 = 0;
    p = a->mUnk_56ec;
    p->mUnk_000 = 0;
    p->mUnk_9d4 = 0;
    p->mUnk_9d8 = 1;
    p->mUnk_9da = 1;
    p->mUnk_9e2 = 1;
    p->mUnk_9e4 = 1;
    p->mUnk_9e6 = 100;
    p->mUnk_9e8 = 100;
    p->mUnk_9ea = 1;
    p->mUnk_9ec = 1;
    p->mUnk_9ee = 2;
    p->mUnk_002 = 0;
    for (i = 0; i < 0x100; i++) {
        p->mUnk_024[i] = 0;
    }
    for (j = 0; j < 0x7b; j++) {
        p->mUnk_424[j] = 0;
    }
    for (k = 0; k < 0x25; k++) {
        p->mUnk_610[k] = 0;
    }
    for (j = 0; j < 0xd6; j++) {
        p->mUnk_635[j] = 0;
    }
    for (k = 0; k < 0x31; k++) {
        p->mUnk_70b[k] = 0;
    }
    q = a->mUnk_60dc;
    func_020dab14((u8 *) q, 1, 0x1340, (void (*)(void *)) func_02014b78, (void (*)(void *)) func_02014918);
    func_02018830(q, 0);
    func_0201802c(a->mUnk_7450);
    data_020f18ac = a;
    a->mUnk_7440 = 0;
    a->mUnk_56e1 = 2;
    func_020b46d8(&f, data_020e51c4);
    a->mUnk_742c = func_020b20e8(func_020147d4_inline(&f, 1));
    func_020b44a0(&f, a->mUnk_742c, 0);
    DC_FlushRange(a->mUnk_742c, func_020b4554(&f));
    s = func_020b4554(&f);
    t = (u8 *) a->mUnk_742c;
    func_020b5124(&d);
    func_020b5148(&d, t, s);
    a->mUnk_7430 = func_020b4fb0(&d, data_020e51dc);
    a->mUnk_7434 = *(u16 *) func_020b4fb0(&d, data_020e51e8);
    a->mUnk_7438 = (Unk020f18acB *) func_020b4fb0(&d, data_020e51f4);
    a->mUnk_743c = *(u16 *) func_020b4fb0(&d, data_020e5200);
    if (func_020147d4_inline2(&f)) {
        FS_CloseFile(&f);
    }
    func_02014c18(a);
    func_02019fcc(a);
    func_02019de8(a);
    return a;
}

Unk020f18ac *func_0201493c(Unk020f18ac *a) {
    data_020f18ac = 0;
    func_020b20cc(a->mUnk_742c);
    func_020daa10((u8 *) a->mUnk_60dc, 1, 0x1340, (void (*)(void *)) func_02014918);
    return a;
}

void func_02014938(void *a) {}

Unk02017a30 *func_02014918(Unk02017a30 *a) {
    func_020daa10((u8 *) a->mUnk_a00, 0x40, 0x24, func_02014938);
    return a;
}

s32 func_02014908(Unk020f18acB *a) {
    return a->mUnk_06 * 43 / 100;
}

s32 func_020148d4(Unk020f18ac *a) {
    if (a->mUnk_7440 == 0) {
        return 0;
    }
    if (func_0201a62c(data_020f18b0, 0x11000013) == 0) {
        return 1;
    }
    return 0;
}

Unk020f1898 *func_020147d4(Unk020f1898 *a) {
    FSFile f;
    Unk020b4f84 d;
    FSFile h;
    Unk020b4f84 g;
    data_020f1898 = a;
    func_020b46d8(&f, data_020e5098);
    a->mUnk_00 = func_020b20e8(func_020147d4_inline(&f, 1));
    func_020b44a0(&f, a->mUnk_00, 0);
    DC_FlushRange(a->mUnk_00, func_020b4554(&f));
    {
        u32 s = func_020b4554(&f);
        u8 *p = (u8 *) a->mUnk_00;
        func_020b5124(&d);
        func_020b5148(&d, p, s);
    }
    a->mUnk_08 = func_020b4fb0(&d, data_020e50ac);
    if (func_020147d4_inline2(&f)) {
        FS_CloseFile(&f);
    }
    func_020b46d8(&h, data_020e50b8);
    a->mUnk_04 = func_020b20e8(func_020147d4_inline(&h, 1));
    func_020b44a0(&h, a->mUnk_04, 0);
    DC_FlushRange(a->mUnk_04, func_020b4554(&h));
    {
        u32 s = func_020b4554(&h);
        u8 *p = (u8 *) a->mUnk_04;
        func_020b5124(&g);
        func_020b5148(&g, p, s);
    }
    a->mUnk_0c = (s32) func_020b4fb0(&g, data_020e50cc);
    if (func_020147d4_inline2(&h)) {
        FS_CloseFile(&h);
    }
    return a;
}
