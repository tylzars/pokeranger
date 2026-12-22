#include "main/code_0205a33c.h"
#include "main/code_0201a654.h"
#include "main/code_02002770.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"

#pragma thumb on

static inline s32 func_0205a33c_inline(Unk02040018E *d, s32 n, s32 m) {
    if (d != 0) {
        Vec3 v = d->mUnk_19ec;
        v.x += n << 9;
        v.y = 0;
        v.z += m << 9;
        return func_02059db8_inline_b(d, v.x, v.y, v.z);
    }
    return 0;
}
static inline s32 func_0205a33c_inline2(Unk02040018E *d, Unk02059db8D *c) {
    if (d != 0) {
        Vec3 v = d->mUnk_19ec;
        v.x += c->mUnk_00 << 9;
        v.y = 0;
        v.z += c->mUnk_02 << 9;
        return func_02059db8_inline5(&v);
    }
    return 0;
}
static inline s32 func_0205a33c_inline3(Unk02040018E *d, Unk02059db8D *c) {
    if (d != 0) {
        Vec3 v = d->mUnk_19ec;
        v.x += c->mUnk_00 << 9;
        v.y = 0;
        v.z += c->mUnk_02 << 9;
        return func_02059db8_inline7(&v);
    }
    return 0;
}
void func_0205a33c(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8D *c, Unk02040018E *d, s32 e) {
    Unk02003260A *o;
    Unk02003260A *r;
    s32 t;
    s32 s;
    Unk02059db8F *p;
    if (c == 0) {
        return;
    }
    t = b->mUnk_04;
    if (c->mUnk_09 == 3 && c->mUnk_0a >= c->mUnk_0b) {
        if (c->mUnk_0a > t && c->mUnk_0b <= t) {
            return;
        }
    } else {
        if ((c->mUnk_09 & 1) != 0 && c->mUnk_0a > t) {
            return;
        }
        if ((c->mUnk_09 & 2) != 0 && c->mUnk_0b <= t) {
            return;
        }
    }
    if (func_02007818(&a->mUnk_1c) == 0) {
        if (a->mUnk_0e != 0) {
            a->mUnk_0e--;
            return;
        }
        s = func_0205a33c_inline(d, c->mUnk_00, c->mUnk_02);
        if (s != 0 && e == 0) {
            return;
        }
        if (c->mUnk_06 == 0) {
            func_0205af0c(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, d, a->mUnk_10, b);
            a->mUnk_0e = 0x708;
        } else if (c->mUnk_06 == 1) {
            s = func_0205a33c_inline2(d, c);
            if (s != 0 || e != 0) {
                s32 q = c->mUnk_0c;
                s32 g = 0;
                s32 f = 0;
                s32 h = 0;
                s32 k = 0;
                s32 l = 0;
                p = c->mUnk_10;
                if (p != 0) {
                    if (p->mUnk_00 != 0) {
                        g = p->mUnk_00;
                        l = p->mUnk_02;
                    } else if (p->mUnk_05 != 0) {
                        f = 1;
                        l = p->mUnk_02;
                    } else if (p->mUnk_04 != 0) {
                        h = p->mUnk_04;
                        k = p->mUnk_06;
                    }
                }
                if (e != 0 && f == 0) {
                    func_0205ae30(a, q, c->mUnk_00, c->mUnk_02, 0, d, a->mUnk_10, 0, 0);
                } else if (h != 0) {
                    func_0205ad54(a, q, c->mUnk_00, c->mUnk_02, d, a->mUnk_10, h, k);
                } else if (f != 0) {
                    r = func_0205ac88(a, q, c->mUnk_00, c->mUnk_02, d, a->mUnk_10, l);
                    if (e != 0 && r != 0) {
                        r->vfunc_cc();
                        r->vfunc_d0();
                    }
                } else {
                    func_0205ae30(a, q, c->mUnk_00, c->mUnk_02, 0, d, a->mUnk_10, g, l);
                }
                a->mUnk_0e = 0x708;
            }
        } else if (c->mUnk_06 == 2) {
            s = func_0205a33c_inline3(d, c);
            if (s != 0 || e != 0) {
                func_0205afc8(a, b, c, d, a->mUnk_10);
                a->mUnk_0e = 600;
            }
        } else if (c->mUnk_06 == 5) {
            func_0205abc8(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, d, a->mUnk_10);
        }
        o = func_02007818(&a->mUnk_1c) != 0 ? a->mUnk_1c.mUnk_00 : 0;
        if (o == 0) {
            return;
        }
        if (c->mUnk_04 != 0) {
            o->mUnk_478 = c->mUnk_04;
        }
        s = func_0201ad40(data_020f18b4, o);
        if (s > 0) {
            func_02002770(data_020f1884, (Unk02002708 *) o, s);
        }
        a->mUnk_16 = o->mUnk_478;
        a->mUnk_18 = s;
    } else {
        if (c->mUnk_06 == 0 || c->mUnk_06 == 5) {
            return;
        }
        Vec3 *q = func_020077c8(&a->mUnk_1c);
        if (func_02059db8_inline6(d, q) != 0) {
            return;
        }
        q = func_020077c8(&a->mUnk_1c);
        if (func_02059db8_inline(q) != 0) {
            return;
        }
        if (func_020077fc(&a->mUnk_1c) == 4) {
            return;
        }
        o = func_02007818(&a->mUnk_1c) != 0 ? a->mUnk_1c.mUnk_00 : 0;
        if (o != 0) {
            o->vfunc_04();
        }
        func_02007830(&a->mUnk_1c, 0);
        a->mUnk_0e = 0;
    }
}
