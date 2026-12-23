#include "main/code_02020ea8.h"
#include "main/code_0203f27c.h"
#include "main/code_02040018.h"
#include "main/code_02007818.h"
#include "main/code_020148d4.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_02047210.h"

#pragma thumb off

void func_02021130(CaptureLine *a, s32 b, UnkStruct_020346f0 *c, s32 *d, s32 e) {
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
    if (c->func_02043e38() != 0) {
        if (a->mUnk_e1f8 == 1 && c->func_02044044() < 100) {
            a->mUnk_5b48.mUnk_1c = 0x51df;
        } else {
            a->mUnk_5b48.mUnk_1c = 0x7dc0;
        }
        func_020288b0(&a->mUnk_5b48, c);
    }
    k = -1;
    f = c->func_02044070();
    for (i = 0; i < 10; i++) {
        p = &a->mUnk_4cb8[i];
        if (IsCharacterHandleValid(p) != 0) {
            if (IsCharacterHandleValid(p) != 0) {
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
            if (IsCharacterHandleValid(q) == 0) {
                SetCharacterHandle(&q->mUnk_00, (Unk02003260A *) c);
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
        c->func_02044264(a->mUnk_4cb8[k].mUnk_08, e);
        if (b != 0) {
            c->func_020440e4();
        }
        if (c->func_02044044() >= 100) {
            c->func_02043fbc();
        }
        if (b != 0) {
            func_01ffa148(a, c);
        }
        x = c->mUnk_63d - 1;
        if (x < 99) {
            s32 r = c->func_02044038();
            if (r > 0) {
                r--;
            }
            x = func_020210c0(a, x, r);
        } else {
            c->func_02044148(0);
            c->mUnk_639 = k + 1;
            func_02028814(&a->mUnk_5b48, c);
            c->mUnk_72c = 1;
            UnkStruct_020f44bc_2 *m = data_020f44bc->mUnk_6f2c;
            m->vfunc_50(c, 1);
            SetCharacterHandle(&a->mUnk_4cb8[k].mUnk_00, u);
            x = 53;
        }
        if (*d < x) {
            *d = x;
        }
    }
    if (c->func_02044060() != 0) {
        Unk02026ff0B *r = &a->mUnk_4cb8[k];
        if (IsCharacterHandleValid(r) != 0) {
            c->mUnk_639 = k + 1;
            SetCharacterHandle(&r->mUnk_00, u);
            if (*d < 53) {
                *d = 53;
            }
        }
    }
}

s32 func_020210c0(CaptureLine *a, s32 b, s32 c) {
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

void func_02020f68(CaptureLine *a) {
    s32 f = 0;
    s32 i;
    s32 t = 0;
    Unk02003260A *u = 0;
    s32 z = 0;
    s32 o = 1;
    s32 m = -1;
    u8 *r;
    u8 *q;
    Unk02026ff0B *p;
    for (i = 0; i < 10; i++) {
        s32 k = i * 12;
        p = &a->mUnk_4d30[i];
        if (IsCharacterHandleValid(p) != 0) {
            r = (u8 *) a + k;
            q = r + 0x4d38;
            if (r[0x4d38] != 0) {
                *q = r[0x4d38] - 1;
                if (*q == 0) {
                    UnkStruct_020346f0 *c;
                    if (IsCharacterHandleValid(p) != 0) {
                        c = (UnkStruct_020346f0 *) p->mUnk_00.mUnk_00;
                    } else {
                        c = (UnkStruct_020346f0 *) t;
                    }
                    if ((c->mUnk_418 & 16) != 0 && (c->mUnk_2bf & 1) != 0 && c->mUnk_636 == 0 &&
                        c->func_020444cc() != 0) {
                        func_02021130(a, z, c, &m, r[0x4d3a]);
                        f = o;
                    }
                    r[0x4d39]--;
                    if (r[0x4d39] != 0) {
                        *q = 15;
                    } else {
                        SetCharacterHandle(&p->mUnk_00, u);
                    }
                }
            }
        }
    }
    if (f != 0) {
        a->mUnk_0178[1].func_v2(m);
    }
}

void func_02020ea8(CaptureLine *a, UnkStruct_020346f0 *b, s32 c) {
    s32 i;
    for (i = 0; i < 10; i++) {
        Unk02026ff0B *e = &a->mUnk_4d30[i];
        if (IsCharacterHandleValid(e) == 0) {
            enum Unk02020ea8A { Unk02020ea8A_0 };
            Unk02020ea8A k = (Unk02020ea8A) b->mRecord->mUnk_02;
            u8 *q = gPokemonDataTable->mTypeLines;
            s32 n = (q + k)[20];
            s32 r = b->GetHitRate(1);
            if (n >= 2 && r >= 100) {
                SetCharacterHandle(&e->mUnk_00, (Unk02003260A *) b);
                a->mUnk_4d30[i].mUnk_08 = 15;
                a->mUnk_4d30[i].mUnk_09 = n - 1;
                a->mUnk_4d30[i].mUnk_0a = c;
            }
            break;
        }
    }
}
