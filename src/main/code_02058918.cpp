#include "main/code_02058918.h"
#include "main/code_020d93b4.h"
#include "main/code_020dac8c.h"
#include "main/code_02002770.h"
#include "main/code_0200405c.h"
#include "main/code_02012ef4.h"
#include "main/code_0202d20c.h"
#include "main/code_02002e90.h"
#include "main/code_02044264.h"
#include "main/code_0201950c.h"
#include "main/code_0205a33c.h"
#include "main/code_02048acc.h"
#include "main/code_02092d04.h"
#include "main/code_0201950c.h"
#include "main/code_02020478.h"
#include "main/code_02007818.h"
#include "main/code_0204efa8.h"
#include "main/code_0201a654.h"
#include "main/code_02047acc.h"
#include "main/code_0201c424.h"
#include "main/code_0205611c.h"
#include "main/code_020701e4.h"
#include "main/code_02002970.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"
#include "main/code_0201082c.h"
#include "main/code_020588e0.h"
#include "main/code_020af688.h"
#include "main/code_020da9a4.h"

#pragma thumb on

void func_02058918(UnkStruct_02002970 *a, s32 b) {
    s32 r = func_020588e0(a);
    if (a->mUnk_1c != b) {
        a->mUnk_1c = b;
        r = 1;
    }
    if (r != 0) {
        func_0205893c(a);
    }
}

void func_0205893c(UnkStruct_02002970 *a) {
    a->UnkStruct_020b7ac8::func_v8(func_020589b0(a));
}

s32 func_02058950(UnkStruct_02002970 *a, s32 b) {
    func_020588e0(a);
    if (a->UnkStruct_020b7ac8::func_v3(b) != 0) {
        a->UnkStruct_020b7ac8::func_v8(func_020589b0(a));
        return 1;
    }
    return 0;
}

s32 func_02058980(UnkStruct_02002970 *a, s32 b) {
    func_020588e0(a);
    if (a->UnkStruct_020b7ac8::func_v2(b) != 0) {
        a->UnkStruct_020b7ac8::func_v8(func_020589b0(a));
        return 1;
    }
    return 0;
}

s32 func_020589b0(UnkStruct_02002970 *a) {
    Unk02058848A *p = a->mUnk_10;
    if (p != 0) {
        s32 r = (a->mUnk_1c * p->mUnk_04) >> 7;
        if (r < 0) {
            return 0;
        }
        if (r > 127) {
            return 127;
        }
        return r;
    }
    return a->mUnk_1c;
}

u8 func_020589d4(Unk02059db8E *a, s32 b) {
    if (b == -1) {
        return 255;
    }
    if (b < 0x1000) {
        return a->mUnk_250[b].mUnk_08;
    }
    return 255;
}

void func_02058a00(Unk02059db8E *a, Unk02003260A *b, s32 c) {
    s32 v = 0;
    if (c >= 0) {
        if (c < 0x1000) {
            if (a->mUnk_250[c].mUnk_06 == 2) {
                v = a->mUnk_250[c].mUnk_0c;
            }
            a->mUnk_254[c].mUnk_0c = 1;
        } else {
            s32 i;
            u16 n = a->mUnk_268;
            for (i = v; i < n; i++) {
                Unk02059db8 *q = &a->mUnk_264[i];
                if (c == q->mUnk_10) {
                    q->mUnk_0c = 1;
                    break;
                }
            }
        }
    }
    func_0205611c(&a->mUnk_08, b, v);
}

s32 func_02058a80(Unk02059db8E *a, Unk02003260A *b) {
    return func_02058a94(a, func_02058cf0(a, b));
}

s32 func_02058a94(Unk02059db8E *a, s32 b) {
    s32 r = 0;
    s32 i;
    if (b == -1) {
        return r;
    }
    if (b < 0x1000) {
        return r;
    }
    i = b - 0x1000;
    if (a->mUnk_26c != 0) {
        return a->mUnk_26c[i].mUnk_18;
    }
    if (a->mUnk_274 != 0) {
        r = a->mUnk_274[i].mUnk_24;
    }
    return r;
}

s32 func_02058ae0(Unk02059db8E *a, Unk02003260A *b) {
    return func_02058af4(a, func_02058cf0(a, b));
}

s32 func_02058af4(Unk02059db8E *a, s32 b) {
    s32 i;
    Unk02059db8B *p;
    s32 r = 0;
    Unk020f18ac *d;
    if (b == -1) {
        return r;
    }
    if (b < 0x1000) {
        return r;
    }
    i = b - 0x1000;
    if (a->mUnk_26c != 0) {
        return a->mUnk_26c[i].mUnk_14;
    }
    p = a->mUnk_274;
    if (p != 0) {
        d = data_020f18ac;
        if (d->mUnk_56ec[d->mUnk_56e6[d->mUnk_56e4]].mUnk_000 == 0 && p[i].mUnk_14 != 0 || p[i].mUnk_18 == 0) {
            return p[i].mUnk_14;
        }
        return p[i].mUnk_18;
    }
    return r;
}

// non-matching: size: the first parameter is in r3 where it is in r4 and the address of the member at +0x250 is in r4
// where it is in r5; the second loop holds its base in a register, where the other reloads it each pass; 4 bytes larger
s32 func_02058b8c(Unk02059db8E *a, u32 b) {
    u32 i;
    s32 j;
    s32 n;
    for (i = 0; i < a->mUnk_258; i++) {
        if (b == a->mUnk_250[i].mUnk_04) {
            return a->mUnk_250[i].mUnk_0c;
        }
    }
    n = a->mUnk_278;
    for (j = 0; j < n; j++) {
        if (b == a->mUnk_274[j].mUnk_08) {
            if (a->mUnk_274[j].mUnk_00 != 0) {
                return a->mUnk_274[j].mUnk_00;
            }
            if (a->mUnk_274[j].mUnk_02 != 0) {
                return a->mUnk_274[j].mUnk_02;
            }
            if (a->mUnk_274[j].mUnk_04 != 0) {
                return a->mUnk_274[j].mUnk_04;
            }
            if (a->mUnk_274[j].mUnk_06 != 0) {
                return a->mUnk_274[j].mUnk_06;
            }
            return 0;
        }
    }
    return 0;
}

void func_02058c0c(Unk02059db8E *a, Unk02003260A *b, s32 c) {
    s32 i;
    if (c >= 0) {
        if (c < 0x1000) {
            func_02007830(&a->mUnk_254[c].mUnk_1c, b);
        } else {
            for (i = 0; i < a->mUnk_268; i++) {
                Unk02059db8 *p = &a->mUnk_264[i];
                if (c == p->mUnk_10) {
                    func_02007830(&p->mUnk_1c, b);
                }
            }
        }
    }
}

// non-matching: size: the first parameter is copied to r5 where it stays in r0, and the result is in r2 where it is in
// r5; 4 bytes larger
Unk02003260A *func_02058c70(Unk02059db8E *a, s32 b) {
    Unk02003260A *r;
    s32 i;
    s32 n;
    if (b < 0) {
        r = 0;
    } else if (b < 0x1000) {
        Unk02059db8 *p = &a->mUnk_254[b];
        if (func_02007818(&p->mUnk_1c) != 0) {
            r = p->mUnk_1c.mUnk_00;
        } else {
            r = 0;
        }
    } else {
        r = 0;
        i = 0;
        n = a->mUnk_268;
        for (; i < n; i++) {
            Unk02059db8 *q = &a->mUnk_264[i];
            if (b == q->mUnk_10) {
                if (func_02007818(&q->mUnk_1c) != 0) {
                    r = q->mUnk_1c.mUnk_00;
                } else {
                    r = 0;
                }
                return r;
            }
        }
    }
    return r;
}

s32 func_02058cf0(Unk02059db8E *a, Unk02003260A *b) {
    u32 i;
    s32 j;
    Unk02003260A *z = 0;
    for (i = 0; i < a->mUnk_25c; i++) {
        Unk02059db8 *p = &a->mUnk_254[i];
        Unk02003260A *o = func_02007818(&p->mUnk_1c) != 0 ? p->mUnk_1c.mUnk_00 : z;
        if (b == o) {
            return i;
        }
    }
    for (j = 0; j < a->mUnk_268; j++) {
        Unk02059db8 *q = &a->mUnk_264[j];
        Unk02003260A *o = func_02007818(&q->mUnk_1c) != 0 ? q->mUnk_1c.mUnk_00 : z;
        if (b == o) {
            Unk02059db8 *t = &a->mUnk_264[j];
            Unk02059db8H *h = a->mUnk_264[j].mUnk_00;
            Unk02059db8B *g = t->mUnk_04;
            if (h != 0 && a->mUnk_26c != 0) {
                return (h - a->mUnk_26c) + 0x1000;
            }
            if (g != 0 && a->mUnk_274 != 0) {
                return (g - a->mUnk_274) + 0x1000;
            }
            return -1;
        }
    }
    return -1;
}

s32 func_02058dcc(Unk02059db8E *a, u32 b) {
    if (b < a->mUnk_260) {
        if (a->mUnk_25c <= b) {
            a->mUnk_25c = b + 1;
        }
        a->mUnk_254[b].mUnk_0d = 1;
        return b;
    }
    return -1;
}

s32 func_02058e0c(Unk02059db8E *a) {
    u32 n = a->mUnk_25c;
    if (n < a->mUnk_260) {
        a->mUnk_254[n].mUnk_0d = 1;
        a->mUnk_25c++;
        return n;
    }
    return -1;
}

s32 func_02058e4c(Unk02059db8E *a, s32 b) {
    if (b < 0x1000) {
        if (a->mUnk_250 != 0) {
            if (a->mUnk_250[b].mUnk_06 == 0) {
                return 1;
            }
            return 0;
        }
    } else {
        if (a->mUnk_274 != 0) {
            if (a->mUnk_274[b - 0x1000].mUnk_04 != 0) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

Unk02059db8D *func_02058e9c(Unk02059db8E *a, s32 b) {
    if (b < 0x1000) {
        return &a->mUnk_250[b];
    }
    return 0;
}

void func_02058ebc(Unk02059db8E *a, Unk02040018E *b, s32 c) {
    u32 i;
    s32 j;
    for (i = 0; i < a->mUnk_258; i++) {
        if (a->mUnk_254[i].mUnk_0d != 0) {
            func_0205a33c(&a->mUnk_254[i], a, &a->mUnk_250[i], b, 0);
        }
    }
    for (j = 0; j < a->mUnk_268; j++) {
        if (a->mUnk_264[j].mUnk_0d != 0) {
            func_02059db8(&a->mUnk_264[j], a, b, c, 0);
        }
    }
}

void func_02058f48(Unk02059db8E *a, UnkStruct_020519cc *b) {
    func_020561ec(&a->mUnk_08, b);
}

// non-matching: frame: the spilled offset and pointer slots of the second inner loop are sp+0x14 and sp+0x10 where they
// are sp+0x18 and sp+0x14; 7 words differ
void func_02058f54(Unk02059db8E *a, Unk020519ccB *b, UnkStruct_020519cc *c) {
    u32 i;
    s32 j;
    s32 k;
    Unk02003260A *o;
    Unk02059db8 *p;
    Unk02003260A *z = 0;
    for (i = 0; i < b->mUnk_1e5c; i++) {
        k = b->mUnk_1e60[i].mUnk_00;
        if (k == -1) {
            func_020590e0(a, b, i, c, -1);
        } else if (k < 0x1000) {
            if ((u32) k < a->mUnk_258) {
                p = &a->mUnk_254[k];
                o = func_02007818(&p->mUnk_1c) != 0 ? p->mUnk_1c.mUnk_00 : z;
                if (o != 0) {
                    if (o != 0) {
                        o->vfunc_04();
                    }
                }
                func_0205a33c(&a->mUnk_254[k], a, &a->mUnk_250[k], (Unk02040018E *) c, 1);
                func_020592d4(&a->mUnk_254[k], b, i, c);
            } else {
                func_02058c0c(a, func_020590e0(a, b, i, c, k), k);
            }
        } else {
            for (j = 0; j < a->mUnk_268; j++) {
                p = &a->mUnk_264[j];
                if (k == p->mUnk_10) {
                    o = func_02007818(&p->mUnk_1c) != 0 ? p->mUnk_1c.mUnk_00 : z;
                    if (o != 0) {
                        if (o != 0) {
                            o->vfunc_04();
                        }
                    }
                    func_02059db8(&a->mUnk_264[j], a, (Unk02040018E *) c, 0, 1);
                    func_020592d4(&a->mUnk_264[j], b, i, c);
                }
            }
        }
    }
}

Unk02003260A *func_020590e0(Unk02059db8E *a, Unk020519ccB *b, u32 c, UnkStruct_020519cc *d, s32 e) {
    Unk02003260A *r;
    s32 m = e != -1 ? d->mUnk_04 : 0;
    if (b->mUnk_1e60[c].mUnk_18 == 2) {
        Unk02003260D s;
        s.mUnk_04 = 2;
        s.mUnk_08 = 0;
        func_020d93b4(&s.mUnk_30, 12);
        s.mUnk_0c = s.mUnk_30;
        s.mUnk_00 = -1;
        s.mUnk_24 = b->mUnk_1e60[c].mUnk_14;
        s.mUnk_18.x = b->mUnk_1e60[c].mUnk_08.x;
        s.mUnk_18.y = b->mUnk_1e60[c].mUnk_08.y;
        s.mUnk_18.z = b->mUnk_1e60[c].mUnk_08.z;
        s.mUnk_2a = -1;
        s.mUnk_2c = -1;
        s.mUnk_28 = b->mUnk_1e60[c].mUnk_04;
        r = func_020038b0(data_020f1884);
        if (r != 0) {
            r = func_02012ef4(r, &s, (Unk02003260C *) d);
        }
    } else if (b->mUnk_1e60[c].mUnk_18 == 3) {
        Unk02040018S s;
        s.mUnk_00 = b->mUnk_1e60[c].mUnk_04;
        s.mUnk_04 = 0;
        s.mUnk_08 = 0;
        s.mUnk_0c = b->mUnk_1e60[c].mUnk_08;
        s.mUnk_18 = b->mUnk_1e60[c].mUnk_14;
        s.mUnk_1c = 0;
        s.mUnk_20 = 1;
        s.mUnk_24 = m;
        s.mUnk_26 = e;
        s.mUnk_28 = 1;
        s.mUnk_2c = 0;
        s.mUnk_2a = 0;
        r = func_020038b0(data_020f1884);
        if (r != 0) {
            r = func_0202d20c(r, &s, (Unk02040018E *) d);
        }
    } else if (b->mUnk_1e60[c].mUnk_18 == 4) {
        Unk02040018S s;
        s.mUnk_00 = b->mUnk_1e60[c].mUnk_04;
        s.mUnk_04 = 1;
        s.mUnk_08 = 0;
        s.mUnk_0c = b->mUnk_1e60[c].mUnk_08;
        s.mUnk_18 = b->mUnk_1e60[c].mUnk_14;
        s.mUnk_1c = 0;
        s.mUnk_20 = 1;
        s.mUnk_24 = 0;
        s.mUnk_26 = -1;
        s.mUnk_28 = 0;
        s.mUnk_2c = 0;
        s.mUnk_2a = 0;
        r = func_020038b0(data_020f1884);
        if (r != 0) {
            r = func_0202d20c(r, &s, (Unk02040018E *) d);
        }
    } else if (b->mUnk_1e60[c].mUnk_18 == 5) {
        Unk02040018R s;
        s.mUnk_00 = b->mUnk_1e60[c].mUnk_04;
        s.mUnk_04 = b->mUnk_1e60[c].mUnk_08.x;
        s.mUnk_08 = b->mUnk_1e60[c].mUnk_08.y;
        s.mUnk_0c = b->mUnk_1e60[c].mUnk_08.z;
        s.mUnk_10 = 0;
        s.mUnk_12 = -1;
        r = func_020038b0(data_020f1884);
        if (r != 0) {
            r = (Unk02003260A *) func_02094888(r, &s, (Unk02040018E *) d);
        }
    } else if (b->mUnk_1e60[c].mUnk_18 == 6) {
        Unk02040018R s;
        s.mUnk_00 = b->mUnk_1e60[c].mUnk_04;
        s.mUnk_04 = b->mUnk_1e60[c].mUnk_08.x;
        s.mUnk_08 = b->mUnk_1e60[c].mUnk_08.y;
        s.mUnk_0c = b->mUnk_1e60[c].mUnk_08.z;
        s.mUnk_10 = 0;
        s.mUnk_12 = -1;
        r = func_020038b0(data_020f1884);
        if (r != 0) {
            r = func_020b0364(r, &s, (Unk02003260C *) d, 0);
        }
    }
    func_020592fc(b, c, r);
    return r;
}

void func_020592d4(Unk02059db8 *a, Unk020519ccB *b, u32 c, UnkStruct_020519cc *d) {
    Unk02003260A *o = func_02007818(&a->mUnk_1c) != 0 ? a->mUnk_1c.mUnk_00 : 0;
    if (o != 0) {
        func_020592fc(b, c, o);
    }
}

void func_020592fc(Unk020519ccB *a, u32 b, Unk02003260A *c) {
    u32 k = a->mUnk_1e60[b].mUnk_18;
    s32 f;
    if (k != c->vfunc_08()) {
        return;
    }
    f = 0;
    if (k == 2) {
        func_02010bec((UnkStruct_02007bc4 *) c, a->mUnk_1e60[b].mUnk_3c);
    } else if (k == 3) {
        u32 g = *(u32 *) &a->mUnk_1e60[b].mUnk_3c;
        if ((g & 0x200) != 0) {
            g &= ~0x200;
            f = 1;
        }
        *(u32 *) &c->mUnk_4a8 = g;
        func_02044504((UnkStruct_020346f0 *) c, *(u32 *) &c->mUnk_4a8);
    } else if (k == 4) {
        u32 g = *(u32 *) &a->mUnk_1e60[b].mUnk_3c;
        if ((g & 0x200) != 0) {
            g &= ~0x200;
            f = 1;
        }
        *(u32 *) &c->mUnk_4a8 = g;
        func_02044504((UnkStruct_020346f0 *) c, *(u32 *) &c->mUnk_4a8);
    } else if (k == 5) {
        c->vfunc_c0(*(u32 *) &a->mUnk_1e60[b].mUnk_3c);
    }
    c->vfunc_128(&a->mUnk_1e60[b].mUnk_08);
    c->vfunc_134(a->mUnk_1e60[b].mUnk_14);
    c->mUnk_478 = a->mUnk_1e60[b].mUnk_1a;
    if ((a->mUnk_1e60[b].mUnk_1c & 0x4000) != 0 || f != 0) {
        func_02004150((UnkStruct_0200568c *) c, 1);
    }
    c->mUnk_418 = (c->mUnk_418 & 0xe2161fe0) | a->mUnk_1e60[b].mUnk_1c;
    c->mUnk_46c = a->mUnk_1e60[b].mUnk_24;
    if (a->mUnk_1e60[b].mUnk_28 != 0) {
        func_02002770(data_020f1884, (Unk02002708 *) c, a->mUnk_1e60[b].mUnk_28);
        ((Unk02012ef4B *) c->mUnk_468)->vfunc_24(a->mUnk_1e60[b].mUnk_2c);
    }
    c->mUnk_470 = a->mUnk_1e60[b].mUnk_20;
}

void func_020594d8(Unk02059db8E *a, Unk020519ccB *b, UnkStruct_020519cc *c) {
    u32 i = 0;
    u32 j;
    u32 k;
    s32 n;
    Unk02003260A *o;
    Unk02003260A *z = 0;
    Unk02003260A *y = 0;
    b->mUnk_1e58 = a->mUnk_00;
    for (j = 0; j < a->mUnk_258; j++) {
        Unk02059db8 *p = &a->mUnk_254[j];
        if (p->mUnk_0d != 0) {
            Unk02003260G *g = &p->mUnk_1c;
            o = func_02007818(g) != 0 ? g->mUnk_00 : z;
            if (func_0205978c(a, b, i, &a->mUnk_254[j], o) != 0) {
                i++;
            }
        }
    }
    for (k = a->mUnk_258; k < a->mUnk_25c; k++) {
        Unk02059db8 *p = &a->mUnk_254[k];
        if (p->mUnk_0d != 0) {
            Unk02003260G *g = &p->mUnk_1c;
            o = func_02007818(g) != 0 ? g->mUnk_00 : 0;
            if (func_0205978c(a, b, i, &a->mUnk_254[k], o) != 0) {
                i++;
            }
        }
    }
    for (n = 0; n < a->mUnk_268; n++) {
        Unk02059db8 *p = &a->mUnk_264[n];
        if (p->mUnk_0d != 0) {
            Unk02003260G *g = &p->mUnk_1c;
            o = func_02007818(g) != 0 ? g->mUnk_00 : y;
            if (func_0205978c(a, b, i, &a->mUnk_264[n], o) != 0) {
                i++;
            }
        }
    }
    for (o = (Unk02003260A *) c->mUnk_1920.mUnk_00; o != 0; o = o->mUnk_484) {
        if (o->vfunc_28() == -1 && o->vfunc_08() == 2) {
            if (func_0205978c(a, b, i, 0, o) != 0) {
                i++;
            }
        }
    }
    for (o = (Unk02003260A *) c->mUnk_1924.mUnk_00; o != 0; o = (Unk02003260A *) o->mUnk_490) {
        if (o->vfunc_28() == -1) {
            if (o->vfunc_08() == 3) {
                if (func_0205978c(a, b, i, 0, o) != 0) {
                    i++;
                }
            } else if (o->vfunc_08() == 4) {
                if (((UnkStruct_02007bc4 *) o)->vfunc_18c() == 255) {
                    if (func_0205978c(a, b, i, 0, o) != 0) {
                        i++;
                    }
                }
            }
        }
    }
    for (o = *(Unk02003260A **) &c->mUnk_19a0; o != 0; o = o->mUnk_488) {
        if (o->vfunc_28() == -1 && o->vfunc_08() == 5) {
            if (func_0205978c(a, b, i, 0, o) != 0) {
                i++;
            }
        }
    }
    for (o = *(Unk02003260A **) &c->mUnk_19a4; o != 0; o = o->mUnk_484) {
        if (o->vfunc_28() == -1 && o->vfunc_08() == 6) {
            if (func_0205978c(a, b, i, 0, o) != 0) {
                i++;
            }
        }
    }
    b->mUnk_1e5c = i;
}

static inline Unk02003260E func_0205978c_inline(Unk02003260A *e) {
    return *(Unk02003260E *) &e->mUnk_5f4;
}

s32 func_0205978c(Unk02059db8E *a, Unk020519ccB *b, u32 c, Unk02059db8 *d, Unk02003260A *e) {
    s32 f;
    s32 g;
    s32 k;
    Vec3 *v;
    if (e == 0) {
        return 0;
    }
    if (((UnkStruct_02007bc4 *) e)->vfunc_18c() != 255) {
        return 0;
    }
    f = 0;
    if (d == 0) {
        f = 1;
        g = -1;
    } else {
        if (d->mUnk_16 != e->mUnk_478) {
            f = 1;
        }
        if (d->mUnk_18 != func_02003ce0(e)) {
            f = 1;
        }
        g = d->mUnk_10;
        if ((u32) g >= a->mUnk_258) {
            f = 1;
        }
    }
    k = e->vfunc_08();
    if (k == 2) {
        f = 1;
        b->mUnk_1e60[c].mUnk_3c = func_0205978c_inline(e);
    } else if (k == 3) {
        if ((*(u32 *) &e->mUnk_4a8 & 0x20) == 0) {
            f = 1;
            *(u32 *) &b->mUnk_1e60[c].mUnk_3c = *(u32 *) &e->mUnk_4a8;
        }
    } else if (k == 4) {
        f = 1;
        *(u32 *) &b->mUnk_1e60[c].mUnk_3c = *(u32 *) &e->mUnk_4a8;
    } else if (k == 5) {
        if (e->vfunc_c4() != 0) {
            f = 1;
        }
        *(u32 *) &b->mUnk_1e60[c].mUnk_3c = e->vfunc_c4();
    }
    if (e->mUnk_46c > 0) {
        f = 1;
    }
    if (e->mUnk_470 > 0) {
        f = 1;
    }
    if (f != 0) {
        b->mUnk_1e60[c].mUnk_00 = g;
        b->mUnk_1e60[c].mUnk_04 = e->vfunc_10();
        v = e->vfunc_130();
        b->mUnk_1e60[c].mUnk_08.x = v->x;
        b->mUnk_1e60[c].mUnk_08.y = v->y;
        b->mUnk_1e60[c].mUnk_08.z = v->z;
        b->mUnk_1e60[c].mUnk_14 = e->vfunc_138();
        b->mUnk_1e60[c].mUnk_18 = k;
        b->mUnk_1e60[c].mUnk_1a = e->mUnk_478;
        b->mUnk_1e60[c].mUnk_1c = e->mUnk_418 & 0x1de9e01f;
        b->mUnk_1e60[c].mUnk_24 = e->mUnk_46c;
        b->mUnk_1e60[c].mUnk_28 = func_02003ce0(e);
        b->mUnk_1e60[c].mUnk_20 = e->mUnk_470;
        if (e->mUnk_468 != 0) {
            ((Unk02012ef4B *) e->mUnk_468)->vfunc_20(b->mUnk_1e60[c].mUnk_2c);
        }
        return 1;
    }
    return 0;
}

s32 UnkStruct_020b0264::func_02002290() {
    return 6;
}

s32 UnkStruct_020b0264::func_020022e4(s32 a, s32 b, s32 c) {
    return mUnk_49e;
}

s32 Unk02092d04::vfunc_2() {
    return 5;
}

s32 Unk02092d04::vfunc_10() {
    return mUnk_516;
}

Unk02059db8E *func_020599e4(Unk02059db8E *a) {
    if (a->mUnk_254 != 0) {
        func_020da9d0(a->mUnk_254, 36, 8, (void (*)(void *)) func_0205b154);
    }
    if (a->mUnk_264 != 0) {
        func_020da9d0(a->mUnk_264, 36, 8, (void (*)(void *)) func_0205b154);
    }
    func_02056588(&a->mUnk_08);
    return a;
}

// non-matching: size, frame: sub sp is #36 against #28; the value held in r5 across the counting loops is in a stack
// slot and the pointers at +0x26c and +0x274 are loaded into r5 before those loops; 12 bytes larger
Unk02059db8E *func_02059a24(Unk02059db8E *a, UnkStruct_020519cc *b, Unk02059db8J *c, Unk020519ccB *d) {
    u32 i;
    u32 n;
    s32 j;
    s32 m;
    s32 f;
    a->mUnk_04 = 0;
    func_0205658c(&a->mUnk_08);
    a->mUnk_250 = 0;
    a->mUnk_254 = 0;
    a->mUnk_258 = 0;
    a->mUnk_264 = 0;
    a->mUnk_268 = 0;
    a->mUnk_26c = 0;
    a->mUnk_270 = 0;
    a->mUnk_274 = 0;
    a->mUnk_278 = 0;
    func_02059d7c(a);
    if (c != 0) {
        a->mUnk_250 = c->mUnk_00;
        a->mUnk_258 = c->mUnk_04;
    }
    a->mUnk_25c = a->mUnk_258;
    a->mUnk_260 = a->mUnk_258 + 32;
    if (b != 0 && b->mUnk_04 == 29) {
        Unk020f18b4 *e = data_020f18b4;
        if (e != 0) {
            s32 x = e->mUnk_000;
            if (x >= 0x1000) {
                s32 y = x - 0x1000;
                if (y < 0) {
                    y = 0;
                }
                x = *(u16 *) (e->mUnk_144 + y * 100 + 42);
            }
            if (x == 100) {
                for (i = 0; i < c->mUnk_04 - 46; i++) {
                    a->mUnk_250[i].mUnk_06 = 99;
                }
            }
        }
    }
    if (d != 0 && d->mUnk_1e48 != 0) {
        a->mUnk_00 = d->mUnk_1e58;
    } else {
        a->mUnk_00 = data_020f44bc->mUnk_04.mUnk_04;
    }
    {
        Unk020f44d0 *g = data_020f44d0;
        g->mUnk_04 = a->mUnk_00;
        g->mUnk_00 = g->mUnk_04;
    }
    if (a->mUnk_260 != 0) {
        a->mUnk_254 = (Unk02059db8 *) __cxa_vec_new(a->mUnk_260, 36, 8, (void (*)(void *)) func_0205b5e4,
                                                    (void (*)(void *)) func_0205b154);
        for (i = 0; i < a->mUnk_258; i++) {
            if (&a->mUnk_254[i] != 0) {
                func_0205b3ec(&a->mUnk_254[i], a, &a->mUnk_250[i], b, i);
            }
        }
        n = a->mUnk_258;
        for (; n < a->mUnk_260; n++) {
            if (&a->mUnk_254[n] != 0) {
                func_0205b5cc(&a->mUnk_254[n], a, b, n);
            }
        }
    }
    {
        Unk020f18b4B *t = data_020f18b4->mUnk_134;
        a->mUnk_274 = t != 0 ? t->mUnk_1c : 0;
    }
    {
        Unk020f18b4B *t = data_020f18b4->mUnk_134;
        a->mUnk_278 = t != 0 ? t->mUnk_2e : 0;
    }
    if (a->mUnk_274 != 0 && a->mUnk_274->mUnk_0c != 0 && a->mUnk_274->mUnk_0e != 0) {
        f = 0;
        a->mUnk_26c = 0;
        a->mUnk_270 = 0;
    } else {
        f = 1;
        a->mUnk_26c = (Unk02059db8H *) a->mUnk_274;
        a->mUnk_270 = a->mUnk_278;
        a->mUnk_274 = 0;
        a->mUnk_278 = 0;
    }
    a->mUnk_268 = 0;
    for (j = 0; j < a->mUnk_270; j++) {
        if (a->mUnk_26c[j].mUnk_04 == b->mUnk_04) {
            a->mUnk_268++;
        }
    }
    for (j = 0; j < a->mUnk_278; j++) {
        if (a->mUnk_274[j].mUnk_0a == b->mUnk_04) {
            a->mUnk_268++;
        }
    }
    if (a->mUnk_268 != 0) {
        a->mUnk_264 = (Unk02059db8 *) __cxa_vec_new(a->mUnk_268, 36, 8, (void (*)(void *)) func_0205b5e4,
                                                    (void (*)(void *)) func_0205b154);
        if (f != 0) {
            m = 0;
            for (j = 0; j < a->mUnk_270; j++) {
                if (a->mUnk_26c[j].mUnk_04 == b->mUnk_04) {
                    if (&a->mUnk_264[m] != 0) {
                        func_0205b38c(&a->mUnk_264[m], a, &a->mUnk_26c[j], b, j + 0x1000);
                    }
                    m++;
                }
            }
        } else {
            m = 0;
            for (j = 0; j < a->mUnk_278; j++) {
                if (a->mUnk_274[j].mUnk_0a == b->mUnk_04) {
                    if (&a->mUnk_264[m] != 0) {
                        func_0205b184(&a->mUnk_264[m], a, &a->mUnk_274[j], b, j + 0x1000);
                    }
                    m++;
                }
            }
        }
    }
    if (d != 0 && d->mUnk_1e48 != 0 && d->mUnk_1e4c == b->mUnk_04) {
        func_02058f54(a, d, b);
    }
    return a;
}

void func_02059d7c(Unk02059db8E *a) {
    Unk020f18ac *d = data_020f18ac;
    a->mUnk_04 = func_0201984c(&d->mUnk_56ec[d->mUnk_56e6[d->mUnk_56e4]]);
}
