#include "main/code_02092d04.h"
#include "main/code_02091280.h"
#include "main/code_020058f0.h"
#include "main/code_02090c04.h"
#include "main/code_02090a4c.h"
#include "main/code_02006fb8.h"
#include "main/code_02006fc8.h"
#include "main/code_02005450.h"
#include "main/code_020054e0.h"
#include "main/code_020b7ac8.h"
#include "main/code_02006e80.h"
#include "main/code_020075cc.h"
#include "main/code_02046d9c.h"
#include "main/code_0209215c.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b132c.h"
#include "main/code_020935ec.h"
#include "main/code_020951d8.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02044bd4.h"
#include "main/code_02095a88.h"
#include "main/code_02090c28.h"
#include "main/code_020701e4.h"
#include "main/code_02007bc4.h"
#include "main/code_0205a898.h"
#include "main/code_02095958.h"

#pragma thumb off

extern u8 data_020eba9c[];
extern u8 data_020ebc40[];
extern u8 data_020ebc58[];
extern u8 data_020ebc80[];
extern u8 data_020e71a0[];
extern u8 data_020de4b0[];
extern u8 data_020ebca0[];

// non-matching: size, frame: the object pointer is in r6 where r8 is; the call at +0x58 is preceded by cmp/beq and mov
// r1, #0; 20 bytes larger
Unk02040018G *func_02094888(Unk02003260A *a, Unk02040018R *b, Unk02040018E *c) {
    Unk02092d04 *x = (Unk02092d04 *) a;
    func_020058f0(a, (s32) c);
    *(const void **) x = data_020eba9c;
    x->mUnk_08 = data_020ebc40;
    x->mUnk_2b8 = data_020ebc58;
    *(const void **) &x->mUnk_344 = data_020ebc80;
    x->mUnk_480 = 0;
    x->mUnk_484 = 0;
    x->mUnk_488 = 0;
    func_02090c04(&x->mUnk_49c, 0);
    new ((void *) &x->mUnk_4d0) UnkStruct_020b7ac8();
    x->mUnk_4d0 = data_020e71a0;
    x->mUnk_4e0 = 0;
    x->mUnk_4e4 = 0;
    x->mUnk_4e8 = 0;
    x->mUnk_4ec = 0x7f;
    x->mUnk_4f1 = 0;
    x->mUnk_4f2 = 0;
    x->mUnk_4f3 = 0;
    x->mUnk_4f4 = 0;
    x->mUnk_4f8 = 0;
    x->mUnk_500 = 0;
    x->mUnk_504 = 0;
    x->mUnk_508 = 0;
    x->mUnk_50c = 1;
    x->mUnk_518 = 0;
    x->mUnk_51c = 0;
    for (Unk02092d04C *p = x->mUnk_520.mUnk_24; p != &x->mUnk_520.mUnk_24[3]; p++) {
        p->mUnk_00 = 0;
        p->mUnk_04 = 0;
    }
    func_020075fc(&x->mUnk_520.mUnk_54);
    func_020075fc(&x->mUnk_520.mUnk_68);
    func_0209587c(&x->mUnk_520);
    x->mUnk_5b8 = 0;
    x->mUnk_5bc = 0;
    x->mUnk_5c0 = 0;
    x->mUnk_5d0 = 0;
    x->mUnk_644 = 0;
    x->mUnk_69c = 0;
    x->mUnk_48c = b->mUnk_00;
    x->mUnk_514 = b->mUnk_10;
    x->mUnk_516 = b->mUnk_12;
    for (int i = 0; i < 3; i++) {
        x->mUnk_5c4[i] = i;
    }
    if (c != 0) {
        x->mUnk_488 = (Unk02092d04 *) c->mUnk_19a0;
        if (x->mUnk_488 != 0) {
            x->mUnk_488->mUnk_484 = x;
        }
        x->mUnk_484 = 0;
        x->mUnk_480 = (Unk02092d04 **) &c->mUnk_19a0;
        c->mUnk_19a0 = (UnkStruct_020346f0 *) x;
    }
    x->mUnk_510 = (Unk02092d04K *) func_02095a88((Unk02095a88 *) data_020f4738, x->mUnk_514, x->mUnk_516);
    if (x->mUnk_510 != 0) {
        if (x->mUnk_48c != x->mUnk_510->mUnk_00) {
            x->mUnk_48c = x->mUnk_510->mUnk_00;
        }
    } else {
        x->mUnk_510 = (Unk02092d04K *) func_02095a44((Unk02095a88 *) data_020f4738, x->mUnk_514, x->mUnk_516);
        if (x->mUnk_510 != 0) {
            x->mUnk_510->mUnk_00 = x->mUnk_48c;
            x->mUnk_510->mUnk_04 = 0;
        }
    }
    x->mUnk_494 = ((Unk02092d04N *) data_020f4734->mUnk_08)[x->mUnk_48c].mUnk_00;
    if (x->mUnk_494 != 0 && x->mUnk_494->mUnk_00 != 0) {
        x->mUnk_490 = &data_020f4734->mUnk_04[x->mUnk_494->mUnk_00];
    } else {
        x->mUnk_490 = 0;
    }
    if (x->mUnk_490 != 0 && x->mUnk_490->mUnk_10 != 0) {
        x->mUnk_498 = (Unk02092d04J *) x->mUnk_490->mUnk_10;
    } else if (x->mUnk_494 != 0) {
        x->mUnk_498 = x->mUnk_494->mUnk_08;
    } else {
        x->mUnk_498 = 0;
    }
    if (x->mUnk_498 != 0 && x->mUnk_498->mUnk_1e != 0) {
        *(u32 *) func_02006fb8((Unk02006fb8 *) &x->mUnk_08) |= 0x20;
    }
    Unk02092d04I *i2 = ((Unk02092d04N *) data_020f4734->mUnk_08)[x->mUnk_48c].mUnk_00;
    const void *d;
    if (i2 == 0) {
        d = 0;
    } else {
        Unk02092d04J *j = (Unk02092d04J *) data_020f4734->mUnk_04[i2->mUnk_00].mUnk_10;
        d = j != 0 ? j->mUnk_00 : 0;
        if (d == 0) {
            j = i2->mUnk_08;
            d = j != 0 ? j->mUnk_00 : 0;
        }
    }
    if (d != 0) {
        if (func_020054e0((Unk0206450cB *) &x->mUnk_45c, d, (Unk020054e0B *) data_020de4b0, 19, x->vfunc_50()) == 0) {
            func_020054e0((Unk0206450cB *) &x->mUnk_45c, data_020ebca0, (Unk020054e0B *) data_020de4b0, 19,
                          x->vfunc_50());
        }
        func_02005450((Unk02005450 *) &x->mUnk_08, x->vfunc_50(), 19, 1);
    } else {
        for (int i = 0; i < 19; i++) {
            x->mUnk_650[i] = 0;
        }
    }
    func_02006fc8((Unk02006fc8 *) &x->mUnk_08, 0x7fff);
    if (x->mUnk_498 != 0) {
        if (x->mUnk_498->mUnk_0c != 31) {
            x->mUnk_41f = x->mUnk_498->mUnk_0c;
        }
    }
    if (x->mUnk_490 != 0) {
        x->mUnk_8f = x->mUnk_490->mUnk_14;
    } else if (x->mUnk_494 != 0) {
        x->mUnk_8f = x->mUnk_494->mUnk_0c;
    } else {
        x->mUnk_8f = 0;
    }
    if (x->mUnk_498 != 0) {
        if (x->mUnk_498->mUnk_1d != 0) {
            x->mUnk_8c = x->mUnk_8c & ~4;
        }
    }
    s32 k;
    if (x->mUnk_498 != 0 && x->mUnk_498->mUnk_04 != 100) {
        k = (x->mUnk_498->mUnk_04 << 12) / 100;
    } else {
        k = 0x1000;
    }
    Vec3 v;
    func_020b1468(&v, k << 4, k << 4, 0x1000);
    x->mUnk_78.x = v.x;
    x->mUnk_78.y = v.y;
    x->mUnk_78.z = v.z;
    Vec3 w = *(Vec3 *) &b->mUnk_04;
    x->vfunc_74(&w);
    x->mUnk_390.x = w.x;
    x->mUnk_390.y = w.y;
    x->mUnk_390.z = w.z;
    if (x->mUnk_498 != 0) {
        if (x->mUnk_498->mUnk_06 != 0) {
            x->mUnk_88 = -((x->mUnk_498->mUnk_06 << 16) / 360);
        }
    }
    x->vfunc_77(0x3244);
    x->mUnk_3dc = 0x6488;
    func_02094104(x);
    x->mUnk_418 = x->mUnk_418 | 0x10;
    x->mUnk_2bf = x->mUnk_2bf & ~1;
    x->mUnk_4f1 = 0;
    if (x->mUnk_494 != 0 && x->mUnk_494->mUnk_21 != 0) {
        x->mUnk_3e4 = 0x1000;
        x->mUnk_3e8 = x->mUnk_494->mUnk_21 << 9;
        if (x->mUnk_494->mUnk_22 != 0) {
            x->mUnk_2bd = 1;
            x->mUnk_2bf = x->mUnk_2bf | 1;
        }
        u32 *p = x->mUnk_494->mUnk_1c;
        if (p != 0) {
            for (; *p != 0; p++) {
                x->mUnk_508 = x->mUnk_508 | *p;
            }
            if (x->mUnk_508 != 0) {
                x->mUnk_4f1 = 1;
            }
        }
    }
    if (x->mUnk_494 != 0 && x->mUnk_494->mUnk_1b != 0) {
        x->mUnk_518 = func_020b2bd4(&data_020f44bc->mUnk_04, 300) + 300;
    }
    if (x->mUnk_494 != 0) {
        if (x->mUnk_494->mUnk_00 == 0 && x->mUnk_494->mUnk_10 != 0) {
            func_02091548(x, 0, x->mUnk_494->mUnk_10);
        } else if (x->mUnk_490 != 0 && x->mUnk_490->mUnk_18 != 0) {
            func_02091548(x, 0, x->mUnk_490->mUnk_18);
        }
    }
    x->mUnk_404 = 0;
    if (x->mUnk_490 != 0) {
        func_02091574(x, x->mUnk_490->mUnk_16);
    } else if (x->mUnk_494 != 0) {
        func_02091574(x, x->mUnk_494->mUnk_0e);
    }
    x->mUnk_344.vfunc_2(x);
    x->mUnk_358 = 4;
    if (x->mUnk_498 != 0) {
        switch (x->mUnk_498->mUnk_13) {
            case 0:
            default:
                func_02046d9c((Unk02045a44B *) &x->mUnk_344, 0);
                x->mUnk_350 = x->mUnk_350 & ~2;
                break;
            case 1:
                func_02046d9c((Unk02045a44B *) &x->mUnk_344, 1);
                x->mUnk_350 = x->mUnk_350 | 2;
                x->mUnk_354 = 0;
                *(s32 *) &x->mUnk_368 = x->mUnk_498->mUnk_16 >> 1;
                break;
            case 2:
                func_02046d9c((Unk02045a44B *) &x->mUnk_344, 1);
                x->mUnk_350 = x->mUnk_350 | 2;
                x->mUnk_354 = 1;
                x->mUnk_368 = x->mUnk_498->mUnk_16 >> 1;
                x->mUnk_36a = x->mUnk_498->mUnk_17 >> 1;
                break;
        }
    } else {
        func_02046d9c((Unk02045a44B *) &x->mUnk_344, 0);
        x->mUnk_350 = x->mUnk_350 & ~2;
    }
    func_0209215c((Unk0209215c *) x);
    if (x->mUnk_498 != 0 && x->mUnk_498->mUnk_0e == 1) {
        func_02090a4c(&x->mUnk_49c, (s32) (((s64) ((x->mUnk_498->mUnk_0f << 9) / 2) * k + 0x800) >> 12));
        x->mUnk_49c.mUnk_33 = 0;
    } else {
        x->mUnk_49c.mUnk_33 = 1;
    }
    func_02091280(x);
    return (Unk02040018G *) x;
}
