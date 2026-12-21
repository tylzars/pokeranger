#include "main/code_0209442c.h"
#include "main/code_020942a0.h"
#include "main/code_02044fa8.h"
#include "main/code_02044ac8.h"
#include "main/code_020456cc.h"
#include "main/code_0204fe90.h"
#include "main/code_02006dbc.h"
#include "main/code_02090d04.h"
#include "main/code_02091280.h"
#include "main/code_0200568c.h"
#include "main/code_0209b244.h"
#include "main/code_02095958.h"
#include "main/code_020951d8.h"
#include "main/code_02040018.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_0200a0d8.h"
#include "main/code_0205a898.h"

#pragma thumb off

extern u8 data_020eba9c[];
extern u8 data_020ebc40[];
extern u8 data_020ebc58[];
extern u8 data_020ebc80[];

void func_0209442c(Unk02092d04 *a, Vec3 *b) {
    if (func_020942a0(a)) {
        func_02044fa8(a->mUnk_4f8, b);
    } else {
        a->vfunc_74(b);
    }
}

Vec3 *func_02094474(Unk02092d04 *a) {
    if (func_020942a0(a) == 0) {
        return &a->mUnk_384;
    }
    return func_02044bd4(a->mUnk_4f8);
}

s32 func_02094498(Unk02092d04 *a, Vec3 *b, s32 c) {
    if (a->mUnk_2f8 != 0) {
        if (a->mUnk_498 != 0) {
            Vec3 v = *b;
            v.x += a->mUnk_498->mUnk_1b << 9;
            v.z -= a->mUnk_498->mUnk_1c << 9;
            return func_0204fe90((Unk0204fe90 *) a->mUnk_2f8, &v, a->mUnk_498->mUnk_19, a->mUnk_498->mUnk_1a);
        }
        return ((UnkStruct_0200568c *) a)->UnkStruct_0200568c::func_020043f4(b, 0x9470);
    }
    return 1;
}

Unk02092d04 *func_02094528(Unk02092d04 *a) {
    Unk02092d04 **r4;
    s32 r;
    *(const void **) a = data_020eba9c;
    a->mUnk_08 = data_020ebc40;
    a->mUnk_2b8 = data_020ebc58;
    *(const void **) &a->mUnk_344 = data_020ebc80;
    Unk02092d04K *k = a->mUnk_510;
    r4 = a->mUnk_480;
    if (k != 0 && k->mUnk_04 == 0) {
        s32 t = k->mUnk_00;
        if (t == a->vfunc_4() && a->mUnk_510->mUnk_08 == -1) {
            func_02095a20((Unk02095a88 *) data_020f4738, a->mUnk_510);
        }
    }
    if (a->mUnk_5c0 != 0) {
        func_02006dbc(data_020f1888, (Unk02006dbc *) a->mUnk_5c0);
    }
    Unk02044bd4 *p = a->mUnk_4f8;
    if (p != 0) {
        if (p != 0) {
            func_020456cc(p);
            func_02044ac8(p);
        }
    }
    for (s32 i = 0; i < 3; i++) {
        if (a->mUnk_5c4[i] != 0) {
            func_02006dbc(data_020f1888, (Unk02006dbc *) a->mUnk_5c4[i]);
        }
    }
    r = func_02091160(a);
    if (r4 != 0) {
        if (a->mUnk_484 != 0) {
            a->mUnk_484->mUnk_488 = a->mUnk_488;
        }
        if (a->mUnk_488 != 0) {
            a->mUnk_488->mUnk_484 = a->mUnk_484;
        }
        if (*a->mUnk_480 == a) {
            *a->mUnk_480 = a->mUnk_488;
        }
        a->mUnk_480 = 0;
    }
    if (r != 0 && r4 != 0) {
        for (Unk02092d04 *q = *r4; q != 0; q = q->mUnk_488) {
            func_02091280(q);
        }
    }
    func_0209587c(&a->mUnk_520);
    ((UnkStruct_020e71a0 *) &a->mUnk_4d0)->UnkStruct_020e71a0::~UnkStruct_020e71a0();
    func_0200568c((Unk02003260A *) a);
    return a;
}

Unk02092d04 *func_020946d8(Unk02092d04 *a) {
    Unk02092d04 **r4;
    s32 r;
    *(const void **) a = data_020eba9c;
    a->mUnk_08 = data_020ebc40;
    a->mUnk_2b8 = data_020ebc58;
    *(const void **) &a->mUnk_344 = data_020ebc80;
    Unk02092d04K *k = a->mUnk_510;
    r4 = a->mUnk_480;
    if (k != 0 && k->mUnk_04 == 0) {
        s32 t = k->mUnk_00;
        if (t == a->vfunc_4() && a->mUnk_510->mUnk_08 == -1) {
            func_02095a20((Unk02095a88 *) data_020f4738, a->mUnk_510);
        }
    }
    if (a->mUnk_5c0 != 0) {
        func_02006dbc(data_020f1888, (Unk02006dbc *) a->mUnk_5c0);
    }
    Unk02044bd4 *p = a->mUnk_4f8;
    if (p != 0) {
        if (p != 0) {
            func_020456cc(p);
            func_02044ac8(p);
        }
    }
    for (s32 i = 0; i < 3; i++) {
        if (a->mUnk_5c4[i] != 0) {
            func_02006dbc(data_020f1888, (Unk02006dbc *) a->mUnk_5c4[i]);
        }
    }
    r = func_02091160(a);
    if (r4 != 0) {
        if (a->mUnk_484 != 0) {
            a->mUnk_484->mUnk_488 = a->mUnk_488;
        }
        if (a->mUnk_488 != 0) {
            a->mUnk_488->mUnk_484 = a->mUnk_484;
        }
        if (*a->mUnk_480 == a) {
            *a->mUnk_480 = a->mUnk_488;
        }
        a->mUnk_480 = 0;
    }
    if (r != 0 && r4 != 0) {
        for (Unk02092d04 *q = *r4; q != 0; q = q->mUnk_488) {
            func_02091280(q);
        }
    }
    func_0209587c(&a->mUnk_520);
    ((UnkStruct_020e71a0 *) &a->mUnk_4d0)->UnkStruct_020e71a0::~UnkStruct_020e71a0();
    func_0200568c((Unk02003260A *) a);
    return a;
}
