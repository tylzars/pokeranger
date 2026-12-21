#include "ov002/code_02109f14.h"
#include "ov002/code_020ff9c8.h"
#include "ov002/code_021098f0.h"
#include "ov002/code_020fd920.h"
#include "main/code_02007bc4.h"
#include "main/code_02007818.h"
#include "main/code_02007610.h"
#include "main/code_0201c21c.h"
#include "main/code_02019218.h"
#include "main/code_02045a9c.h"
#include "main/code_02053e88.h"
#include "main/code_0201b854.h"
#include "main/code_02001650.h"
#include "main/code_02074ad4.h"
#include "main/code_0201a3d8.h"
#include "main/code_02048acc.h"
#include "main/code_020346f0.h"
#include "ov002/code_02108820.h"
#include "ov002/code_0210a5c8.h"
#include "main/code_020147d4.h"
#include "main/code_0204efa8.h"
#include "main/code_02046e3c.h"
#include "main/code_02049e1c.h"
#include "ov002/code_0210b2c0.h"
#include "main/code_02001afc.h"

#pragma thumb on
static inline s32 func_ov002_02109f14_inline(UnkStruct_02007bc4 *p) {
    if (p != 0) {
        s32 t = p->vfunc_08();
        if (t == 5 || t == 3 || (t == 2 && p->vfunc_18c() == 255)) {
            return 0;
        }
    }
    return 1;
}

static inline s32 func_ov002_02109f14_inlineB(Unk02003260A *p) {
    if (p != 0) {
        if (p->vfunc_08() != 4) {
            return 0;
        }
        if (p->vfunc_d4() != 0) {
            return 0;
        }
        if (*OFFSET_PTR(u8, p, 0x65c) != 0) {
            return 0;
        }
        return 1;
    }
    return 0;
}

static inline s32 func_ov002_02109f14_inlineC(s32 k) {
    if (k == 23) {
        return 1;
    }
    if (k == 24) {
        return 0;
    }
    if (k == 29) {
        return 1;
    }
    if (k == 30) {
        return 1;
    }
    if (k == 48) {
        return 1;
    }
    if (k == 49) {
        return 1;
    }
    if (k == 7) {
        return 1;
    }
    if (k > 16 && k < 21) {
        return 1;
    }
    return 0;
}

static inline s32 func_ov002_02109f14_inlineD(s32 k) {
    if (k == 7) {
        return 0;
    }
    if (k > 1 && k < 15) {
        return 1;
    }
    return 0;
}

// non-matching: size, frame: sub sp #116 vs #124; the loop counter at [sp, #44] vs [sp, #48]; the Vec3 locals at sp+80
// and sp+104 vs sp+112 and sp+88; the loop over mUnk_6f1c leaves through its test vs a jump straight to the load of the
// element; the data_020f18c8 pointer and the first result of the two virtual calls kept in registers vs stored at
// [sp, #52] to [sp, #80]; 4 bytes smaller
s32 func_ov002_02109f14(ModeField *a, s32 b, Unk02108820C *c, Unk02108820B *d) {
    Unk020fb90c *p;
    s32 r;
    s32 q;
    s32 t;
    s32 s;
    s32 e;
    s32 u;
    s32 i;
    s32 k;
    Unk02003260A *g1;
    Unk02003260A *g2;
    Unk02003260A *g3;
    Unk02003260A *y;
    UnkStruct_02007bc4 *x;
    MapMgr *w;
    Unk02003260C *f;
    Unk02003260C **v1;
    UnkStruct_020f18c8 *o;
    Vec3 v3;
    r = 0;
    q = 0;
    t = 0;
    p = *(Unk020fb90c **) ((u8 *) a + 0xbfa4 + b * 4);
    if (p->mUnk_1c != 0) {
        s = *OFFSET_PTR(u8, p->mUnk_1c, 0x1a2d);
    } else {
        s = r;
    }
    if (func_ov002_020fff98(p) != 0) {
        if (func_02007818(&p->mUnk_43c) != 0) {
            g1 = p->mUnk_43c.mUnk_00;
        } else {
            g1 = 0;
        }
        if (func_02007818(&p->mUnk_454) != 0) {
            g2 = p->mUnk_454.mUnk_00;
        } else {
            g2 = 0;
        }
        if (func_02007818(&p->mUnk_44c) != 0) {
            g3 = p->mUnk_44c.mUnk_00;
        } else {
            g3 = 0;
        }
        p->mUnk_488 = 240;
        if (d != 0) {
            x = d->vfunc_0c();
        } else {
            x = 0;
        }
        u = func_ov002_0210a5e8(b, c, x);
        e = 0;
        if (s != 0) {
            if (func_ov002_02109f14_inline(x) == 0) {
                x = 0;
            }
        }
        if (x == 0) {
            if (d == 0 && u == 0) {
                if (func_02045a9c(OFFSET_PTR(UnkStruct_02045bc0, a, 0x34), *(&data_020f18ac->mUnk_56e8 + p->mUnk_0c),
                                  5) != 0 &&
                    s == 0) {
                    w = data_020f44bc;
                    if (w->mUnk_6f18 != 0) {
                        const Vec3 &v2 = func_02053e88(w->mUnk_6f18);
                        for (i = 0; i < 4; i++) {
                            v1 = &w->mUnk_6f1c[i];
                            if (*v1 != 0 && (*v1)->vfunc_34((Vec3 *) &v2) != 0) {
                                break;
                            }
                        }
                        if (i < 4) {
                            f = *v1;
                        } else {
                            f = 0;
                        }
                        if (f != 0) {
                            v3.x = f->mUnk_19ec.x + (f->mUnk_1a10 + ((c->mUnk_00 - 128) << 9));
                            v3.y = 0;
                            v3.z = f->mUnk_19ec.y + (f->mUnk_1a18 + ((c->mUnk_04 - 96) << 9));
                            Vec3 v4 = v3;
                            if (func_0201bc7c(data_020f18b8, b, (Unk02040018E *) f, &v4) != 0) {
                                func_02001ab8(&data_020f1878->mUnk_8c[*(&data_020f18ac->mUnk_56e8 + b)]);
                                t = 1;
                            }
                        }
                    }
                }
            }
            if (func_02045a9c(OFFSET_PTR(UnkStruct_02045bc0, a, 0x34), *(&data_020f18ac->mUnk_56e8 + p->mUnk_0c), 5) !=
                0) {
                func_ov002_02108e14(p, 0);
            }
            g3 = 0;
            g2 = 0;
            g1 = 0;

        } else {
            if (u == 0 && x->vfunc_40(b) != 0) {
                e = 1;
            } else {
                e = 0;
            }
            if (x->vfunc_08() == 4) {
                if (func_ov002_02109f14_inlineB(x) != 0) {
                    func_0201a3d8(data_020f18b0, 0x1100000d, 1);
                    k = x->vfunc_44();
                    if (k > 32 && k < 36 && b == x->vfunc_34() &&
                        (func_ov002_0210a7d4(x) != 0 || func_0201c21c(data_020f18b8, 0x10007b) != 0) &&
                        data_020f18c8->vfunc_11(x->vfunc_34(), x->vfunc_18c(), 1) != 0) {
                        g1 = 0;
                        g2 = 0;
                    } else {
                        if (func_ov002_02109f14_inlineC(x->vfunc_44()) != 0 && b == x->vfunc_34() &&
                            (func_ov002_0210a7d4(x) != 0 || func_0201c21c(data_020f18b8, 0x10007b) != 0) &&
                            data_020f18c8->vfunc_12(x->vfunc_34(), x->vfunc_18c()) != 0) {
                            g1 = 0;
                            g2 = 0;
                            q = 1;
                        } else {
                            if (func_ov002_02109f14_inlineD(x->vfunc_44()) == 0) {
                                g1 = x;
                                g3 = x;
                                r = 0;
                                q = 1;
                            } else {
                                g1 = x;
                                g3 = x;
                                r = 1;
                                q = 1;
                            }
                        }
                    }
                    OFFSET_PTR(Unk021098f0A, p, 0x468)->vfunc_08(34);
                    t = 1;
                } else {
                    t = 0;
                }
            } else if (x->vfunc_08() == 5) {
                func_0201a3d8(data_020f18b0, 0x1100000e, 1);
                g1 = x;
                g2 = x;
                r = 0;
                q = 1;
                OFFSET_PTR(Unk021098f0A, p, 0x468)->vfunc_08(33);
                t = 1;
            } else if (x->vfunc_08() == 3) {
                func_0201a3d8(data_020f18b0, 0x1100000c, 1);
                g1 = x;
                g2 = x;
                q = 1;
                OFFSET_PTR(Unk021098f0A, p, 0x468)->vfunc_08(34);
                t = 1;
            } else if (x->vfunc_08() == 1) {
                if (e != 0) {
                    g1 = 0;
                    g2 = 0;
                } else {
                    g1 = x;
                    g2 = x;
                }
                t = 1;
            } else if (x->vfunc_08() == 2) {
                if (e != 0) {
                    func_0201a3d8(data_020f18b0, 0x1100000b, 1);
                }
                if (e != 0) {
                    g1 = x;
                    g2 = x;
                    OFFSET_PTR(Unk021098f0A, p, 0x468)->vfunc_08(34);
                } else {
                    g1 = x;
                    g2 = x;
                    OFFSET_PTR(Unk021098f0A, p, 0x468)->vfunc_08(37);
                }
                t = 1;
            }
            func_02001ab8(&data_020f1878->mUnk_8c[*(&data_020f18ac->mUnk_56e8 + b)]);
        }
        if (func_02007818(&p->mUnk_43c) != 0) {
            y = p->mUnk_43c.mUnk_00;
        } else {
            y = 0;
        }
        if (y != g1) {
            func_020076c0(&p->mUnk_43c, 0);
            func_02007830(&p->mUnk_43c, g1);
        }
        func_020076c0(&p->mUnk_43c, 1);
        if (func_02007818(&p->mUnk_44c) != 0) {
            y = p->mUnk_44c.mUnk_00;
        } else {
            y = 0;
        }
        if (y != g3) {
            func_020076c0(&p->mUnk_44c, 0);
            func_02007650(&p->mUnk_44c, 0);
            func_02007830(&p->mUnk_44c, g3);
        }
        func_020076c0(&p->mUnk_44c, 1);
        if (func_02007818(&p->mUnk_454) != 0) {
            y = p->mUnk_454.mUnk_00;
        } else {
            y = 0;
        }
        if (y != g2) {
            func_020076c0(&p->mUnk_454, 0);
            func_02007650(&p->mUnk_454, 0);
            func_02007830(&p->mUnk_454, g2);
        }
        func_020076c0(&p->mUnk_454, 1);
        if (q != 0) {
            a->func_v38(b, x);
        }
        if (e != 0) {
            func_02007830(&p->mUnk_43c, 0);
            func_02007830(&p->mUnk_454, 0);
        }
    }
    if (a->mUnk_b999 != 0) {
        r = 0;
    }
    if (r != 0) {
        p->mUnk_0e = 1;
        func_02001ab8(&data_020f1878->mUnk_8c[*(&data_020f18ac->mUnk_56e8 + b)]);
    }
    return r | (t != 0 ? 2 : 0);
}
#pragma thumb off
