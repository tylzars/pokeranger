#include "main/code_0204e954.h"
#include "main/code_02049e1c.h"
#include "main/code_02003260.h"
#include "main/code_02040018.h"
#include "main/code_0202d20c.h"
#include "main/code_02022808.h"
#include "main/code_02027124.h"
#include "main/code_02088c34.h"
#include "main/code_0209aaf8.h"
#include "main/code_02099b80.h"
#include "main/code_020b20b0.h"
#include "main/code_02019218.h"
#include "main/code_0201a3d8.h"
#include "main/code_020b20e8.h"
#include "main/code_02074ad4.h"
#include "main/code_02027124.h"
#include "main/code_020b20b0.h"
#include "registers.h"
#include "main/code_02006e80.h"
#include "main/code_0204efa8.h"
#include "main/code_02028da8.h"
#include "main/code_02097ef0.h"
#include "main/code_02097f74.h"
#include "main/code_0209a708.h"
#include "main/code_020147d4.h"
#include "main/code_0209abc0.h"

#pragma thumb off

Unk02003260A *func_0204e954(UnkStruct_02049e1c *a, s32 b, Vec3 *c, Unk02003260A *d) {
    Unk02040018S s;
    s.mUnk_00 = b;
    s.mUnk_04 = 3;
    s.mUnk_08 = 0;
    s.mUnk_0c = *c;
    s.mUnk_18 = 0x3244;
    s.mUnk_24 = 0;
    s.mUnk_26 = -1;
    s.mUnk_28 = a->mUnk_1af0;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    a->mUnk_1b2e = 1;
    if (d != 0) {
        if (d != 0) {
            d = func_0202d20c(d, &s, (Unk02040018E *) a);
        }
    } else {
        d = func_020038b0(data_020f1884);
        if (d != 0) {
            d = func_0202d20c(d, &s, (Unk02040018E *) a);
        }
    }
    a->mUnk_1b2e = 0;
    return d;
}

Unk020346f0C *UnkStruct_02049e1c::vfunc_10() {
    if (mUnk_1b2e != 0) {
        return (Unk020346f0C *) &mUnk_1b4c;
    }
    return (Unk020346f0C *) &mUnk_1924;
}

Unk02022808 *func_0204ea54() {
    Unk02022808 *p = (Unk02022808 *) func_020b2118(0xe3d0);
    if (p != 0) {
        p = func_02027860(p);
    }
    return p;
}

void func_0204ea7c(UnkStruct_02049e1c *a) {
    a->mUnk_1cb0 = -1;
    a->mUnk_1cb4 = 0;
}

void func_0204ea98(UnkStruct_02049e1c *a, s32 b, s32 c) {
    a->mUnk_2021 = 1;
    a->mUnk_2022 = 1;
    a->mUnk_2024 = b;
    a->mUnk_2028 = c;
    a->mUnk_202c = 0;
    a->mUnk_2030 = 0;
}

void func_0204eac0(UnkStruct_02049e1c *a, s32 b, s32 c) {
    a->mUnk_2021 = 1;
    a->mUnk_2022 = 0;
    a->mUnk_2024 = b;
    a->mUnk_2028 = c;
    a->mUnk_202c = 0;
    a->mUnk_2030 = 0;
}

void func_0204eae8(UnkStruct_02049e1c *a, s32 b, s32 c, s32 d, s32 e) {
    a->mUnk_2021 = 3;
    a->mUnk_2022 = 1;
    a->mUnk_2024 = b;
    a->mUnk_2028 = c;
    a->mUnk_202c = d;
    a->mUnk_2030 = e;
}

void func_0204eb14(UnkStruct_02049e1c *a, s32 b, s32 c, s32 d, s32 e) {
    a->mUnk_2021 = 3;
    a->mUnk_2022 = 0;
    a->mUnk_2024 = b;
    a->mUnk_2028 = c;
    a->mUnk_202c = d;
    a->mUnk_2030 = e;
}

int func_0204eb40(UnkStruct_02049e1c *a) {
    if (a->mUnk_2024 > 0) {
        return 1;
    }
    return func_0209ac08(3);
}

void func_0204eb6c(UnkStruct_02049e1c *a) {
    func_0209abe0(3);
    a->mUnk_2024 = 0;
    a->mUnk_2020 = 4;
}

void func_0204eb94(UnkStruct_02049e1c *a) {
    u8 b = a->mUnk_2020;
    if (b != 0) {
        a->mUnk_2020 = b - 1;
    } else if (a->mUnk_2024 > 0) {
        if (func_0209abc0(3) != 0) {
            data_020f474c->mUnk_18 = a->mUnk_202c;
            data_020f474c->mUnk_1c = a->mUnk_2030;
            if (a->mUnk_2021 == 3) {
                if (a->mUnk_2022 != 0) {
                    UnkStruct_0209a610 *r = func_0209ac38(3, a->mUnk_2024, a->mUnk_2028, 0, 0, 0);
                    r->mUnk_f4 = 0;
                    r->mUnk_f6 = 0;
                } else {
                    func_0209ac38(3, a->mUnk_2024, a->mUnk_2028, 0, 0, 0);
                }
            } else if (a->mUnk_2021 == 1) {
                if (a->mUnk_2022 != 0) {
                    UnkStruct_0209a610 *r = func_0209ac38(3, a->mUnk_2024, a->mUnk_2028, 0, 0, 0);
                    func_02099b80(r, 1, 0);
                    r->mUnk_f4 = 0;
                    r->mUnk_f6 = 0;
                } else {
                    func_02099b80(func_0209ac38(3, a->mUnk_2024, a->mUnk_2028, 0, 0, 0), 1, 0);
                }
            }
        }
        a->mUnk_2024 = 0;
    }
}

UnkStruct_02049e1c::~UnkStruct_02049e1c() {
    reg_G2_BG3CNT &= ~0x40;
    Unk02001af4 *t = &data_020f1878->mUnk_54;
    t->mUnk_01 = t->mUnk_00 = 0;
    Unk02001af4 *u = &data_020f1878->mUnk_1c;
    u->mUnk_01 = u->mUnk_00 = 0;
    Unk02022808 *p = mUnk_19e8;
    if (p != 0) {
        if (p != 0) {
            func_020277a4(p);
            func_020b20cc(p);
        }
    }
    UnkStruct_02028da8 *q = mUnk_1b48;
    if (q != 0) {
        if (q != 0) {
            q->~UnkStruct_02028da8();
            func_020b20cc(q);
        }
    }
    if (mUnk_1b0b != 0) {
        UnkStruct_020346f0 *r = vfunc_10()->mUnk_00;
        while (r != 0) {
            func_0201a3d8(data_020f18b0, 0x11000006, r->mUnk_71c);
            r = r->mUnk_490;
        }
    }
    ((Unk020519ccK *) &mUnk_1b4c)->~Unk020519ccK();
    ((UnkStruct_020b7ac8 *) mUnk_1b38)->UnkStruct_020b7ac8::~UnkStruct_020b7ac8();
}
