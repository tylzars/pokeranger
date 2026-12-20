#include "main/code_02059db8.h"
#include "main/code_0201a654.h"
#include "main/code_02002770.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"
#include "main/code_0204307c.h"

#pragma thumb on

// non-matching: size, frame: sub sp is #196 against #188; the halfword at +0xe of the pointer at +4 is loaded into r6
// and the one at +0xc into a stack slot before the check of c, where the loads here go to two stack slots; the range
// test result is built through r3 where r1 is used; 4 bytes larger
void func_02059db8(Unk02059db8 *a, Unk02059db8E *b, Unk02040018E *c, s32 d, u8 e) {
    Unk02059db8B *p;
    Unk02003260A *r;
    Unk02003260A *o;
    s32 k;
    s32 x;
    s32 y;
    s32 z;
    s32 w;
    s32 s;
    if (a->mUnk_00 != 0 || (a->mUnk_04 != 0 && a->mUnk_04->mUnk_00 != 0)) {
        func_0205a898(a, c, a->mUnk_10);
        return;
    }
    p = a->mUnk_04;
    if (p == 0) {
        return;
    }
    if (p->mUnk_02 != 0) {
        k = 1;
    } else if (p->mUnk_04 != 0) {
        k = 0;
    } else if (p->mUnk_06 != 0) {
        k = 5;
    } else {
        return;
    }
    x = 0;
    y = 0;
    z = 0;
    w = 0;
    if (data_020f18b8 != 0) {
        if (func_0201c184(data_020f18b8, &p->mUnk_2c) != 0) {
            w = 1;
        }
    }
    if (w != 0) {
        if (func_0201c184(data_020f18b8, &a->mUnk_04->mUnk_38) != 0) {
            z = 1;
        }
    }
    if (z != 0) {
        if (func_0201c184(data_020f18b8, &a->mUnk_04->mUnk_44) != 0) {
            y = 1;
        }
    }
    if (y != 0) {
        if (func_0201c184(data_020f18b8, &a->mUnk_04->mUnk_50) != 0) {
            x = 1;
        }
    }
    if (func_02007818(&a->mUnk_1c) == 0) {
        if (x == 0) {
            return;
        }
        if (a->mUnk_0e != 0) {
            a->mUnk_0e--;
            return;
        }
        if (d == 0 && e == 0) {
            u16 m = a->mUnk_04->mUnk_0e;
            u16 n = a->mUnk_04->mUnk_0c;
            s32 t = 0;
            if (c != 0) {
                Vec3 v = c->mUnk_19ec;
                v.x += n << 9;
                v.y = 0;
                v.z += m << 9;
                t = func_02059db8_inline_b(c, v.x, v.y, v.z);
            }
            if (t != 0) {
                return;
            }
        }
        if (k == 0) {
            p = a->mUnk_04;
            func_0205af0c(a, p->mUnk_04, p->mUnk_0c, p->mUnk_0e, c, a->mUnk_10, b);
            a->mUnk_0e = 0x708;
        } else if (k == 1) {
            u16 m = a->mUnk_04->mUnk_0e;
            u16 n = a->mUnk_04->mUnk_0c;
            s32 t = 0;
            if (c != 0) {
                Vec3 v = c->mUnk_19ec;
                v.x += n << 9;
                v.y = 0;
                v.z += m << 9;
                t = func_02059db8_inline(&v);
            }
            if (t != 0 || e != 0) {
                p = a->mUnk_04;
                s32 f = (p->mUnk_12 & 1) != 0 ? 1 : 0;
                if (e != 0) {
                    r = func_0205ae30(a, p->mUnk_02, p->mUnk_0c, p->mUnk_0e, p->mUnk_10, c, a->mUnk_10, 0, 0);
                } else {
                    r = func_0205ae30(a, p->mUnk_02, p->mUnk_0c, p->mUnk_0e, p->mUnk_10, c, a->mUnk_10, f, 0);
                }
                if (r != 0) {
                    if ((a->mUnk_04->mUnk_12 & 2) != 0) {
                        r->mUnk_418 |= 0x80000;
                    }
                    if ((a->mUnk_04->mUnk_12 & 8) != 0) {
                        r->mUnk_418 |= 0x1000000;
                    }
                    if ((a->mUnk_04->mUnk_12 & 4) != 0) {
                        r->mUnk_2fc = 1;
                    }
                    if ((a->mUnk_04->mUnk_12 & 0x100) != 0) {
                        r->mUnk_418 |= 0x200000;
                    }
                    u16 g = a->mUnk_04->mUnk_12;
                    if ((g & 0x10) != 0) {
                        func_02043198((UnkStruct_020346f0 *) r, 0);
                    } else if ((g & 0x20) != 0) {
                        func_02043198((UnkStruct_020346f0 *) r, 1);
                    }
                }
                a->mUnk_0e = 0x708;
            }
        } else if (k == 5) {
            p = a->mUnk_04;
            func_0205abc8(a, p->mUnk_06, p->mUnk_0c, p->mUnk_0e, c, a->mUnk_10);
            a->mUnk_0e = 0x708;
        }
        o = func_02007818(&a->mUnk_1c) != 0 ? a->mUnk_1c.mUnk_00 : 0;
        if (o == 0) {
            return;
        }
        if (a->mUnk_04->mUnk_08 != 0) {
            o->mUnk_478 = a->mUnk_04->mUnk_08;
        }
        s = func_0201ad40(data_020f18b4, o);
        if (s == 0) {
            s = a->mUnk_04->mUnk_28;
        }
        if (s > 0) {
            func_02002770(data_020f1884, (Unk02002708 *) o, s);
        }
        a->mUnk_16 = o->mUnk_478;
        a->mUnk_18 = s;
        func_02003810(data_020f1884, (s32) o);
    } else if (x == 0) {
        if (func_020077fc(&a->mUnk_1c) == 4) {
            return;
        }
        o = func_02007818(&a->mUnk_1c) != 0 ? a->mUnk_1c.mUnk_00 : 0;
        if (o != 0) {
            o->vfunc_04();
        }
        func_02007830(&a->mUnk_1c, 0);
        a->mUnk_0e = 0;
    } else {
        Vec3 *q = func_020077c8(&a->mUnk_1c);
        if (func_02059db8_inline_b(c, q->x, q->y, q->z) != 0) {
            return;
        }
        q = func_020077c8(&a->mUnk_1c);
        if (func_02059db8_inline(q) != 0) {
            return;
        }
        if (func_020077fc(&a->mUnk_1c) == 5) {
            return;
        }
        if (func_020077fc(&a->mUnk_1c) == 6) {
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
