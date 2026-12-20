#include "main/code_02044264.h"
#include "main/code_02003260.h"
#include "main/code_0202cb30.h"
#include "main/code_02015cb4.h"
#include "main/code_02041f44.h"
#include "main/code_02042000.h"
#include "main/code_02043000.h"
#include "main/code_02043e5c.h"
#include "main/code_020438b4.h"
#include "main/code_0203f27c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_02044934.h"
#include "main/code_0206e858.h"
#include "main/code_0206efd8.h"
#include "main/code_020a5d28.h"
#include "main/code_020b132c.h"
#include "main/code_02022808.h"
#include "main/code_020147d4.h"
#include "main/code_02016f20.h"
#include "main/code_02001afc.h"
#include "main/code_0206eb40.h"

#pragma thumb on

// non-matching: regs, sched: 5 words differ from +0xf4: the data_020f398c pointer is loaded into r2 and the clamped
// index is kept in r1, not the pointer in r1 and the index in r0; the stack value shifted left by 5 goes to r3, not r1
void func_02044264(UnkStruct_020346f0 *a, s32 b, s32 c) {
    u8 r7;
    if (a->mUnk_639 != 0) {
        return;
    }
    r7 = a->mUnk_63d;
    if (a->mUnk_632 != 0) {
        a->mUnk_630 = 0;
        func_0203fd6c(a, 2);
    }
    if (b > 255) {
        b = 255;
    }
    a->mUnk_63d = b;
    if (a->mUnk_63d != 0) {
        a->mUnk_63c = 1;
    }
    switch (a->mUnk_618) {
        case 0x39:
        case 0x3a:
        case 0x3b:
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x47:
        case 0x4a:
        case 0x5a:
            break;
        default:
            switch (func_02042d08(a)) {
                case 0x34:
                    a->mUnk_66c = 0;
                    func_0203fd6c(a, 0x21);
                    break;
                case 0x35:
                    a->mUnk_66c = 1;
                    func_0203fd6c(a, 0x21);
                    break;
            }
    }
    Unk0203f27cB *r1 = a->mUnk_4b8;
    s32 r6 = r1->mUnk_1a;
    if (b > 0) {
        if (r7 < b) {
            s32 t = r1->mUnk_1c;
            if (t > 0) {
                s32 u = r1->mUnk_1e;
                s32 d = b - func_02044038(a);
                if (d > 0) {
                    s32 g;
                    Unk020f398c *h = data_020f398c;
                    g = *(u8 *) (u * 32 + ((s32) h->mUnk_0c + ((u32) (d - 1) > 31 ? 31 : d - 1)));
                    if (g > 0) {
                        t = t * g;
                        a->mUnk_70c += t / 100;
                    }
                }
            }
            s32 w;
            switch (c) {
                case 0:
                case 1:
                    w = 0;
                    break;
                case 2:
                    w = r6 * 50 / 100;
                    break;
                case 3:
                    w = r6 * 70 / 100;
                    break;
                default:
                    w = r6 * 100 / 100;
                    break;
            }
            a->mUnk_70a = w;
        }
    } else {
        a->mUnk_70c = 0;
        a->mUnk_70a = 0;
    }
    if (a->mUnk_5f0 != 0 && r7 < b) {
        s32 i = (a->mUnk_5f0 - 1) * 8;
        if (func_0206efd8((Unk020655e0C *) ((u8 *) a + 0x574 + i)) != 0) {
            Unk020346f0D *p = (Unk020346f0D *) ((u8 *) a + 0x574);
            Unk020346f0D *q = (Unk020346f0D *) ((u8 *) p + i);
            Vec3 v = *func_0206ebb0((Unk020655e0C *) q);
            Unk0206a318C o;
            func_0206e858((Unk0206b4acB *) q);
            Unk020655e0B *z = 0;
            *(Unk020655e0B **) ((u8 *) p + i) = z;
            if (z != 0) {
                *(s32 *) ((u8 *) a + i + 0x578) = z->mUnk_4c;
            } else {
                *(s32 *) ((u8 *) a + i + 0x578) = (s32) z;
            }
            func_020a5d28(data_020f4fb8, 0x201b);
            func_0203ff9c(&o, a, 0x129, &v, 0, 0, 0xffff);
        }
        a->mUnk_5f0--;
        if (a->mUnk_5f0 == 0) {
            if (a->vfunc_4() == 0x8c) {
                a->mUnk_6f0 = 1;
                func_0202cd68(a, 0x8d);
            }
        }
    }
}

s32 func_020444cc(UnkStruct_020346f0 *a) {
    if (a->mUnk_626 != 0 && a->mUnk_65d != 0) {
        return 0;
    }
    return a->mUnk_628;
}

int func_020444f4(UnkStruct_020346f0 *a) {
    return a->vfunc_4();
}

void func_02044504(UnkStruct_020346f0 *a, u32 b) {
    Vec3 v;
    func_020b1468(&v, 0, 0, 0);
    if ((b & 0x20) != 0 && a->mUnk_4a0 == 0) {
        if (a->mUnk_6f4 != 0) {
            func_020438b4(a, a->mUnk_5f4);
        } else {
            func_020438e0(a);
        }
    } else if ((b & 0x10) != 0) {
        a->mUnk_4a8 &= ~0x10;
    } else if ((b & 2) != 0) {
        func_0204307c(a);
    } else if ((b & 4) != 0) {
        func_020430cc(a);
    } else if ((b & 8) != 0) {
        func_02043124(a);
    } else if ((b & 0x100) != 0 && a->mUnk_4a0 == 0) {
        Vec3 *p = func_02044934();
        a->mUnk_688 = p->x;
        a->mUnk_68c = p->y;
        a->mUnk_690 = p->z;
        a->mUnk_653 = 1;
        a->mUnk_652 = 1;
        func_0203fd6c(a, 3);
    } else if ((b & 0x400) != 0) {
        a->mUnk_65d = 1;
        a->mUnk_8c |= 1;
        a->mUnk_520.mUnk_33 = 1;
        func_02041f44(a, 1);
    }
}

void func_0204462c(UnkStruct_020346f0 *a, s32 b, s32 c, Vec3 *d) {
    if (a->mUnk_623 != 0) {
        func_02016284((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + b * 0x1340), c, d);
    } else {
        func_02016298((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + b * 0x1340), c, d);
    }
}

static inline void func_02044678_inline(Vec3 *o) {
    if (data_020f44bc->mUnk_6f2c != 0) {
        *o = *(Vec3 *) ((u8 *) data_020f44bc->mUnk_6f2c + 0x19ec);
    } else {
        Vec3 u;
        u.z = 0;
        u.y = 0;
        u.x = 0;
        *o = u;
    }
}

// non-matching: size, frame: 0x5c bytes, not 0x78; the frame is 4 bytes, not 28; the 12-byte ldmia/stmia copies through
// the zero-filled local (word stores at +12..+20) are missing
s32 func_02044678(Vec3 *a, s32 b) {
    Vec3 v;
    func_02044678_inline(&v);
    s32 x = v.x;
    s32 z = v.z;
    if (a->x > x - b && a->x < x + b + 0x100 && a->z > z - b && a->z < z + b + 0xc0) {
        return 1;
    }
    return 0;
}
