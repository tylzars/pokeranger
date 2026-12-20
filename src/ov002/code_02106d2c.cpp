#include "ov002/code_02106d2c.h"
#include "ov002/code_0210a5c8.h"
#include "ov002/code_020fdeb4.h"
#include "ov002/code_020fa3a0_ov002.h"
#include "main/code_02019288.h"
#include "main/code_02019210.h"
#include "main/code_02017b34.h"
#include "main/code_02070808.h"
#include "main/code_020701e4.h"
#include "main/code_020707e8.h"
#include "main/code_020a604c.h"
#include "main/code_02063c04.h"
#include "main/code_0201f150.h"
#include "main/code_02003260.h"
#include "main/code_0201dba4.h"
#include "main/code_020029a8.h"
#include "main/code_02002e4c.h"
#include "main/code_02002398.h"
#include "main/code_02040018.h"
#include "main/code_020346f0.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020147d4.h"
#include "main/code_0201b854.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_0205d2e4.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_0207018c.h"
#include "main/code_02047c6c.h"
#include "main/code_020a6d18.h"
#include "main/code_02002970.h"
#include "main/code_02007bc4.h"
#include "main/code_02045bc0.h"
#include "main/code_02049e1c.h"
#include "main/code_020a2fb4.h"
#include "ov002/code_0210b2c0.h"
#include "main/code_02001afc.h"

void func_ov002_02108238(UnkStruct_0210b9d8 *a) {
    a->mUnk_b9a6 = 0;
    func_02002e4c(data_020f1884);
}

s32 UnkStruct_0210b9d8::func_ov002_02108134(s32 a) {
    if (a != 0) {
        func_ov002_02106e98(this, 1);
        mUnk_bfa4[0]->func_ov002_020fe534(0);
        ((UnkStruct_0201ea2c *) data_020f18c8)->func_0201e868(data_020f18ac->mUnk_56e4, 0);
        if ((mUnk_b9a6 & 4) == 0) {
            mUnk_b9a6 |= 4;
            func_02002d98(data_020f1884, 2);
            if (mUnk_bfa4[0] != 0) {
                Unk02003260Y *p = mUnk_bfa4[0]->mUnk_1c->mUnk_1ae0;
                if (p != 0) {
                    p->vfunc_1c(1);
                }
            }
        }
        if (mUnk_bfa4[0] != 0) {
            mUnk_bfa4[0]->func_ov002_020fb74c();
        }
    } else {
        func_ov002_02106e98(this, 0);
        mUnk_bfa4[0]->func_ov002_020fe534(1);
        ((UnkStruct_0201ea2c *) data_020f18c8)->func_0201e868(data_020f18ac->mUnk_56e4, 1);
        func_0200267c(data_020f1884);
        if ((mUnk_b9a6 & 4) != 0) {
            mUnk_b9a6 &= ~4;
            if (mUnk_b9a6 == 0) {
                func_02002e4c(data_020f1884);
            }
            if (mUnk_bfa4[0] != 0) {
                Unk02003260Y *p = mUnk_bfa4[0]->mUnk_1c->mUnk_1ae0;
                if (p != 0) {
                    p->vfunc_1c(0);
                }
            }
        }
    }
    if (mUnk_b9a6 != 0) {
        return 1;
    }
    return 0;
}

s32 func_ov002_021080ac(UnkStruct_0210b9d8 *a, s32 b, s32 c) {
    if (b != 0) {
        func_ov002_02106ea4(a, 1);
        if ((a->mUnk_b9a6 & 8) == 0) {
            a->mUnk_b9a6 |= 8;
            func_02002d98(data_020f1884, 2);
        }
        if (c != 0 && a->mUnk_bfa4[0] != 0) {
            a->mUnk_bfa4[0]->func_ov002_020fb74c();
        }
    } else {
        func_ov002_02106ea4(a, 0);
        if ((a->mUnk_b9a6 & 8) != 0) {
            a->mUnk_b9a6 &= ~8;
            if (a->mUnk_b9a6 == 0) {
                func_02002e4c(data_020f1884);
            }
        }
    }
    if (a->mUnk_b9a6 != 0) {
        return 1;
    }
    return 0;
}

s32 func_ov002_02108048(UnkStruct_0210b9d8 *a, s32 b) {
    if (b != 0) {
        if ((a->mUnk_b9a6 & 1) == 0) {
            a->mUnk_b9a6 |= 1;
            func_02002d98(data_020f1884, 2);
        }
    } else {
        if ((a->mUnk_b9a6 & 1) != 0) {
            a->mUnk_b9a6 &= ~1;
            if (a->mUnk_b9a6 == 0) {
                func_02002e4c(data_020f1884);
            }
        }
    }
    if (a->mUnk_b9a6 != 0) {
        return 1;
    }
    return 0;
}

s32 func_ov002_02107fe4(UnkStruct_0210b9d8 *a, s32 b) {
    if (b != 0) {
        if ((a->mUnk_b9a6 & 2) == 0) {
            a->mUnk_b9a6 |= 2;
            func_02002d98(data_020f1884, 3);
        }
    } else {
        if ((a->mUnk_b9a6 & 2) != 0) {
            a->mUnk_b9a6 &= ~2;
            if (a->mUnk_b9a6 == 0) {
                func_02002e4c(data_020f1884);
            }
        }
    }
    if (a->mUnk_b9a6 != 0) {
        return 1;
    }
    return 0;
}

s32 func_ov002_02107f2c(UnkStruct_0210b9d8 *a, s32 b) {
    Unk020fb90c **s;
    Unk02003260Y *p;
    if (b != 0) {
        if ((a->mUnk_b9a6 & 0x10) == 0) {
            a->mUnk_b9a6 |= 0x10;
            func_02002d98(data_020f1884, 2);
            s = &a->mUnk_bfa4[0];
            if (*s != 0) {
                (*s)->mUnk_1c->mUnk_3b4 = 1;
                p = (*s)->mUnk_1c->mUnk_1ae0;
                if (p != 0) {
                    p->vfunc_1c(1);
                }
            }
        }
    } else {
        if ((a->mUnk_b9a6 & 0x10) != 0) {
            a->mUnk_b9a6 &= ~0x10;
            if (a->mUnk_b9a6 == 0) {
                func_02002e4c(data_020f1884);
            }
            s = &a->mUnk_bfa4[0];
            if (*s != 0) {
                (*s)->mUnk_1c->mUnk_3b4 = 0;
                p = (*s)->mUnk_1c->mUnk_1ae0;
                if (p != 0) {
                    p->vfunc_1c(0);
                }
            }
        }
    }
    if (a->mUnk_b9a6 != 0) {
        return 1;
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_02107ed0(s32 a, s32 b) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        if (p->mUnk_04 == 16) {
            if (p->mUnk_1d8C->vfunc_21(b) != 0) {
                return 1;
            }
            return 0;
        }
        if (p->mUnk_04 == 71) {
            if (func_020a6954(p->mUnk_428, b) != 0) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_02107da0(s32 a, UnkStruct_020346f0 *b, s32 c) {
    Unk020fb90c *p = mUnk_bfa4[a];
    Unk02017a30 *q;
    Unk02017a30B *e;
    UnkStruct_02007bc4 *t;
    u32 i;
    s32 j;
    s32 n;
    if (p != 0) {
        if (p->mUnk_04 == 16) {
            if (c == 1) {
                q = &data_020f18ac->mUnk_60dc[p->mUnk_1ec.mUnk_00];
                for (i = 0; i < q->mUnk_20; i++) {
                    e = &q->mUnk_24[i];
                    if (e->mUnk_00 == 1) {
                        if (func_02007818(&e->mUnk_04) != 0) {
                            t = e->mUnk_04.mUnk_00;
                        } else {
                            t = 0;
                        }
                        if (((UnkStruct_020346f0 *) t)->vfunc_5() == b->vfunc_5()) {
                            if (func_ov002_0210a7d4(t) != 0) {
                                j = 0;
                                n = p->mUnk_34c;
                                for (; j < n; j++) {
                                    if (i == p->mUnk_370[j].mUnk_00) {
                                        break;
                                    }
                                }
                                if (j >= n) {
                                    p->mUnk_370[n].mUnk_00 = i;
                                    p->mUnk_370[p->mUnk_34c].mUnk_02 = b->vfunc_5();
                                    p->mUnk_34c++;
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else if (c == 2) {
                p->mUnk_370[p->mUnk_34c].mUnk_00 = -1;
                p->mUnk_370[p->mUnk_34c].mUnk_02 = b->vfunc_5();
                p->mUnk_34c++;
                return 1;
            }
        } else if (p->mUnk_04 == 71) {
            if (c == 1 || c == 2) {
                return 1;
            }
        }
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_02107d38(s32 a, UnkStruct_020346f0 *b) {
    Unk020fb90c *p = mUnk_bfa4[a];
    s32 u;
    s32 w;
    Unk020f4724B *x;
    if (p != 0) {
        if (p->mUnk_04 == 16 || p->mUnk_04 == 71) {
            if (a == data_020f18ac->mUnk_56e4) {
                u = b->vfunc_7();
                w = b->vfunc_4();
                x = mUnk_bfa8->mUnk_09c;
                if (x != 0) {
                    x->vfunc_21(w, u);
                }
            }
            return 1;
        }
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_02107ce4(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    Unk020f4724B *x;
    if (p != 0) {
        if (p->mUnk_04 == 16 || p->mUnk_04 == 71) {
            if (a == data_020f18ac->mUnk_56e4) {
                x = mUnk_bfa8->mUnk_09c;
                if (x != 0) {
                    x->vfunc_22();
                }
            }
            return 1;
        }
    }
    return 0;
}

void UnkStruct_0210b9d8::func_ov002_02107ca4(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        if (p->mUnk_04 == 16) {
            p->mUnk_1d8C->vfunc_22();
        } else if (p->mUnk_04 == 71) {
            func_020a693c(p->mUnk_428);
        }
    }
}

void UnkStruct_0210b9d8::func_ov002_02107c58(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        if (p->mUnk_04 == 16) {
            p->mUnk_1d4 = 1;
            return;
        }
        if (p->mUnk_04 == 71) {
            p->mUnk_1d4 = 1;
            func_v43(a, 0);
            func_v44(a, 0);
        }
    }
}

void UnkStruct_0210b9d8::func_ov002_02107c30(s32 a, s32 b) {
    mUnk_b988 = a;
    if (a != (s32) 0xffff0000) {
        func_ov002_02107bc8(a, b);
    } else {
        func_ov002_02107bb0(b);
    }
}

void UnkStruct_0210b9d8::func_ov002_02107c00(s32 a, s32 b) {
    mUnk_b984 = a;
    if (mUnk_b98c == 0) {
        if (mUnk_b988 != (s32) 0xffff0000) {
            a = mUnk_b988;
        }
        func_ov002_02107bc8(a, b);
    }
}

void UnkStruct_0210b9d8::func_ov002_02107bc8(s32 a, s32 b) {
    if (mUnk_b980 != a || func_0201e4b4(&data_020f18c8->mUnk_08) == 0) {
        mUnk_b980 = a;
        UnkStruct_020e5454::func_v84(a, b);
    }
}

void UnkStruct_0210b9d8::func_ov002_02107bb0(s32 a) {
    UnkStruct_020e5454::func_v85(a);
    mUnk_b980 = 0xffff0000;
}

// non-matching: size, frame: the loop at +0x14: ldr, adds, lsls, adds, str, ldr, cmp vs lsls, adds, ldr, adds, str,
// ldr, ldr; one ldr of the offset word vs two; 0x298 vs 0x29c
UnkStruct_0201f3d0 UnkStruct_0210b9d8::func_ov002_02107914(Vec3 *a, UnkStruct_020346f0 *b) {
    UnkStruct_0201f3d0 r;
    Unk02003260C *c;
    Unk02003260F *q;
    Unk02003260C **p1;
    UnkStruct_020346f0 *l;
    Vec3 d;
    Vec3 e;
    Unk020fdeb4B *o;
    s32 i;
    s32 k;
    s32 f;
    s32 g;
    s32 h;
    s32 n;
    s32 z;
    q = data_020f44bc;
    for (i = 0; i < 4; i++) {
        p1 = &q->mUnk_6f1c[i];
        if (q->mUnk_6f1c[i] != 0 && q->mUnk_6f1c[i]->vfunc_34(a) != 0) {
            c = *p1;
            goto found;
        }
    }
    c = 0;
found:
    r.mUnk_00 = data_020f18ac->mUnk_56e4;
    r.mUnk_02 = 0;
    r.mUnk_04 = -1;
    r.mUnk_08 = a->x;
    r.mUnk_0c = a->y;
    r.mUnk_10 = a->z;
    r.mUnk_20 = 0x91003;
    r.mUnk_14 = 0;
    r.mUnk_18 = 0;
    r.mUnk_1c = 0;
    if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[r.mUnk_00]].mUnk_000 == 0) {
        r.mUnk_24 = 0;
    } else {
        r.mUnk_24 = 1;
    }
    k = 0;
    r.mUnk_26 = 0;
    r.mUnk_27 = 0;
    r.mUnk_28 = 0;
    r.mUnk_2a = 0;
    r.mUnk_2b = 0;
    r.mUnk_2c = 0;
    r.mUnk_2d = 1;
    r.mUnk_2e = 1;
    r.mUnk_29 = 0;
    r.mUnk_2f = 0;
    if (b != 0) {
        r.mUnk_30[0].mUnk_00 = b->vfunc_5();
        r.mUnk_30[0].mUnk_09 = 1;
        func_02007830((Unk02003260G *) &r.mUnk_30[0].mUnk_0c, (Unk02003260A *) b);
        h = b != 0 ? b->vfunc_78() : k;
        if (ABS(h) < 0x1922) {
            h = 0x3244;
        }
        r.mUnk_30[0].mUnk_04 = h;
        r.mUnk_30[0].mUnk_08 = (b->mUnk_418 & 0x1000000) != 0 ? 1 : 0;
        k++;
    }
    l = (UnkStruct_020346f0 *) *c->vfunc_28();
    while (l != 0) {
        if (l != b) {
            if (l->vfunc_99() == 255 && (l->mUnk_418 & 0x80000) == 0) {
                if (func_020401d8(l) != 0) {
                    d = *l->vfunc_80();
                    e = *a;
                    func_020b141c(&d, &e);
                    o = (Unk020fdeb4B *) &l->mUnk_2b8;
                    f = o->vfunc_7();
                    g = l->vfunc_79();
                    n = func_020b126c(&d);
                    z = n < MUL_FIXED12_ROUNDED(g, f) + 0x8000 ? 1 : 0;
                    if (z != 0) {
                        r.mUnk_30[k].mUnk_00 = l->vfunc_5();
                        r.mUnk_30[k].mUnk_09 = 1;
                        func_02007830((Unk02003260G *) &r.mUnk_30[k].mUnk_0c, (Unk02003260A *) l);
                        r.mUnk_30[k].mUnk_04 = l->mUnk_6bc;
                        r.mUnk_30[k].mUnk_08 = (l->mUnk_418 & 0x1000000) != 0 ? 1 : 0;
                        k++;
                        if (k == 8) {
                            break;
                        }
                    }
                }
            }
        }
        l = l->mUnk_490;
    }
    r.mUnk_06 = k;
    return r;
}

s32 UnkStruct_0210b9d8::func_ov002_021078f0(s32 a, u32 b, s32 c) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020feca0(b, c);
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_021078cc(s32 a, s32 b) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020febf0(b);
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_021078a8(s32 a, s32 b, s32 c) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020feac0(b, c);
    }
    return 1;
}

s32 UnkStruct_0210b9d8::func_ov002_02107880(s32 a, s32 b, const u8 *c, s32 d) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020fe9e4(b, c, d);
    }
    return 1;
}

s32 UnkStruct_0210b9d8::func_ov002_02107854(s32 a, s32 b, UnkStruct_020346f0 *c, u8 d, u8 e) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020fe8b8(b, c, d, e);
    }
    return 1;
}

s32 UnkStruct_0210b9d8::func_ov002_02107824(s32 a, s32 b, u8 c, u8 d) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020fe880(b, c, d);
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_021077fc(s32 a, s32 b, const u8 *c, s32 d) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020fe81c(b, c, d);
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_021077d8(s32 a, s32 b, u8 c) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020fe7e8(b, c);
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_021077b4(s32 a, s32 b) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020fe7c8(b);
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_02107794(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020fe764();
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_02107774(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020fe738();
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_02107754(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->mUnk_610;
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_02107734(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->mUnk_604;
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_02107714(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return func_ov002_020fb9d4(p);
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_021076f4(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return func_ov002_020fb99c(p);
    }
    return 0;
}

void UnkStruct_0210b9d8::func_ov002_021076d4(s32 a, s32 b) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        func_ov002_020fb980(p, b);
    }
}

s32 UnkStruct_0210b9d8::func_ov002_021076b4(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return func_ov002_020fb948(p);
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_02107694(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return func_ov002_020fb90c(p);
    }
    return 0;
}

void UnkStruct_0210b9d8::func_ov002_02107674(s32 a, s32 b) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        p->func_ov002_020fb908(b);
    }
}

s32 UnkStruct_0210b9d8::func_ov002_02107650(s32 a, s32 b, Unk02003260A *c) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020fe710(b, c);
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_0210762c(s32 a, UnkStruct_020346f0 *b, UnkStruct_020346f0 *c) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020fe6c8(b, c);
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_02107600(s32 a, s32 b, UnkStruct_020346f0 *c, UnkStruct_020346f0 *d,
                                            UnkStruct_020346f0 *e) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020fe668(b, c, d, e);
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_021075dc(s32 a, s32 b) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020fe65c(b);
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_021075b8(s32 a, s32 b) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020fe614(b);
    }
    return 0;
}

void UnkStruct_0210b9d8::func_ov002_02107598(s32 a, u8 b) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        p->func_ov002_020fe610(b);
    }
}

s32 UnkStruct_0210b9d8::func_ov002_02107578(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020fe5dc();
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_02107558(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return p->func_ov002_020fe5d4();
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_02107384(s32 a, UnkStruct_020346f0 *b) {
    if (a == data_020f18ac->mUnk_56e4) {
        if (func_020193c8(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a]], 12) != 0 && b != 0) {
            s32 f0 = 0;
            s32 f1 = 0;
            s32 f2 = 0;
            s32 f3 = 0;
            s32 x;
            s32 y;
            s32 t;
            t = b->vfunc_3();
            if (t == 3) {
                if (b->vfunc_56() != 0) {
                    f1 = 1;
                    x = b->vfunc_6();
                    y = b->vfunc_8();
                } else {
                    f0 = 1;
                    x = b->vfunc_6();
                    y = b->vfunc_8();
                    func_020192c0(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a]], y);
                }
            } else if (t == 4) {
                if (b->vfunc_99() != 255) {
                    f2 = 1;
                    x = b->vfunc_6();
                    y = b->vfunc_8();
                    func_020192c0(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a]], y);
                }
            } else if (t == 5) {
                f3 = 1;
                x = b->vfunc_6();
                y = b->vfunc_8();
                func_02019214(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a]], y);
            }
            if (x != 0 && y != 0) {
                if (f0 != 0) {
                    func_v113(5, x, y, 0);
                } else if (f1 != 0) {
                    func_v113(6, x, y, 0);
                } else if (f2 != 0) {
                    func_v113(7, x, y, 0);
                } else if (f3 != 0) {
                    func_v113(8, x, y, 0);
                }
            } else {
                func_v113(9, 0, 0, 0);
            }
        }
    }
    return 1;
}

s32 UnkStruct_0210b9d8::func_ov002_02107350(s32 a) {
    if (a == data_020f18ac->mUnk_56e4) {
        func_02070aac(mUnk_bfa8, 8, 128, 96, 0);
    }
    return 1;
}

s32 func_ov002_0210731c(UnkStruct_0210b9d8 *a, s32 b) {
    if (b == data_020f18ac->mUnk_56e4) {
        func_02070aac(a->mUnk_bfa8, 16, 128, 96, 0);
    }
    return 1;
}

s32 UnkStruct_0210b9d8::func_ov002_021072d8(s32 a) {
    Unk020fb90c *p;
    if (a == data_020f18ac->mUnk_56e4) {
        p = mUnk_bfa4[a];
        if (p != 0) {
            Unk02003260C *q = p->mUnk_1c;
            if (q != 0) {
                func_02070c4c(mUnk_bfa8, q->mUnk_08);
            }
        }
    }
    return 1;
}

s32 UnkStruct_0210b9d8::func_ov002_021072a4(s32 a) {
    if (a == data_020f18ac->mUnk_56e4) {
        func_v113(9, 0, 0, 0);
    }
    return 1;
}

s32 func_ov002_0210727c(UnkStruct_0210b9d8 *a, s32 b, Unk02003260C *c) {
    if (b == data_020f18ac->mUnk_56e4) {
        func_02070c74(a->mUnk_bfa8, c->mUnk_08);
    }
    return 1;
}

s32 UnkStruct_0210b9d8::func_ov002_02107244(s32 a) {
    Unk020f4724B *x;
    if (a == data_020f18ac->mUnk_56e4) {
        x = mUnk_bfa8->mUnk_09c;
        if (x != 0) {
            x->vfunc_10(16);
        }
    }
    return 1;
}

s32 UnkStruct_0210b9d8::func_ov002_021071f8(s32 a, s32 b) {
    Unk020fb90c *p;
    if (a == data_020f18ac->mUnk_56e4) {
        p = mUnk_bfa4[a];
        if (p != 0) {
            s32 t = p->mUnk_04;
            if (t == 14 || t == 15 || t == 16 || t == 69 || t == 71 || t == 73) {
                return func_ov002_020fc1e4(p, b);
            }
        }
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_021071ac(s32 a, s32 b) {
    Unk020fb90c *p;
    if (a == data_020f18ac->mUnk_56e4) {
        p = mUnk_bfa4[a];
        if (p != 0) {
            s32 t = p->mUnk_04;
            if (t == 14 || t == 15 || t == 16 || t == 69 || t == 71 || t == 73) {
                return func_ov002_020fc164(p, b);
            }
        }
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_0210713c(s32 a, s32 b) {
    Unk020fb90c *p;
    Unk020f4724B *x;
    if (a == data_020f18ac->mUnk_56e4) {
        p = mUnk_bfa4[a];
        if (p != 0) {
            s32 t = p->mUnk_04;
            if (t == 15 || t == 16 || t == 69 || t == 71) {
                if (b != 0) {
                    x = mUnk_bfa8->mUnk_09c;
                    if (x != 0) {
                        x->vfunc_14();
                    }
                } else {
                    x = mUnk_bfa8->mUnk_09c;
                    if (x != 0) {
                        x->vfunc_15();
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_02107118(s32 a, u32 b) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        return func_ov002_020fc5dc(p, b);
    }
    return 0;
}

void func_ov002_02107048(UnkStruct_0210b9d8 *a, u8 b, s32 c) {
    if (func_ov002_02106fc8(a, b) == 0) {
        func_02019448(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[b]], 12);
        if (func_02017b34(&data_020f18ac->mUnk_60dc[b]) != 0) {
            if (c != 0) {
                a->func_v113(11, 0, 0, 0);
            } else {
                a->func_v113(10, 0, 0, a->mUnk_b974 == 1);
            }
        } else {
            if (c != 0) {
                func_02070aac(a->mUnk_bfa8, 10, 128, 96, 0);
            } else {
                func_02070aac(a->mUnk_bfa8, 1, 128, 96, 0);
            }
        }
    }
}

void func_ov002_02107020(UnkStruct_0210b9d8 *a, u8 b) {
    if (func_ov002_02106fc8(a, b) != 0) {
        a->func_v113(9, 0, 0, 0);
    }
}

s32 func_ov002_02106fc8(UnkStruct_0210b9d8 *a, u8 b) {
    if (a->mUnk_bfa4[b] != 0) {
        if (func_020193c8(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[b]], 12) != 0) {
            return func_02070920(a->mUnk_bfa8);
        }
    }
    return 0;
}

s32 func_ov002_02106fb8(UnkStruct_0210b9d8 *a, u8 b) {
    return func_020708f0(a->mUnk_bfa8);
}

s32 UnkStruct_0210b9d8::func_ov002_02106f78(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        if (p->mUnk_1d8 != 0) {
            return p->mUnk_1d8C->vfunc_29();
        }
        if (p->mUnk_428 != 0) {
            return func_020a696c(p->mUnk_428);
        }
    }
    return 0;
}

s32 UnkStruct_0210b9d8::func_ov002_02106f38(s32 a) {
    Unk020fb90c *p = mUnk_bfa4[a];
    if (p != 0) {
        if (p->mUnk_1d8 != 0) {
            return p->mUnk_1d8C->vfunc_25();
        }
        if (p->mUnk_428 != 0) {
            return func_020a699c(p->mUnk_428);
        }
    }
    return 0;
}

// non-matching: size, frame: push {lr}, sub sp, #4 vs push {r4, lr}; the pointer loads at +0x4, +0x8 and +0x14:
// r1 and r2 vs r3 and r4; movs r1 and adds r2 before the bl vs no movs; 0x54 vs 0x4c
s32 UnkStruct_0210b9d8::func_ov002_02106eec() {
    Unk020fb90c *p = mUnk_bfa4[data_020f18ac->mUnk_56e4];
    if (p != 0 && (p->mUnk_1d8 != 0 || p->mUnk_428 != 0)) {
        return func_020708cc(mUnk_bfa8, 0, 0);
    }
    return 0;
}

void UnkStruct_0210b9d8::func_ov002_02106edc(s32 a, s32 b) {
    ((UnkStruct_02063c04 *) &mUnk_b38c)->func_02063c70(a, b);
}

s32 UnkStruct_0210b9d8::func_ov002_02106ebc() {
    if (((UnkStruct_02063c04 *) &mUnk_b38c)->func_02064164() == 0) {
        return 1;
    }
    return 0;
}

void func_ov002_02106eb0(UnkStruct_0210b9d8 *a) {
    a->mUnk_b99b = 0;
}

void func_ov002_02106ea4(UnkStruct_0210b9d8 *a, u8 b) {
    a->mUnk_b99c = b;
}

void func_ov002_02106e98(UnkStruct_0210b9d8 *a, u8 b) {
    a->mUnk_b99d = b;
}

void func_ov002_02106e8c(UnkStruct_0210b9d8 *a, u8 b) {
    a->mUnk_b99e = b;
}

void UnkStruct_0210b9d8::func_ov002_02106e80(u8 a) {
    mUnk_b99f = a;
}

void UnkStruct_0210b9d8::func_ov002_02106e60(u8 a) {
    mUnk_b9a0 = a;
    if (a != 0) {
        func_020707e8((Unk020707e8 *) data_020f4724);
    }
}

void func_ov002_02106d2c(UnkStruct_0210b9d8 *a) {
    Unk020f18ac *g = data_020f18ac;
    u16 i = g->mUnk_56e4;
    s32 t;
    if (a->mUnk_b99f == 0) {
        t = 1;
    } else {
        t = 0;
    }
    if (func_020193c8(&g->mUnk_56ec[g->mUnk_56e6[i]], 12) == 0) {
        t = 1;
    }
    if (a->mUnk_b99c != 0) {
        t = 1;
    }
    if (a->mUnk_b99d != 0) {
        t = 1;
    }
    if (a->mUnk_b99e != 0) {
        t = 0;
    }
    if (a->mUnk_b9a0 != 0) {
        t = 0;
        a->mUnk_b9a2 = t;
    }
    if (a->mUnk_b9a2 != 0) {
        a->mUnk_b9a2--;
    }
    if (a->mUnk_b99b != 0) {
        if (a->mUnk_b9a4 != 0) {
            a->mUnk_b9a4--;
            if (a->mUnk_b9a4 == 0) {
                func_020707c8(a->mUnk_bfa8);
            }
        }
    }
    if (t != 0) {
        a->mUnk_b9a2 = 20;
        if (a->mUnk_b99b == 0) {
            t = 1;
            a->mUnk_bfa8->mUnk_0b4.mUnk_130 = t;
            a->mUnk_b99b = t;
            a->mUnk_b9a4 = 20;
        }
    } else {
        if (a->mUnk_b99b != 0) {
            if (a->mUnk_b9a2 == 0) {
                if (a->mUnk_bfa4[i]->mUnk_12 == 0) {
                    t = 3;
                    a->mUnk_bfa8->mUnk_0b4.mUnk_130 = t;
                    a->mUnk_b99b = 0;
                    func_020707e8((Unk020707e8 *) a->mUnk_bfa8);
                }
            }
        }
    }
}
