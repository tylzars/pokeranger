#include "ov002/code_021098f0.h"
#include "ov002/code_020ff9c8.h"
#include "ov002/code_020fd920.h"
#include "main/code_02007bc4.h"
#include "main/code_02007818.h"
#include "main/code_02007610.h"
#include "main/code_0201c21c.h"
#include "main/code_02002e6c.h"
#include "main/code_02019218.h"
#include "ov002/code_0210a5c8.h"
#include "main/code_0204efa8.h"
#include "main/code_020147d4.h"
#include "ov002/code_02108820.h"
#include "main/code_02045bc0.h"
#include "main/code_02046e3c.h"
#include "main/code_02049e1c.h"
#include "ov002/code_0210b2c0.h"
#include "main/code_02001afc.h"

#pragma thumb on
static inline s32 func_ov002_021098f0_inline(UnkStruct_02007bc4 *p) {
    if (p != 0) {
        s32 t = p->vfunc_08();
        if (t == 5 || t == 3 || (t == 2 && p->vfunc_18c() == 255)) {
            return 0;
        }
    }
    return 1;
}

static inline s32 func_ov002_021098f0_inlineB(Unk02003260A *p) {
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

static inline s32 func_ov002_021098f0_inlineC(s32 k) {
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

static inline s32 func_ov002_021098f0_inlineD(s32 k) {
    if (k == 7) {
        return 0;
    }
    if (k > 1 && k < 15) {
        return 1;
    }
    return 0;
}

// non-matching: regs: the four lsls #7 at +0x610..+0x61c write r0, r4, r4, r4 vs r4, r0, r0, r0; 4 words differ
s32 func_ov002_021098f0(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c) {
    Unk020fb90c *p;
    s32 h;
    s32 r;
    s32 s;
    Unk02003260A *g1;
    Unk02003260A *g2;
    Unk02003260A *g3;
    Unk02003260A *g4;
    Unk02003260G v1;
    Unk02003260A *x;
    UnkStruct_02007bc4 *y;
    s32 k;
    s32 w;
    s32 m;
    h = 0;
    r = 0;
    p = *(Unk020fb90c **) ((u8 *) a + 0xbfa4 + b * 4);
    if (p->mUnk_1c != 0) {
        s = *OFFSET_PTR(u8, p->mUnk_1c, 0x1a2d);
    } else {
        s = h;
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
        if (func_02007818(&p->mUnk_444) != 0) {
            g4 = p->mUnk_444.mUnk_00;
        } else {
            g4 = 0;
        }
        v1.mUnk_00 = p->mUnk_444.mUnk_00;
        v1.mUnk_04 = p->mUnk_444.mUnk_04;
        p->mUnk_488 = 240;
        if (func_02007818(&p->mUnk_43c) != 0) {
            x = p->mUnk_43c.mUnk_00;
        } else {
            x = 0;
        }
        if (c != 0) {
            y = c->vfunc_0c();
        } else {
            y = 0;
        }
        if (s != 0) {
            if (func_ov002_021098f0_inline(y) == 0) {
                y = 0;
            }
        }
        if (a->mUnk_b999 != 0) {
            y = 0;
        }
        if (x == 0) {
            g4 = 0;
        } else if (x != 0 && x == y) {
        } else {
            g4 = 0;
            if (x->vfunc_08() == 4) {
                g2 = 0;
                if (func_ov002_021098f0_inlineB(x) == 0) {
                    *((u8 *) a + *(&data_020f18ac->mUnk_56e8 + b) * 140 + 63) = 1;
                    x = 0;
                    g1 = 0;
                    g3 = 0;
                    g2 = 0;
                } else if (func_ov002_0210a7d4((UnkStruct_02007bc4 *) x) != 0 ||
                           func_0201c21c(data_020f18b8, 0x10007b) != 0) {
                    if (y == 0) {
                        if (func_ov002_021098f0_inlineC(x->vfunc_44()) != 0) {
                            g2 = y;
                            g4 = y;
                            h = 1;
                        }
                    } else if (y->vfunc_08() == 5) {
                        if (func_ov002_021098f0_inlineD(x->vfunc_44()) != 0) {
                            k = x->vfunc_44();
                            w = x->vfunc_48();
                            if (y->vfunc_68(k, w, 1) != -1) {
                                if (x->vfunc_7c(y) != 0) {
                                    g2 = y;
                                    g4 = y;
                                    func_02002e6c(data_020f1884, x);
                                    func_ov002_020fc784(p, x);
                                }
                            }
                        }
                    }
                }
            } else if (x->vfunc_08() == 5) {
                g3 = 0;
                if (x == y) {
                    g2 = y;
                    g4 = y;
                }
            } else if (x->vfunc_08() == 3) {
                if (x == y) {
                    g2 = y;
                    g4 = y;
                }
            } else if (x->vfunc_08() == 1) {
                if (x == y) {
                    g2 = y;
                    g4 = y;
                }
            } else if (x->vfunc_08() == 2) {
                if (x == y) {
                    g2 = y;
                    g4 = y;
                }
            }
            r = 1;
            if (a->mUnk_b999 != 0) {
                r = 0;
            } else if (func_ov002_020fd938(p) != 0) {
                r = 0;
            } else if (x == 0) {
                r = 0;
            } else if (x->vfunc_08() == 5) {
                r = 0;
            } else if (x->vfunc_08() == 3 || x->vfunc_08() == 1 || x->vfunc_08() == 2) {
                r = 0;
            } else if (x->vfunc_08() == 4) {
                if (func_ov002_0210a7d4((UnkStruct_02007bc4 *) x) == 0 && func_0201c21c(data_020f18b8, 0x10007b) == 0) {
                    r = 0;
                } else {
                    k = x->vfunc_44();
                    if (((m = x->vfunc_44()) > 22 && m < 26) || ((m = x->vfunc_44()) > 27 && m < 31) ||
                        ((m = x->vfunc_44()) > 32 && m < 36)) {
                        r = 0;
                    }
                    if (func_ov002_021098f0_inlineD(k) == 0) {
                        r = 0;
                    }
                }
            }
        }
        if (func_02007818(&p->mUnk_43c) != 0) {
            x = p->mUnk_43c.mUnk_00;
        } else {
            x = 0;
        }
        if (x != g1) {
            func_020076c0(&p->mUnk_43c, 0);
            func_02007830(&p->mUnk_43c, g1);
        }
        func_020076c0(&p->mUnk_43c, 1);
        if (func_02007818(&p->mUnk_44c) != 0) {
            x = p->mUnk_44c.mUnk_00;
        } else {
            x = 0;
        }
        if (x != g3) {
            func_020076c0(&p->mUnk_44c, 0);
            func_02007650(&p->mUnk_44c, 0);
            func_02007830(&p->mUnk_44c, g3);
        }
        func_020076c0(&p->mUnk_44c, 1);
        if (func_02007818(&p->mUnk_454) != 0) {
            x = p->mUnk_454.mUnk_00;
        } else {
            x = 0;
        }
        if (x != g2) {
            func_020076c0(&p->mUnk_454, 0);
            func_02007650(&p->mUnk_454, 0);
            func_02007830(&p->mUnk_454, g2);
        }
        func_020076c0(&p->mUnk_454, 1);
        if (func_02007818(&p->mUnk_444) != 0) {
            x = p->mUnk_444.mUnk_00;
        } else {
            x = 0;
        }
        if (x != g4) {
            func_020076c0(&p->mUnk_444, 0);
            func_02007830(&p->mUnk_444, g4);
        }
        func_020076c0(&p->mUnk_444, 1);
        w = *(&data_020f18ac->mUnk_56e8 + p->mUnk_0c);
        if (func_02007818(&p->mUnk_444) != 0 || h != 0) {
            a->func_v121(w, 1);
            func_02007650(&p->mUnk_44c, 1);
            func_02007650(&p->mUnk_454, 1);
            a->func_v120(w);
            a->func_v124(w, 1);
            a->func_v122(w);
            r = 0;
        } else {
            a->func_v121(w, 0);
            func_02007650(&p->mUnk_44c, 0);
            func_02007650(&p->mUnk_454, 0);
        }
        if (func_02007818(&p->mUnk_444) != 0 || h != 0) {
            if (func_02007818(&v1) != 0) {
                x = v1.mUnk_00;
            } else {
                x = 0;
            }
            if (func_02007818(&p->mUnk_444) != 0) {
                g1 = p->mUnk_444.mUnk_00;
            } else {
                g1 = 0;
            }
            if (g1 != x) {
                OFFSET_PTR(Unk021098f0A, p, 0x468)->vfunc_08(35);
            }
        }
    }
    return r;
}
#pragma thumb off
