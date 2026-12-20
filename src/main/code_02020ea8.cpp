#include "main/code_02020ea8.h"
#include "main/code_0203f27c.h"
#include "main/code_02040018.h"
#include "main/code_02007818.h"

#pragma thumb off

// non-matching: regs: the constant 1 stored at +0x72c is in r1, not r2, and the vtable slot load before the call at
// slot 50 uses r2, not r3; 5 words
void func_02021130(Unk02022808 *a, s32 b, UnkStruct_020346f0 *c, s32 *d, s32 e) {
    s32 k;
    s32 f;
    s32 i;
    s32 j;
    s32 t = 0;
    Unk02003260A *u = 0;
    Unk02026ff0B *p;
    Unk02026ff0B *q;
    s32 x;
    if (e > 1) {
        a->mUnk_5b48.mUnk_1e = 0x3e0;
    } else {
        a->mUnk_5b48.mUnk_1e = 0x25f;
    }
    if (func_02043e38(c) != 0) {
        if (a->mUnk_e1f8 == 1 && func_02044044(c) < 100) {
            a->mUnk_5b48.mUnk_1c = 0x51df;
        } else {
            a->mUnk_5b48.mUnk_1c = 0x7dc0;
        }
        func_020288b0(&a->mUnk_5b48, c);
    }
    k = -1;
    f = func_02044070(c);
    for (i = 0; i < 10; i++) {
        p = &a->mUnk_4cb8[i];
        if (func_02007818(p) != 0) {
            if (func_02007818(p) != 0) {
                x = (s32) p->mUnk_00.mUnk_00;
            } else {
                x = t;
            }
            if ((s32) c == x) {
                if (f == 0) {
                    a->mUnk_4cb8[i].mUnk_08++;
                }
                k = i;
                break;
            }
        }
    }
    if (k < 0) {
        for (j = 0; j < 10; j++) {
            q = &a->mUnk_4cb8[j];
            if (func_02007818(q) == 0) {
                func_02007830(&q->mUnk_00, (Unk02003260A *) c);
                if (f == 0) {
                    a->mUnk_4cb8[j].mUnk_08 = 1;
                } else {
                    a->mUnk_4cb8[j].mUnk_08 = 0;
                }
                k = j;
                break;
            }
        }
    }
    if (k >= 0) {
        func_02044264(c, a->mUnk_4cb8[k].mUnk_08, e);
        if (b != 0) {
            func_020440e4(c);
        }
        if (func_02044044(c) >= 100) {
            func_02043fbc(c);
        }
        if (b != 0) {
            func_01ffa148(a, c);
        }
        x = c->mUnk_63d - 1;
        if (x < 99) {
            s32 r = func_02044038(c);
            if (r > 0) {
                r--;
            }
            x = func_020210c0(a, x, r);
        } else {
            func_02044148(c, 0);
            c->mUnk_639 = k + 1;
            func_02028814(&a->mUnk_5b48, c);
            c->mUnk_72c = 1;
            UnkStruct_020f44bc_2 *m = data_020f44bc->mUnk_6f2c;
            m->vfunc_50(c, 1);
            func_02007830(&a->mUnk_4cb8[k].mUnk_00, u);
            x = 53;
        }
        if (*d < x) {
            *d = x;
        }
    }
    if (func_02044060(c) != 0) {
        Unk02026ff0B *r = &a->mUnk_4cb8[k];
        if (func_02007818(r) != 0) {
            c->mUnk_639 = k + 1;
            func_02007830(&r->mUnk_00, u);
            if (*d < 53) {
                *d = 53;
            }
        }
    }
}

s32 func_020210c0(Unk02022808 *a, s32 b, s32 c) {
    s32 d = c - b;
    if (d >= 5) {
        return 48;
    }
    if (c >= 6) {
        if (d >= 0) {
            return 53 - d;
        }
        return 48 + (-1 - d) % 5;
    }
    if (b == c) {
        return 53;
    }
    if (b >= 6) {
        b = (b - 1) % 5;
    }
    return 48 + b;
}

// non-matching: regs: the index*12 value is r4 here, r5 there, and the three pointers derived from it are in r6/r5/r4
// here, r4/r6/r5 there; 14 words
void func_02020f68(Unk02022808 *a) {
    s32 f = 0;
    s32 i;
    s32 t = 0;
    Unk02003260A *u = 0;
    s32 z = 0;
    s32 o = 1;
    s32 m = -1;
    Unk02026ff0B *p;
    u8 *r;
    u8 *q;
    for (i = 0; i < 10; i++) {
        s32 k = i * 12;
        p = (Unk02026ff0B *) ((u8 *) a + 0x4d30 + k);
        if (func_02007818(p) != 0) {
            r = (u8 *) a + k;
            q = r + 0x4d38;
            if (r[0x4d38] != 0) {
                *q = r[0x4d38] - 1;
                if (*q == 0) {
                    UnkStruct_020346f0 *c;
                    if (func_02007818(p) != 0) {
                        c = (UnkStruct_020346f0 *) p->mUnk_00.mUnk_00;
                    } else {
                        c = (UnkStruct_020346f0 *) t;
                    }
                    if ((c->mUnk_418 & 16) != 0 && (c->mUnk_2bf & 1) != 0 && c->mUnk_636 == 0 &&
                        func_020444cc(c) != 0) {
                        func_02021130(a, z, c, &m, r[0x4d3a]);
                        f = o;
                    }
                    r[0x4d39]--;
                    if (r[0x4d39] != 0) {
                        *q = 15;
                    } else {
                        func_02007830(&p->mUnk_00, u);
                    }
                }
            }
        }
    }
    if (f != 0) {
        a->mUnk_0198.vfunc_08(m);
    }
}

// non-matching: regs: the base pointer at +0x4d30 and the index*12 value swap r5/r6; the add of the u8 pointer and the
// loaded byte offset has its operands in the other order; 7 words
void func_02020ea8(Unk02022808 *a, UnkStruct_020346f0 *b, s32 c) {
    s32 i;
    Unk02026ff0B *p = a->mUnk_4d30;
    for (i = 0; i < 10; i++) {
        Unk02026ff0B *e = &p[i];
        if (func_02007818(e) == 0) {
            u8 *q = data_020f398c->mUnk_08;
            s32 n = (q + b->mUnk_4b8->mUnk_02)[20];
            s32 r = func_0203f27c(b, 1);
            if (n >= 2 && r >= 100) {
                func_02007830(&e->mUnk_00, (Unk02003260A *) b);
                a->mUnk_4d30[i].mUnk_08 = 15;
                a->mUnk_4d30[i].mUnk_09 = n - 1;
                a->mUnk_4d30[i].mUnk_0a = c;
            }
            break;
        }
    }
}
