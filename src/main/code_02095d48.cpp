#include "main/code_02095d48.h"
#include "main/code_020b51f8.h"

#pragma thumb off

Unk02095d48B *func_02096208(Unk02095d48B *a) {
    if (a->mUnk_04) {
        func_02095d48(a->mUnk_14, a);
    } else {
        func_02095da0(a->mUnk_14, a);
    }
    a->mUnk_00 = 0;
    return a;
}
#pragma thumb on

#pragma thumb off

Unk020961bc *func_020961bc(Unk020961bc *a) {
    Unk02095d48B *b = a->mUnk_04;
    if (b != 0) {
        if (b->mUnk_0c != 0) {
            b->mUnk_0c--;
        }
        if (b->mUnk_0c == 0) {
            func_02095df8(a->mUnk_00, a->mUnk_04);
        }
    }
    a->mUnk_04 = 0;
    return a;
}
#pragma thumb on

#pragma thumb off

extern u8 data_020e6194[];

Unk02096064 *func_02096064(Unk02096064 *a) {
    a->mUnk_0000 = data_020e6194;
    a->mUnk_000c.mUnk_00 = 0;
    a->mUnk_000c.mUnk_04 = 0;
    a->mUnk_000c.mUnk_08 = 0;
    a->mUnk_000c.mUnk_0c = 0;
    a->mUnk_001c.mUnk_00 = 0;
    a->mUnk_001c.mUnk_04 = 0;
    a->mUnk_001c.mUnk_08 = 0;
    a->mUnk_001c.mUnk_0c = 0;
    a->mUnk_002c.mUnk_00 = 0;
    a->mUnk_002c.mUnk_04 = 0;
    a->mUnk_002c.mUnk_08 = 0;
    a->mUnk_002c.mUnk_0c = 0;
    if (a->mUnk_000c.mUnk_08 != 0) {
        func_020b51f8((Unk020b51f8 *) &a->mUnk_000c);
    }
    a->mUnk_000c.mUnk_00 = 0;
    a->mUnk_000c.mUnk_04 = 512;
    if (a->mUnk_001c.mUnk_08 != 0) {
        func_020b51f8((Unk020b51f8 *) &a->mUnk_001c);
    }
    a->mUnk_001c.mUnk_00 = 0;
    a->mUnk_001c.mUnk_04 = 0x2000;
    a->mUnk_0004 = 0;
    a->mUnk_0008 = 0;
    if (a->mUnk_002c.mUnk_08 != 0) {
        func_020b51f8((Unk020b51f8 *) &a->mUnk_002c);
    }
    a->mUnk_002c.mUnk_00 = 0;
    a->mUnk_002c.mUnk_04 = 128;
    Unk020b5214B *q = a->mUnk_003c;
    for (s32 i = 0; i < 128; i++, q++) {
        func_020b5354(&a->mUnk_002c, q, 1, 1);
    }
    Unk02096064B *p = a->mUnk_0a3c;
    for (s32 i = 0; i < 128; i++, p++) {
        if (p != 0) {
            p->mUnk_00 = 0;
            p->mUnk_0c = 0;
            p->mUnk_14 = a;
        }
    }
    Unk02096064C *r = a->mUnk_1a3c;
    for (s32 i = 0; i < 128; i++, r++) {
        if (r != 0) {
            r->mUnk_00 = a;
            r->mUnk_04 = 0;
        }
    }
    return a;
}
#pragma thumb on

#pragma thumb off

Unk02095ff4B *func_02095ff4(Unk02095ff4 *p) {
    s32 i;
    Unk02095ff4B *e = p->mUnk_1a3c;
    for (i = 0; i < 128; e++, i++) {
        if (e->mUnk_04 == 0) {
            return e;
        }
    }
    return 0;
}

Unk02095ff4C *func_0209602c(Unk02095ff4 *p) {
    s32 i;
    Unk02095ff4C *e = p->mUnk_0a3c;
    for (i = 0; i < 128; e++, i++) {
        if (e->mUnk_00 == 0) {
            return e;
        }
    }
    return 0;
}
#pragma thumb on

#pragma thumb off

Unk02095ff4B *func_02095e3c(Unk02095df8 *a, signed char *b, s32 c, u32 d) {
    Unk02095d48B *f;
    s32 e = 0;
    Unk020b5214B *h;
    Unk020b5214B *k;
    signed char *p;
    signed char *q;
    u32 i;
    if (c == 0x100) {
        if (a->func_v0() != 0) {
            e = 1;
        }
    }
    f = 0;
    if (b != 0) {
        f = (e != 0) ? (a->mUnk_08) : (a->mUnk_04);
        for (; f != 0; f = f->mUnk_1c) {
            p = f->mUnk_10;
            if (p == b) {
                break;
            }
            if (p != 0 && f->mUnk_08 == d) {
                q = b;
                for (i = 0; i < d; i++) {
                    if (*(p++) != *(q++)) {
                        break;
                    }
                }

                if (i == d) {
                    break;
                }
            }
        }
    }
    if (f == 0) {
        f = (Unk02095d48B *) func_0209602c((Unk02095ff4 *) a);
        if (f == 0) {
            return 0;
        }
        h = a->mUnk_2c.mUnk_08;
        if (h == 0) {
            return 0;
        }
        func_020b54bc(h);
        if (e != 0) {
            k = func_020b5354(&a->mUnk_1c, h, d, c * 2);
            if (k == 0) {
                func_020b5354(&a->mUnk_2c, h, 1, 1);
                return 0;
            }
            func_02095d7c((Unk02095d48 *) a, f);
        } else {
            k = func_020b5354(&a->mUnk_0c, h, d, c * 2);
            if (k == 0) {
                func_020b5354(&a->mUnk_2c, h, 1, 1);
                return 0;
            }
            func_02095dd4((Unk02095d48 *) a, f);
        }
        f->mUnk_04 = e;
        f->mUnk_00 = k;
        f->mUnk_05 = c;
        f->mUnk_10 = b;
        f->mUnk_08 = d;
    }
    if (f->mUnk_0c < 0xffffffff) {
        f->mUnk_0c = f->mUnk_0c + 1;
    }
    {
        Unk02095ff4B *r = func_02095ff4((Unk02095ff4 *) a);
        r->mUnk_04 = (s32) f;
        return r;
    }
}

void func_02095df8(Unk02095df8 *a, Unk02095d48B *b) {
    if (b->mUnk_00 != 0) {
        func_020b54bc(b->mUnk_00);
        func_020b5354(&a->mUnk_2c, b->mUnk_00, 1, 1);
    }
    func_02096208(b);
}
#pragma thumb on

#pragma thumb off

void func_02095d48(Unk02095d48 *p, Unk02095d48B *q) {
    if (q->mUnk_1c != 0) {
        q->mUnk_1c->mUnk_18 = q->mUnk_18;
    }
    if (q->mUnk_18 != 0) {
        q->mUnk_18->mUnk_1c = q->mUnk_1c;
    }
    if (p->mUnk_08 == q) {
        p->mUnk_08 = q->mUnk_1c;
    }
}

void func_02095d7c(Unk02095d48 *p, Unk02095d48B *q) {
    q->mUnk_1c = p->mUnk_08;
    q->mUnk_18 = 0;
    if (q->mUnk_1c != 0) {
        q->mUnk_1c->mUnk_18 = q;
    }
    p->mUnk_08 = q;
}

void func_02095da0(Unk02095d48 *p, Unk02095d48B *q) {
    if (q->mUnk_1c != 0) {
        q->mUnk_1c->mUnk_18 = q->mUnk_18;
    }
    if (q->mUnk_18 != 0) {
        q->mUnk_18->mUnk_1c = q->mUnk_1c;
    }
    if (p->mUnk_04 == q) {
        p->mUnk_04 = q->mUnk_1c;
    }
}

void func_02095dd4(Unk02095d48 *p, Unk02095d48B *q) {
    q->mUnk_1c = p->mUnk_04;
    q->mUnk_18 = 0;
    if (q->mUnk_1c != 0) {
        q->mUnk_1c->mUnk_18 = q;
    }
    p->mUnk_04 = q;
}
#pragma thumb on
