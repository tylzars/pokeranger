#include "ov002/code_020fb90c.h"
#include "ov002/code_02106d2c.h"
#include "ov002/code_020fd920.h"
#include "ov002/code_02108820.h"
#include "ov002/code_0210a5c8.h"
#include "main/code_0205611c.h"
#include "main/code_020701e4.h"
#include "main/code_0201950c.h"
#include "main/code_02045a9c.h"
#include "main/code_02017b34.h"
#include "main/code_02016f20.h"
#include "main/code_02007818.h"
#include "main/code_02053e88.h"
#include "main/code_020346f0.h"
#include "main/code_020b126c.h"
#include "main/code_0200405c.h"
#include "main/code_020051a8.h"
#include "main/code_02017b9c.h"
#include "main/code_02002e6c.h"
#include "main/code_0201a3d8.h"
#include "main/code_020029a8.h"
#include "main/code_020202e8.h"
#include "main/code_020b2bd4.h"
#include "main/code_02048acc.h"
#include "main/code_02019218.h"
#include "main/code_020f4730.h"
#include "ov002/code_020ff9c8.h"
#include "ov002/code_02105fa8.h"
#include "ov002/code_02108820.h"
#include "ov002/code_0210a5c8.h"
#include "ov002/code_020fa3a0_ov002.h"
#include "ov002/code_0210b2c0.h"
#include "main/code_020a604c.h"
#include "main/code_0204efa8.h"
#include "main/code_0206facc.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0207018c.h"
#include "main/code_02047c6c.h"
#include "main/code_020a6d18.h"
#include "main/code_02049e1c.h"
#include "main/code_02001afc.h"

s32 func_ov002_020fc784(Unk020fb90c *a, Unk02003260A *b) {
    s32 i;
    s32 r = a->mUnk_4d4;
    if (r == 0 || r == 1 || r == 2 || r == 5) {
        for (i = 0; i < 6; i++) {
            Unk020fb90cB *p = &a->mUnk_48c[i];
            if (func_02007818(p) == 0) {
                func_02007830(&p->mUnk_00, b);
                a->mUnk_48c[i].mUnk_08 = 20;
                if (a->mUnk_4d4 == 5) {
                    Unk02003260A *x;
                    if (func_02007818(&a->mUnk_454) != 0) {
                        x = a->mUnk_454.mUnk_00;
                    } else {
                        x = 0;
                    }
                    b->vfunc_4c((s32) x, i);
                }
                return i;
            }
        }
    }
    return -1;
}

void func_ov002_020fc738(Unk020fb90c *a, Unk02003260A *b) {
    s32 i;
    Unk02003260A *t = 0;
    for (i = 0; i < 6; i++) {
        Unk020fb90cB *p = &a->mUnk_48c[i];
        Unk02003260A *x;
        if (func_02007818(p) != 0) {
            x = a->mUnk_48c[i].mUnk_00.mUnk_00;
        } else {
            x = t;
        }
        if (x == b) {
            func_02007830(&p->mUnk_00, 0);
            break;
        }
    }
}

s32 func_ov002_020fc6e8(Unk020fb90c *a, Unk02003260A *b) {
    s32 i;
    Unk02003260A *t = 0;
    for (i = 0; i < 6; i++) {
        Unk020fb90cB *p = &a->mUnk_48c[i];
        if (func_02007818(p) != 0) {
            Unk02003260A *x;
            if (func_02007818(p) != 0) {
                x = a->mUnk_48c[i].mUnk_00.mUnk_00;
            } else {
                x = t;
            }
            if (x == b) {
                return 1;
            }
        }
    }
    return 0;
}

s32 func_ov002_020fc6e4(Unk020fb90c *a, Unk02003260A *b) {
    return 0;
}

void func_ov002_020fc654(Unk020fb90c *a, s32 b) {
    s32 i;
    s32 n = data_020f18ac->mUnk_60dc[a->mUnk_0c].mUnk_20;
    Unk02003260A *t = 0;
    for (i = 0; i < n; i++) {
        Unk02017a30 *g = &data_020f18ac->mUnk_60dc[a->mUnk_0c];
        Unk02017a30B *v1 = g->mUnk_24;
        Unk02017a30B *e = &v1[i];
        if (v1[i].mUnk_00 == 1) {
            Unk02003260A *x;
            if (func_02007818(&e->mUnk_04) != 0) {
                x = e->mUnk_04.mUnk_00;
            } else {
                x = t;
            }
            if (x != 0) {
                if (b != 0) {
                    x->mUnk_418 |= 0x40;
                } else {
                    x->mUnk_418 &= ~0x40;
                }
            }
        }
    }
}

s32 func_ov002_020fc5dc(Unk020fb90c *a, u32 b) {
    Unk02017a30 *g;
    if (a->mUnk_588 == -1) {
        if (b == 0) {
            a->mUnk_588 = b;
            func_0202036c(a->mUnk_00, 3);
            func_02020360(a->mUnk_00, 3);
            a->mUnk_1c->mUnk_1a22 = 3;
        }
        g = &data_020f18ac->mUnk_60dc[a->mUnk_0c];
        if (b < g->mUnk_20) {
            if (g->mUnk_24[b].mUnk_00 == 1) {
                a->mUnk_588 = b;
            }
        }
    }
    return 0;
}

s32 func_ov002_020fc544(Unk020fb90c *a, u32 b, s32 c) {
    Unk02017a30 *g = &data_020f18ac->mUnk_60dc[a->mUnk_0c];
    if (b < g->mUnk_20) {
        Unk02017a30B *v1 = g->mUnk_24;
        Unk02017a30B *e = &v1[b];
        if (v1[b].mUnk_00 == 1) {
            UnkStruct_02007bc4 *p;
            if (func_02007818(&e->mUnk_04) != 0) {
                p = e->mUnk_04.mUnk_00;
            } else {
                p = 0;
            }
            if (p != 0) {
                func_02002e6c(data_020f1884, p);
                p->mUnk_2fc = 1;
                if (c != 0) {
                    p->vfunc_74();
                } else {
                    p->vfunc_70();
                }
                func_0201a3d8(data_020f18b0, 0x11000011, 1);
                return 1;
            }
        }
    }
    return 0;
}

void func_ov002_020fc460(Unk020fb90c *a, u32 b) {
    s32 i;
    Unk02003260G *p;
    UnkStruct_02007bc4 *t = 0;
    for (i = 0; i < 8; i++) {
        if (func_02007818(&a->mUnk_58c[i]) == 0) {
            break;
        }
    }
    p = &a->mUnk_58c[i];
    func_02007830(p, func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_0c], b));
    a->mUnk_5cc[i] = 0;
    {
        s32 f = 0;
        Unk02017a30 *g = &data_020f18ac->mUnk_60dc[a->mUnk_0c];
        if (g->mUnk_24[b].mUnk_00 == 1) {
            if (g->mUnk_24[b].mUnk_34.mUnk_30 != 0) {
                f = 1;
            }
        }
        if (f != 0) {
            func_ov002_02108994(a->mUnk_0c, *func_02017b34(g)->vfunc_130(), 1, 1);
        } else {
            func_ov002_020fc544(a, b, 0);
            if (func_02007818(p) != 0) {
                Unk02003260A *x;
                if (func_02007818(p) != 0) {
                    x = p->mUnk_00;
                } else {
                    x = 0;
                }
                func_ov002_02108d70(a->mUnk_0c, x);
            }
        }
    }
}

s32 func_ov002_020fc3a8(Unk020fb90c *a) {
    s32 r = 1;
    s32 i = 0;
    s32 z0 = 0;
    s32 z1 = 0;
    s32 z2 = 0;
    Unk02003260G *p;
    for (; i < 8; i++) {
        p = &a->mUnk_58c[i];
        if (func_02007818(p) != 0) {
            Unk02003260A *x;
            if (func_02007818(p) != 0) {
                x = a->mUnk_58c[i].mUnk_00;
            } else {
                x = (Unk02003260A *) z0;
            }
            if (x->vfunc_d4() == 0) {
                if (x->vfunc_78() != 0 || ++a->mUnk_5cc[i] > 400) {
                    func_02017244(&data_020f18ac->mUnk_60dc[a->mUnk_0c], x);
                    if (x != 0) {
                        x->vfunc_04();
                    }
                    func_02007830(p, (Unk02003260A *) z1);
                }
            }
            r = z2;
        }
    }
    return r;
}

// non-matching: size, frame: 8 bytes larger; sub sp #132 vs #124; the two stores at +0x2a: [sp, #28] and [sp, #32] vs
// [sp, #20] and [sp, #24]; ldr r2, [pc, #260] at +0x30 vs adds r1, r4, #0; 62 words differ
s32 func_ov002_020fc264(Unk020fb90c *a, s32 *b, s32 c) {
    s32 n = 0;
    s32 i;
    s32 z0;
    s32 z1;
    s32 v1[24];
    UnkStruct_02007bc4 *o;
    if (func_020176e4(&data_020f18ac->mUnk_60dc[a->mUnk_0c]) == 0) {
        return 0;
    }
    i = 0;
    z0 = 0;
    z1 = 0;
    for (i = 0; (u32) i < data_020f18ac->mUnk_60dc[a->mUnk_0c].mUnk_20; i++) {
        o = func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_0c], i);
        if (o != 0) {
            if (o->vfunc_08() == 4) {
                s32 f = z0;
                Unk02017a30 *g = &data_020f18ac->mUnk_60dc[a->mUnk_0c];
                if (g->mUnk_24[i].mUnk_00 == 1) {
                    if (g->mUnk_24[i].mUnk_34.mUnk_30 != 0) {
                        f = 1;
                    }
                }
                if (f != 0) {
                    func_ov002_02108994(a->mUnk_0c, *func_02017b34(g)->vfunc_130(), 1, z1);
                } else if (func_ov002_0210a7d4(o) != 0) {
                    if (g->mUnk_24[i].mUnk_31 != 0) {
                        func_02017c34(&g->mUnk_24[i], &g->mUnk_04);
                    } else {
                        if (o->vfunc_d4() != 0) {
                            o->vfunc_d0();
                        }
                    }
                    v1[n++] = i;
                }
            }
        }
    }
    if (n > 0) {
        s32 k = func_020b2bd4(&data_020f44bc->mUnk_04, n);
        s32 v2 = v1[k];
        if (func_ov002_020fc544(a, v2, c) != 0) {
            *b = v2;
            return 1;
        }
    }
    return 0;
}

s32 func_ov002_020fc1e4(Unk020fb90c *a, s32 b) {
    Unk020f4724B *x;
    if (a->mUnk_0c != data_020f18ac->mUnk_56e4) {
        return 0;
    }
    if (b != 0) {
        if ((a->mUnk_10 != 0 && a->mUnk_213 == 0) || a->mUnk_3f0 != 0) {
            x = a->mUnk_00->mUnk_bfa8->mUnk_09c;
            if (x != 0) {
                x->vfunc_17(19, 0);
            }
            return 1;
        }
    } else {
        x = a->mUnk_00->mUnk_bfa8->mUnk_09c;
        if (x != 0) {
            x->vfunc_17(19, 1);
        }
        return 1;
    }
    return 0;
}

s32 func_ov002_020fc164(Unk020fb90c *a, s32 b) {
    Unk020f4724B *x;
    if (a->mUnk_0c != data_020f18ac->mUnk_56e4) {
        return 0;
    }
    if (b != 0) {
        if ((a->mUnk_10 != 0 && a->mUnk_212 == 0) || a->mUnk_3f0 != 0) {
            x = a->mUnk_00->mUnk_bfa8->mUnk_09c;
            if (x != 0) {
                x->vfunc_17(18, 0);
            }
            return 1;
        }
    } else {
        x = a->mUnk_00->mUnk_bfa8->mUnk_09c;
        if (x != 0) {
            x->vfunc_17(18, 1);
        }
        return 1;
    }
    return 0;
}

void func_ov002_020fc014(Unk020fb90c *a, s32 b, Unk02003260A *c, Unk02003260A *d, s32 f, s32 e) {
    Unk02003260A *p;
    Unk02003260A *q;
    if (b != 0) {
        data_020f4730->mUnk_00 = 1;
        for (p = a->mUnk_1c->mUnk_1920.mUnk_00; p != 0; p = p->mUnk_484) {
            if (e != 0 || p->vfunc_08() == 2) {
                func_0200411c((UnkStruct_0200568c *) p, 1);
            }
        }
        for (q = *a->mUnk_1c->vfunc_28(); q != 0; q = (Unk02003260A *) q->mUnk_490) {
            if (q != d) {
                if (func_ov002_020fc6e8(a, q) == 0) {
                    q->mUnk_8c |= 0x200;
                }
            }
        }
        for (p = a->mUnk_1c->mUnk_19a0; p != 0; p = p->mUnk_488) {
            if (p != c) {
                func_0200411c((UnkStruct_0200568c *) p, 1);
            }
        }
        for (p = a->mUnk_1c->mUnk_19a4; p != 0; p = p->mUnk_484) {
            func_0200411c((UnkStruct_0200568c *) p, 1);
        }
    } else {
        data_020f4730->mUnk_00 = 0;
        for (p = a->mUnk_1c->mUnk_1920.mUnk_00; p != 0; p = p->mUnk_484) {
            func_0200411c((UnkStruct_0200568c *) p, 0);
        }
        for (q = *a->mUnk_1c->vfunc_28(); q != 0; q = (Unk02003260A *) q->mUnk_490) {
            q->mUnk_8c &= ~0x200;
        }
        for (p = a->mUnk_1c->mUnk_19a0; p != 0; p = p->mUnk_488) {
            func_0200411c((UnkStruct_0200568c *) p, 0);
        }
        for (p = a->mUnk_1c->mUnk_19a4; p != 0; p = p->mUnk_484) {
            func_0200411c((UnkStruct_0200568c *) p, 0);
        }
    }
}

// non-matching: frame, regs: add r0 and add r3 at +0x24 and +0x2a: sp, #60 vs sp, #48; the three stores at
// +0x6e..+0x76: [sp, #48..#56] vs [sp, #60..#68]; add r1 at +0x7a: sp, #48 vs sp, #60; adds r0, r4, r4 at +0xdc vs
// adds r0, r4, r6; 7 words differ (first +0x24)
Unk02003260A *func_ov002_020fbf24(Unk020fb90c *a, s32 b, s32 c) {
    s32 v1;
    Unk02003260A *v2;
    Unk02003260A *p;
    s32 v3;
    s32 v4;
    s32 v5;
    if (a->mUnk_1c == 0) {
        return 0;
    }
    if (data_020f44bc->mUnk_6f18 == 0) {
        return 0;
    }
    Vec3 w = func_02053e88(data_020f44bc->mUnk_6f18);
    v1 = 0x7fffffff;
    v2 = 0;
    p = a->mUnk_1c->mUnk_1920.mUnk_00;
    v3 = w.x;
    v4 = w.y;
    v5 = w.z;
    for (; p != 0; p = p->mUnk_488) {
        if (func_020043d8((UnkStruct_020346f0 *) p) != 0) {
            Vec3 d1;
            Vec3 d2;
            s32 x;
            s32 z;
            d1 = *p->vfunc_130();
            d2.x = v3;
            d2.y = v4;
            d2.z = v5;
            func_020b141c(&d1, &d2);
            x = d1.x;
            if (x < 0) {
                x = -x;
            }
            if (x < 0xf000) {
                z = d1.z;
                if (z < 0) {
                    z = -z;
                }
                if (z < 0xb000) {
                    if (p->vfunc_68(b, c, 1) == 1) {
                        s32 v6 = func_020b126c(&d1);
                        if (v1 > v6) {
                            v1 = v6;
                            v2 = p;
                        }
                    }
                }
            }
        }
    }
    return v2;
}

s32 func_ov002_020fbdac(Unk020fb90c *a) {
    s32 i;
    s32 n;
    s32 v1;
    s32 f;
    UnkStruct_02007bc4 *o;
    Unk02003260A *r;
    if (func_ov002_0210623c(a) == 0) {
        return 0;
    }
    if (func_ov002_02106fc8(a->mUnk_00, a->mUnk_0c) != 0) {
        return 0;
    }
    if (func_ov002_020fff98(a) == 0) {
        return 0;
    }
    if (func_02045a9c(OFFSET_PTR(UnkStruct_02045bc0, a->mUnk_00, 0x34), (&data_020f18ac->mUnk_56e8)[a->mUnk_0c], 5) ==
        0) {
        return 0;
    }
    if (func_ov002_020fd938(a) != 0 || a->mUnk_04 != 1) {
        return 0;
    }
    n = data_020f18ac->mUnk_60dc[a->mUnk_0c].mUnk_20;
    for (i = 0; i < n; i++) {
        if (func_020177fc(&data_020f18ac->mUnk_60dc[a->mUnk_0c], i) != 0) {
            o = func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_0c], i);
            if (o != 0) {
                s32 k2;
                v1 = o->vfunc_44();
                k2 = o->vfunc_48();
                if (v1 == 23) {
                    f = 1;
                } else if (v1 == 24) {
                    f = 0;
                } else if (v1 == 29) {
                    f = 1;
                } else if (v1 == 30) {
                    f = 1;
                } else if (v1 == 48) {
                    f = 1;
                } else if (v1 == 49) {
                    f = 1;
                } else if (v1 == 7) {
                    f = 1;
                } else if (v1 > 16 && v1 < 21) {
                    f = 1;
                } else {
                    f = 0;
                }
                if (f != 0) {
                    a->func_ov002_020febf0(i);
                    return 1;
                }
                r = func_ov002_020fbf24(a, v1, k2);
                if (r != 0) {
                    func_02007830(&a->mUnk_454, r);
                    func_02007830(&a->mUnk_44c, o);
                    func_ov002_020fc784(a, o);
                    return 1;
                }
                func_ov002_020fc5dc(a, i);
                return 1;
            }
        }
    }
    return 0;
}

s32 func_ov002_020fbca0(Unk020fb90c *a) {
    UnkStruct_02007bc4 *o;
    s32 r2 = a->mUnk_198;
    if (r2 > 0) {
        if (a->mUnk_194 != 0) {
            a->mUnk_194--;
        } else {
            data_020f18c8->vfunc_112(a->mUnk_0c, r2, 0, 0);
            a->mUnk_198 = 0;
            return 1;
        }
    }
    if (a->mUnk_188 > 0) {
        o = func_02017b34(&data_020f18ac->mUnk_60dc[a->mUnk_0c]);
        if (o != 0) {
            if (o->mUnk_464 == 0 && o->mUnk_474 == 0 && o->mUnk_468 == 0) {
                if (func_02005208(o) == 0 && func_020051fc(o) == 0) {
                    if (a->mUnk_190 != 0) {
                        a->mUnk_190--;
                    } else {
                        data_020f18c8->vfunc_112(a->mUnk_0c, a->mUnk_188, 0, 0);
                        a->mUnk_188 = 0;
                        return 1;
                    }
                } else if (a->mUnk_184 != 0) {
                    a->mUnk_188 = 0;
                } else {
                    a->mUnk_190 = a->mUnk_18c;
                }
            }
        }
    }
    return 0;
}

s32 func_ov002_020fbc38(Unk020fb90c *a) {
    if (func_ov002_0210009c(a) != 0 && a->mUnk_488 != 0) {
        if (func_02045a9c(OFFSET_PTR(UnkStruct_02045bc0, a->mUnk_00, 0x34), (&data_020f18ac->mUnk_56e8)[a->mUnk_0c],
                          5) != 0) {
            if (func_ov002_020fd938(a) == 0) {
                a->mUnk_488 -= 1;
                if (a->mUnk_488 == 0) {
                    func_ov002_02108e14(a, 0);
                    return 1;
                }
            }
        }
    }
    return 0;
}

// non-matching: size: three ldr/str pairs at +0x24 vs a two-iteration ldmia/stmia loop plus one ldr/str; no push {r4,
// r5, lr} and no sub sp vs push {r4, r5, lr}, sub sp, #4; 8 bytes smaller
void func_ov002_020fbbd4(Unk020fb90c *a, Unk020fb90cC *b) {
    a->mUnk_3f4.mUnk_00 = b->mUnk_00;
    a->mUnk_3f4.mUnk_04 = b->mUnk_04;
    a->mUnk_3f4.mUnk_08 = b->mUnk_08;
    a->mUnk_3f4.mUnk_09 = b->mUnk_09;
    a->mUnk_3f4.mUnk_0a = b->mUnk_0a;
    a->mUnk_3f4.mUnk_0c = b->mUnk_0c.mUnk_00[0];
    a->mUnk_3f4.mUnk_10 = b->mUnk_0c.mUnk_00[1];
    a->mUnk_3f4.mUnk_14 = b->mUnk_0c.mUnk_00[2];
    a->mUnk_3f0 = 1;
}

s32 func_ov002_020fbbbc(Unk020fb90c *a, s32 b, s32 c) {
    a->mUnk_644 = b;
    a->mUnk_648 = c;
    a->mUnk_04 = 82;
    return 1;
}

s32 func_ov002_020fbbac(Unk020fb90c *a) {
    if ((u32) (a->mUnk_04 - 82) <= 3) {
        return 0;
    }
    return 1;
}

void func_ov002_020fbaf8(Unk020fb90c *a, s32 b) {
    Unk020194b0 *p;
    a->mUnk_60c = 0;
    a->mUnk_60d = 0;
    a->mUnk_60e = 0;
    a->mUnk_610 = 0;
    a->mUnk_614 = 0;
    switch (data_020f44bc->mUnk_6f38[b].mUnk_1c) {
        case 20:
            a->mUnk_604 = 0x2a30;
            break;
        case 12:
            a->mUnk_604 = 0x2a30;
            break;
        default:
            a->mUnk_604 = 0x4650;
            break;
    }
    func_02070750(data_020f4724);
    p = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]];
    func_02019920(p, p->mUnk_9ec);
}

void func_ov002_020fbaa8(Unk020fb90c *a, s32 b) {
    s32 r = func_02056634((Unk02048accD *) data_020f44d0, b);
    func_02070700(data_020f4724, data_020f398c->mUnk_00[b].mUnk_00->mUnk_22, r);
    a->mUnk_610 += r;
    a->mUnk_614 += 1;
}

s32 func_ov002_020fb9f0(Unk020fb90c *a) {
    if ((a->mUnk_00->mUnk_b9a6 & 4) > 0) {
        return 0;
    }
    if (a->mUnk_1e8 != 0) {
        return 0;
    }
    if (a->mUnk_1c != 0 && a->mUnk_1c->mUnk_1a2b != 0) {
        switch (a->mUnk_04) {
            case 1:
            case 2:
            case 3:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 20:
            case 30:
            case 31:
                if (a->mUnk_604 > 0) {
                    a->mUnk_604 -= 1;
                } else {
                    a->mUnk_604 = 0;
                }
                return 1;
            default:
                return 0;
        }
    }
    return 1;
}

u8 func_ov002_020fb9d4(Unk020fb90c *a) {
    if (a->mUnk_428 != 0) {
        return a->mUnk_428->mUnk_2e5;
    }
    return 0;
}

s32 func_ov002_020fb99c(Unk020fb90c *a) {
    if ((u32) (a->mUnk_04 - 70) <= 3 && a->mUnk_428 != 0) {
        return a->mUnk_428->mUnk_314;
    }
    if (a->mUnk_416 != 0) {
        return a->mUnk_418;
    }
    return 0;
}

void func_ov002_020fb980(Unk020fb90c *a, s32 b) {
    if (a->mUnk_428 != 0) {
        a->mUnk_428->mUnk_314 += b;
    }
}

s32 func_ov002_020fb948(Unk020fb90c *a) {
    if ((u32) (a->mUnk_04 - 70) <= 3 && a->mUnk_428 != 0) {
        return a->mUnk_428->mUnk_308;
    }
    if (a->mUnk_416 != 0) {
        return a->mUnk_41c;
    }
    return 0;
}

s32 func_ov002_020fb90c(Unk020fb90c *a) {
    if ((u32) (a->mUnk_04 - 70) <= 3 && a->mUnk_428 != 0) {
        return func_020a696c(a->mUnk_428);
    }
    if (a->mUnk_416 != 0) {
        return a->mUnk_424;
    }
    return 0;
}
