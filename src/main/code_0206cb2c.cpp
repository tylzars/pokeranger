#include "main/code_0206cb2c.h"
#include "main/code_02003260.h"
#include "main/code_02048acc.h"
#include "main/code_0206e6c0.h"
#include "main/code_0206e29c.h"
#include "main/code_0206fa4c.h"
#include "main/code_020020d4.h"
#include "main/code_020346f0.h"
#include "main/code_020b2bb8.h"
#include "main/code_0206a390.h"
#include "main/code_020669d0.h"
#include "main/code_02065244.h"
#include "main/code_0206d444.h"
#include "main/code_0206c2fc.h"
#include "fixed_vector_math.h"

#pragma thumb off

s32 func_0206cb2c(Unk020655e0B *a) {
    if (data_020f44bc == 0) {
        return 1;
    }
    if (a->mUnk_33b_6 != 0) {
        return 1;
    }
    Unk0204fe90 *r = (Unk0204fe90 *) data_020f44bc->mUnk_6f30;
    if (func_0206e6c0(r, ((UnkStruct_0206cb2c *) a)->func_v2()) != 0) {
        return 1;
    }
    a->mUnk_33b_5 = 1;
    return 0;
}

void func_0206cba4(Unk020655e0B *a) {
    s32 r;
    ((UnkStruct_0206cb2c *) a)->func_v2();
    r = 0;
    if (a->mUnk_358 != 0) {
        a->mUnk_332 = a->mUnk_358->mUnk_15 | (a->mUnk_358->mUnk_16 << 5) | (a->mUnk_358->mUnk_17 << 10);
        if (func_0206f1c8(a->mUnk_358) == 0) {
            a->mUnk_358 = 0;
        }
    }
    s32 t = func_020020d4(&a->mUnk_2a0, (void *) a->mUnk_30);
    if (t != 0) {
        if (a->mUnk_338_4 == 1) {
            a->mUnk_2a0.mUnk_0f |= 1;
        }
    }
    if (func_0206d374(a, t) != 0) {
        r = 1;
    } else if (a->mUnk_339_3 != 0) {
        r = 1;
    } else if (a->mUnk_33b_5 == 1) {
        a->mUnk_330 = 0xffff;
        a->mUnk_2fe = 0;
        a->mUnk_300 = 0;
        r = 1;
    }
    if (r == 0) {
        func_0206d30c(a);
        func_0206d140(a);
        func_0206cf8c(a);
        func_0206ceb0(a);
        func_0206ccd0(a);
    } else {
        func_0206cd50(a);
    }
}

void func_0206ccd0(Unk020655e0B *a) {
    Unk0206e45c *p;
    if (a->mUnk_302 != 0 && a->mUnk_33a_6 != 0) {
        p = func_0206e45c(a);
        if (p != 0) {
            Vec3 v = p->mUnk_00;
            v.x += a->mUnk_2a0.mUnk_0c >> 8;
            v.z += a->mUnk_2a0.mUnk_0c >> 8;
            p->mUnk_00.x = v.x;
            p->mUnk_00.y = v.y;
            p->mUnk_00.z = v.z;
        }
    }
}

void func_0206cd50(Unk020655e0B *a) {
    func_0206e29c(a);
    if (a->mUnk_330 != 0xffff) {
        func_0206fa4c((Unk0206fa4c *) data_020f4720, a->mUnk_330);
    }
    if (a->mUnk_2fe != 0) {
        func_0206cdc0(a, a->mUnk_2fe, 0);
    }
    if (a->mUnk_300 != 0) {
        func_0206cdc0(a, a->mUnk_300, a->mUnk_302);
    }
}

void func_0206cdc0(Unk020655e0B *a, u32 b, u16 c) {
    Unk0206a318B *p;
    UnkStruct_020346f0 *r;
    Vec3 v = *((UnkStruct_0206cb2c *) a)->func_v2();
    Vec3 w;
    func_0206e5b0(&w, a->mUnk_2f6_0);
    r = (UnkStruct_020346f0 *) (func_02007818(&a->mUnk_34c) != 0 ? a->mUnk_34c : 0);
    p = func_0206a390(a->mUnk_364, b, r, &v, &w, 0, 0xffff, c, 0, 6);
    if (p != 0) {
        if (a->mUnk_33b_4 == 1) {
            p->mUnk_34 = a->mUnk_2e8;
            p->mUnk_36 = a->mUnk_2ea;
            p->mUnk_38 = a->mUnk_2ec;
        }
        if (a->mUnk_33b_6 == 1) {
            p->mUnk_3e_7 = 1;
        }
    }
}

void func_0206ceb0(Unk020655e0B *a) {
    UnkStruct_020346f0 *r;
    if (a->mUnk_2fc != 0) {
        if (func_020b2bd4(a->mUnk_364->mUnk_20, 6) == 0) {
            Vec3 v = *((UnkStruct_0206cb2c *) a)->func_v2();
            v.x += func_020b2bb8(a->mUnk_364->mUnk_20, 0x1000);
            v.z += func_020b2bb8(a->mUnk_364->mUnk_20, 0x1000);
            r = (UnkStruct_020346f0 *) (func_02007818(&a->mUnk_34c) != 0 ? a->mUnk_34c : 0);
            func_0206a390(a->mUnk_364, a->mUnk_2fc, r, &v, 0, 0, 0x14, 0, 0, 6);
        }
    }
}

void func_0206cf8c(Unk020655e0B *a) {
    if (a->mUnk_2f0_5 != 0) {
        a->mUnk_2f0_5--;
    } else if (a->mUnk_2f2_5 != 0) {
        a->mUnk_2f0_0 =
            (u8) (FX_DivS32((a->mUnk_2f2_5 - 1) * (a->mUnk_2f0_0 - a->mUnk_2f2_0), a->mUnk_2f2_5) + a->mUnk_2f2_0);
        a->mUnk_2f2_5--;
        if (a->mUnk_2f2_5 == 0) {
            a->mUnk_2f0_0 = a->mUnk_2f2_0;
        }
        if (a->mUnk_302 != 0) {
            if (a->mUnk_2f0_0 <= 10) {
                if (a->mUnk_364->mUnk_00 != 0) {
                    func_020652c0(a->mUnk_364->mUnk_00, a->mUnk_304, 0);
                }
            } else if (a->mUnk_33b_3 == 0) {
                if (a->mUnk_364->mUnk_00 != 0) {
                    func_020652c0(a->mUnk_364->mUnk_00, a->mUnk_304, 1);
                }
            }
        }
    }
    if (a->mUnk_2f4_0 > a->mUnk_2f0_0) {
        func_020669d0((UnkStruct_02066b4c *) a, a->mUnk_2f0_0);
    } else {
        func_020669d0((UnkStruct_02066b4c *) a, a->mUnk_2f4_0);
    }
}

void func_0206d140(Unk020655e0B *a) {
    switch (a->mUnk_33a_0) {
        case 0:
            break;
        case 1:
            if (a->mUnk_2f4_5 != 0) {
                a->mUnk_2cc = a->mUnk_2cc - FX_DivS32(a->mUnk_2cc - a->mUnk_2e4, a->mUnk_2f4_5);
                a->mUnk_2d0 = a->mUnk_2cc;
                a->mUnk_2f4_5--;
                if (a->mUnk_2f4_5 == 0) {
                    a->mUnk_2cc = a->mUnk_2e4;
                    a->mUnk_2d0 = a->mUnk_2e4;
                }
                func_0206d444(a);
            }
            break;
        case 2:
            if (a->mUnk_2f4_5 != 0) {
                a->mUnk_2d0 = a->mUnk_2d0 - FX_DivS32(a->mUnk_2d0 - a->mUnk_2e4, a->mUnk_2f4_5);
                a->mUnk_2f4_5--;
                if (a->mUnk_2f4_5 == 0) {
                    a->mUnk_2d0 = a->mUnk_2e4;
                }
                func_0206d444(a);
            }
            break;
        case 3:
            if (a->mUnk_2f4_5 != 0) {
                a->mUnk_2cc = a->mUnk_2cc - FX_DivS32(a->mUnk_2cc - a->mUnk_2e4, a->mUnk_2f4_5);
                a->mUnk_2f4_5--;
                if (a->mUnk_2f4_5 == 0) {
                    a->mUnk_2cc = a->mUnk_2e4;
                }
                func_0206d444(a);
            }
            break;
    }
}

void func_0206d30c(Unk020655e0B *a) {
    switch (a->mUnk_33b_0) {
        case 0:
            break;
        case 1:
            a->mUnk_2bc = a->mUnk_2bc - a->mUnk_2ee;
            a->mUnk_80 = a->mUnk_2bc;
            break;
        case 2:
            a->mUnk_2bc = a->mUnk_2bc + a->mUnk_2ee;
            a->mUnk_80 = a->mUnk_2bc;
            break;
        case 3:
            break;
    }
}

s32 func_0206d374(Unk020655e0B *a, s32 b) {
    s32 r = 0;
    switch (a->mUnk_33a_3) {
        case 0:
            if (a->mUnk_2b8 != 0) {
                a->mUnk_2b8 = a->mUnk_2b8 - 1;
                if (a->mUnk_2b8 == 0) {
                    r = 1;
                }
            }
            break;
        case 1:
            if (b != 0) {
                if (a->mUnk_2b8 != 0) {
                    a->mUnk_2b8 = a->mUnk_2b8 - 1;
                    if (a->mUnk_2b8 == 0) {
                        r = 1;
                    }
                }
            }
            break;
        case 2:
            if (a->mUnk_33a_0 != 0) {
                if (a->mUnk_2f4_5 == 0) {
                    r = 1;
                }
            }
            break;
        case 3:
            if (a->mUnk_2f0_0 == a->mUnk_2f2_0) {
                r = 1;
            }
            break;
    }
    return r;
}
