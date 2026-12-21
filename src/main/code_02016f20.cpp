#include "main/code_02058918.h"
#include "main/code_02016f20.h"
#include "main/code_02007818.h"
#include "main/code_02017a88.h"
#include "main/code_02017b34.h"
#include "main/code_02017fd0.h"
#include "main/code_020179d8.h"
#include "main/code_020194b0.h"
#include "main/code_02092d04.h"
#include "main/code_020d93b4.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02059db8.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0202c408.h"
#include "main/code_02007bc4.h"
#include "main/code_02017af0.h"

#pragma thumb on

static inline UnkStruct_02007bc4 *func_02017b74_inline(Unk02017a30 *a, u32 b) {
    if (func_02007818((u8 *) &a->mUnk_24[b] + 4)) {
        return a->mUnk_24[b].mUnk_04.mUnk_00;
    }
    return 0;
}

void func_02016f20(Unk02017a30 *a, Unk02003260A *b, s32 c) {
    u32 i;
    Unk02017a30B t;
    if (c < 0 && (u32) c >= a->mUnk_20) {
        return;
    }
    for (i = 0; i < a->mUnk_20; i++) {
        if (func_02017b74_inline(a, i) == b) {
            s32 j;
            t.mUnk_04.mUnk_00 = 0;
            t.mUnk_14.mUnk_00 = 0;
            t.mUnk_14.mUnk_08 = 0;
            t.mUnk_14.mUnk_0c = 0;
            t.mUnk_14.mUnk_10.x = t.mUnk_14.mUnk_10.y = t.mUnk_14.mUnk_10.z = 0;
            func_02017fd0((Unk02017fd0 *) &t);
            j = i;
            while (c != j) {
                if (c < j) {
                    t = a->mUnk_24[j - 1];
                    a->mUnk_24[j - 1] = a->mUnk_24[j];
                    a->mUnk_24[j] = t;
                    j--;
                } else {
                    t = a->mUnk_24[j + 1];
                    a->mUnk_24[j + 1] = a->mUnk_24[j];
                    a->mUnk_24[j] = t;
                    j++;
                }
            }
            func_02017a88(a);
            return;
        }
    }
}

void func_02017244(Unk02017a30 *a, Unk02003260A *b) {
    u32 i;
    for (i = 0; i < a->mUnk_20; i++) {
        if (func_02017b74_inline(a, i) == b) {
            func_020172b4(a, i);
            if (b->vfunc_08() == 2) {
                b->vfunc_38(-1);
                ((UnkStruct_02007bc4 *) b)->vfunc_190(0xff);
            }
            return;
        }
    }
}

void func_020172b4(Unk02017a30 *a, u32 b) {
    for (; b < a->mUnk_20 - 1; b++) {
        a->mUnk_24[b] = a->mUnk_24[b + 1];
    }
    func_02017fd0((Unk02017fd0 *) &a->mUnk_24[a->mUnk_20 - 1]);
    a->mUnk_20--;
    func_02017a88(a);
}

s32 func_02017364(Unk02017a30 *a, Unk02003260A *b, s32 c) {
    Unk020175a8A t;
    u16 v[6];
    s32 i;
    s32 x;
    s32 k;
    Unk02059db8E *r;
    s32 m = b->vfunc_08();
    if (m != 1 && m == 2) {
        r = b->mUnk_2f8->mUnk_19e4;
        t.mUnk_04 = 2;
        t.mUnk_08 = 0;
        func_020d93b4(v, 12);
        t.mUnk_0c.mUnk_00[0] = v[0];
        t.mUnk_0c.mUnk_00[1] = v[1];
        t.mUnk_0c.mUnk_00[2] = v[2];
        t.mUnk_0c.mUnk_00[3] = v[3];
        t.mUnk_0c.mUnk_00[4] = v[4];
        t.mUnk_0c.mUnk_00[5] = v[5];
        t.mUnk_00 = a->mUnk_00;
        t.mUnk_28.mUnk_00s[0] = b->vfunc_10();
        k = b->vfunc_10();
        x = -1;
        if (k == x && b->mUnk_48c == 2) {
            x = b->mUnk_55c;
        }
        t.mUnk_28.mUnk_00s[1] = x;
        t.mUnk_28.mUnk_04 = func_02058cf0(r, b);
        t.mUnk_18.mUnk_00.x = 0;
        t.mUnk_18.mUnk_00.y = 0;
        t.mUnk_18.mUnk_00.z = 0;
        t.mUnk_24 = 0;
        i = func_020175a8(a, &t, b->mUnk_478, c);
        func_02007830((Unk02003260G *) &a->mUnk_24[i].mUnk_04, b);
        ((UnkStruct_02007bc4 *) b)->vfunc_190(i);
        b->vfunc_38(a->mUnk_00);
        return i;
    }
    return 0;
}

s32 func_02017450(Unk02017a30 *a, Unk02017450A *b, u16 c, s32 d) {
    s32 i;
    if (d == -1) {
        d = a->mUnk_20;
    }
    if (a->mUnk_20 == 24) {
        a->mUnk_20 = 23;
    }
    for (i = a->mUnk_20; i >= d; i--) {
        a->mUnk_24[i + 1] = a->mUnk_24[i];
    }
    func_02017fd0((Unk02017fd0 *) &a->mUnk_24[d]);
    a->mUnk_24[d].mUnk_00 = 1;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00.mUnk_00 = b->mUnk_00;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00.mUnk_04 = b->mUnk_04;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = b->mUnk_08;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00.mUnk_0c = b->mUnk_0c;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00.mUnk_18 = b->mUnk_18;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00.mUnk_1c = b->mUnk_1c;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00.mUnk_20 = b->mUnk_20;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00.mUnk_24 = b->mUnk_24;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00.mUnk_26 = b->mUnk_26;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00.mUnk_28 = b->mUnk_28;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00.mUnk_2a = b->mUnk_2a;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00.mUnk_2c = b->mUnk_2c;
    a->mUnk_24[d].mUnk_34.mUnk_30 = 0;
    a->mUnk_24[d].mUnk_34.mUnk_31 = 0;
    a->mUnk_24[d].mUnk_0e = c;
    a->mUnk_20++;
    func_02017a88(a);
    return d;
}

enum Unk020175a8E { Unk020175a8E_0 };

s32 func_020175a8(Unk02017a30 *a, Unk020175a8A *b, u16 c, s32 d) {
    s32 i;
    if (d == -1) {
        d = a->mUnk_20;
    }
    if (a->mUnk_20 == 24) {
        a->mUnk_20 = 23;
    }
    for (i = a->mUnk_20; i >= d; i--) {
        a->mUnk_24[i + 1] = a->mUnk_24[i];
    }
    func_02017fd0((Unk02017fd0 *) &a->mUnk_24[d]);
    a->mUnk_24[d].mUnk_00 = 2;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00B.mUnk_00 = b->mUnk_00;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00B.mUnk_04 = b->mUnk_04;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00B.mUnk_08 = b->mUnk_08;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c = b->mUnk_0c;
    a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00B.mUnk_18 = b->mUnk_18;
    {
        Unk020175a8E e;
        s32 y;
        a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00B.mUnk_24 = b->mUnk_24;
        e = (Unk020175a8E) b->mUnk_28.mUnk_00;
        y = b->mUnk_28.mUnk_04;
        a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_00 = e;
        a->mUnk_24[d].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04 = y;
    }
    a->mUnk_24[d].mUnk_0e = c;
    a->mUnk_20++;
    func_02017a88(a);
    return d;
}

s32 func_020176e4(Unk02017a30 *a) {
    s32 n = 0;
    u32 i;
    for (i = 0; i < a->mUnk_20; i++) {
        if (func_020177fc(a, i)) {
            n++;
        }
    }
    return n;
}

void func_02017708(Unk02017a30 *a, Unk02003260A *b, s32 c) {
    s32 i = func_02017af0(a, b);
    if (i != -1) {
        func_0201772c(a, i, c);
    }
}

void func_0201772c(Unk02017a30 *a, s32 b, s32 c) {
    if (a->mUnk_24[b].mUnk_00 == 1) {
        s32 f;
        UnkStruct_02007bc4 *o;
        UnkStruct_02007bc4 **p;
        if (c == 0) {
            f = 1;
        } else {
            f = 0;
        }
        a->mUnk_24[b].mUnk_34.mUnk_31 = f;
        p = &a->mUnk_24[b].mUnk_04.mUnk_00;
        o = func_02007818(p) ? *p : 0;
        if (o != 0) {
            if (f) {
                o->mUnk_418 |= 0x01000000;
            } else {
                o->mUnk_418 &= 0xfeffffff;
            }
        }
    }
}

s32 func_02017794(Unk02017a30 *a, Unk02003260A *b) {
    s32 i = func_02017af0(a, b);
    if (i != -1) {
        return func_020177fc(a, i);
    }
    if (b->vfunc_08() == 4) {
        Unk020f398c *p;
        if (b->mUnk_418 & 0x01000000) {
            return 0;
        }
        p = data_020f398c;
        if (p != 0) {
            func_0202c43c(p, b->vfunc_10());
            return 1;
        }
    }
    return 1;
}

enum Unk020177fcA { Unk020177fcA_0, Unk020177fcA_1 };
static inline Unk020177fcA func_020177fc_inline(Unk02017a30 *a, u32 b, u32 c) {
    Unk020177fcA r = Unk020177fcA_0;
    if (a->mUnk_24[b].mUnk_00 == 1 && a->mUnk_24[b].mUnk_0e == c) {
        r = Unk020177fcA_1;
    }
    return r;
}
s32 func_020177fc(Unk02017a30 *a, u32 b) {
    Unk02017a30B *e = &a->mUnk_24[b];
    s32 t = e->mUnk_00;
    if (t == 1) {
        s32 f;
        s32 g;
        UnkStruct_02007bc4 *o;
        Unk020f398c *p;
        Unk02017a30D v;
        f = func_020177fc_inline(a, b, 0xff00);
        if (f) {
            g = 0;
        } else if (t == 1 && a->mUnk_24[b].mUnk_0e == 0xff02) {
            g = 0;
        } else if (t == 1 && a->mUnk_24[b].mUnk_34.mUnk_31 == 0) {
            g = 1;
        } else {
            g = 0;
        }
        if (!g) {
            return 0;
        }
        o = func_02017b74(a, b);
        if (o) {
            p = data_020f398c;
            if (func_0202c43c(p, o->vfunc_10())) {
                return 1;
            }
        } else {
            v = e->mUnk_34.mUnk_00;
            if (data_020f398c != 0) {
                if (func_0202c43c(data_020f398c, v.mUnk_00.mUnk_00)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 func_020178b8(Unk02003260A *a) {
    return a->mUnk_49c;
}

s32 func_020178c4(Unk02017a30 *a) {
    s32 n = 0;
    u32 i;
    for (i = 0; i < a->mUnk_20; i++) {
        if (a->mUnk_24[i].mUnk_00 == 1) {
            u16 k;
            if (func_02007818((u8 *) &a->mUnk_24[i] + 4)) {
                k = func_02017b74_inline(a, i)->mUnk_478;
            } else {
                k = a->mUnk_24[i].mUnk_0e;
            }
            if (k != 0xff00) {
                if (func_02007818((u8 *) &a->mUnk_24[i] + 4)) {
                    k = func_02017b74_inline(a, i)->mUnk_478;
                } else {
                    k = a->mUnk_24[i].mUnk_0e;
                }
                if (k != 0xff02) {
                    n++;
                }
            }
        }
    }
    return n;
}

s32 func_0201795c(Unk02017a30 *a) {
    s32 n = 0;
    u32 i;
    for (i = 0; i < a->mUnk_20; i++) {
        if (a->mUnk_24[i].mUnk_00 == 1) {
            n++;
        }
    }
    return n;
}

s32 func_02017984(Unk02017a30 *a) {
    Unk020f18ac *g = data_020f18ac;
    s32 r = (g->mUnk_56ec + g->mUnk_56e6[a->mUnk_00])->mUnk_9ee;
    if (func_02017a04(a) != -1) {
        r++;
    }
    if (func_020179d8(a) != -1) {
        r++;
    }
    return r;
}
