#include "main/code_0203ce74.h"
#include "main/code_02015cb4.h"
#include "main/code_02007010.h"
#include "main/code_0203f27c.h"
#include "main/code_02005008.h"
#include "main/code_02004f14.h"
#include "main/code_02003260.h"
#include "main/code_02040018.h"
#include "main/code_0205f51c.h"
#include "main/code_0203c000.h"
#include "main/code_0203f000.h"
#include "main/code_02041ce8.h"
#include "main/code_02041724.h"
#include "main/code_02041584.h"
#include "main/code_0203fd6c.h"
#include "main/code_020414fc.h"
#include "main/code_02042b98.h"
#include "main/code_02042000.h"
#include "main/code_02042d84.h"
#include "main/code_0204487c.h"
#include "main/code_02044934.h"
#include "main/code_02044000.h"
#include "main/code_0206bd20.h"
#include "fixed_vector_math.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"

#pragma thumb on

int func_0203ce74(UnkStruct_020346f0 *a) {
    s32 f;
    if (func_020043d8(a) == 0) {
        int b = a->vfunc_13();
        s32 c = a->vfunc_99();
        if (func_02016144(&data_020f18ac->mUnk_60dc[b], c) != 0) {
            Vec3 d = func_020160c0(&data_020f18ac->mUnk_60dc[b], c);
            s32 e = a->mUnk_4b8->mUnk_08;
            s32 g = e / 2;
            f = 0;
            f = (s32) (f + e);
            f += g;
            if (func_02044678(&d, f) == 0) {
                a->vfunc_74(&d);
                func_0200702c((Unk02007010 *) (&a->mUnk_08), &d);
                func_02016048(&data_020f18ac->mUnk_60dc[b], c);
                return 1;
            }
        }
    }
    return 0;
}

// non-matching: frame, regs, order: sub sp at +0x2 and +0x272: #28 vs #36; the lsls at +0x17a and +0x194: r1 then ldr
// r0, [pc] vs lsls r0, str to [sp, #28] and [sp, #32]; the loads at +0x21a and +0x222: movs r1, #0 and ldr r0, [sp,
// #16] and [sp, #20] vs ldr r1, [pc] and ldr r0, [sp, #28] and [sp, #32]; the lsls and lsrs at +0x24e vs lsls #1; adds
// r1, r0, #1 at +0x268 vs adds r0, r0, #1 and an extra ldr r1, [sp, #12]
void func_0203cf30(UnkStruct_020346f0 *a) {
    s32 b = a->vfunc_13();
    s32 c = a->vfunc_99();
    Vec3 *d = &a->mUnk_694;
    s32 e = func_020448bc(b);
    s32 f;
    s32 g;
    s32 i;
    if (e < 3 || func_02044920() < 45 ||
        ((a->mUnk_2f8->mUnk_1a68 != 0) ? ((a->mUnk_2f8->mUnk_1a68->mUnk_15 != 0) ? (1) : (0)) : (0)) != 0) {
        a->mUnk_662 = 1;
        a->mUnk_663 = 0;
        a->mUnk_664 = 0;
        func_0204462c(a, b, c, d);
        return;
    }
    if (func_020161f4(&data_020f18ac->mUnk_60dc[b], c) == 0) {
        return;
    }
    if (func_02016144(&data_020f18ac->mUnk_60dc[b], c) != 0) {
        return;
    }
    a->mUnk_662 = 0;
    if (a->mUnk_663 != 0) {
        return;
    }
    a->mUnk_663 = 1;
    *d = *func_02044934();
    if (e == 3) {
        switch (c) {
            case 1:
                f = 0x1922;
                break;

            case 2:
                f = 0x4b66;
                break;
        }

    } else {
        f = func_0204487c(0x6488 / (e - 1) * (c - 1));
    }
    if (f >= 0) {
        g = data_020df688[(((f << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        g = -data_020df688[(((-f << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    d->x += g * 0x1400 >> 12;
    d->z += data_020df688[(((((f < 0) ? (-f) : (f)) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0x1400 >> 12;
    s32 h = 0;
    s16 *p = &data_020df688[(((f << 16) / 0x6488 & 0xffff) >> 4) * 2];
    s16 *q = &data_020df688[(((-f << 16) / 0x6488 & 0xffff) >> 4) * 2];
    if (h < e) {
        do {
            g = (f >= 0) ? (*p) : (-(*q));
            d->x += g * 0xa00 >> 12;
            d->z += data_020df688[(((((f < 0) ? (-f) : (f)) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0xa00 >> 12;
            if (func_02040e78(a, d) != 0) {
                if (h <= 2) {
                    a->mUnk_662 = 1;
                    func_0204462c(a, b, c, d);
                    return;
                }
                i = ((f << 16) / 0x6488 & 0xffff) >> 4;
                g = (f >= 0) ? (data_020df688[i * 2]) : (-(*q));
                d->x -= g * 0xa00 >> 12;
                d->z -=
                    data_020df688[(u16) (((((f < 0) ? (-f) : (f)) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0xa00 >>
                    12;
                return;
            }
            h++;
        } while (h < e);
    }
}

int func_0203d1ec(UnkStruct_020346f0 *a) {
    a->mUnk_620++;
    if (a->mUnk_61c != 0) {
        a->mUnk_61c--;
    }
    if (a->mUnk_67e != 0) {
        a->mUnk_67e--;
        u32 b = a->mUnk_67e;
        if (b == 0) {
            if (*(s32 *) &a->mUnk_4a8 & 8) {
                a->mUnk_4a8 &= ~8;
                func_02005008((Unk02003260A *) a, 0);
            }
            if (*(s32 *) &a->mUnk_4a8 & 2) {
                a->mUnk_4a8 &= ~2;
            }
            if (*(s32 *) &a->mUnk_4a8 & 4) {
                a->mUnk_4a8 &= ~4;
                func_02004f14((Unk02003260A *) a, 0);
            }
            if (*(s32 *) &a->mUnk_4a8 & 0x800) {
                a->mUnk_4a8 &= 0xfffff7ff;
            }
        } else {
            if ((a->mUnk_4a8 & 2) && (b & 31) == 0) {
                func_02041ce8(a);
            }
            if (*(s32 *) &a->mUnk_4a8 & 4) {
                if ((s32) a->mUnk_682 < 10) {
                    if ((s32) * (const u16 *) &a->mUnk_682 < 10) {
                        a->mUnk_682 = 10;
                    }
                }
            }
        }
    }
    if (a->mUnk_6f0 != 0) {
        a->mUnk_6f0--;
        if (a->mUnk_6f0 == 0) {
            a->mUnk_6f3 = 1;
        }
    }
    if (a->mUnk_674 != 0) {
        a->mUnk_674--;
    }
    a->mUnk_734[a->mUnk_730] = *a->vfunc_76();
    a->mUnk_730++;
    if (a->mUnk_730 >= 41) {
        a->mUnk_730 = 0;
    }
    if (a->mUnk_6f5 == 0 && func_0203cc28(a) == 0) {
        a->mUnk_6f5 = 1;
    }
    if (a->mUnk_4a0 == 2) {
        if (a->mUnk_2f8->vfunc_42() != 0) {
            if (a->mUnk_686 != 0) {
                a->mUnk_686--;
            }
        }
        if (a->mUnk_686 < 0x258 && func_02042b98(a) != 0) {
            switch (a->mUnk_618) {
                case 44:
                case 45:
                case 54:
                case 92:
                    break;
                default:
                    if ((a->mUnk_620 & 31) == 0) {
                        if (data_020f18c8->vfunc_24(0) == 0) {
                            func_02042568(a);
                        }
                    }
                    break;
            }
        }
        if (a->mUnk_632 != 0) {
            if (a->mUnk_630 != 0) {
                a->mUnk_630--;
            }
        }
        if (a->mUnk_63d != 0) {
            if (a->mUnk_63a < 0x270f) {
                a->mUnk_63a++;
            }
        } else {
            a->mUnk_63a = 0;
        }
        func_0203cd98(a);
        if (a->mUnk_636 == 0) {
            if (a->mUnk_639 != 0) {
                func_0203fbd8(a);
            } else if (a->mUnk_640 == 1) {
                func_0203fb9c(a);
            }
        }
        if (a->mUnk_676 != 0) {
            a->mUnk_676--;
        }
        if (a->mUnk_677 != 0) {
            a->mUnk_677--;
        }
        if (a->mUnk_67c != 0) {
            a->mUnk_67c--;
        }
    } else if (a->mUnk_4a0 == 1) {
        func_0203cf30(a);
        if (a->mUnk_66e == 0 && func_0203ce74(a) != 0) {
            return 1;
        }
    }
    if (a->mUnk_67a != 0) {
        a->mUnk_67a--;
    }
    return 0;
}

int func_0203d4f4(UnkStruct_020346f0 *a) {
    switch (a->mUnk_618) {
        case 15:
        case 16:
        case 17:
        case 32:
        case 75:
            return 1;
    }
    if (a->mUnk_4a4 == 26) {
        func_02041724(a, 5);
        func_0203fd6c(a, 2);
    } else {
        func_02041584(a);
        func_0203fd6c(a, 2);
    }
    a->mUnk_6bc = func_02041540(a);
    func_020415bc(a);
    return 1;
}

int func_0203d56c(UnkStruct_020346f0 *a) {
    a->mUnk_65e = 0;
    a->mUnk_621++;
    if (a->mUnk_622 != 0) {
        return func_0203d4f4(a);
    }
    return func_0203d1ec(a);
}

int func_0203d5a4(UnkStruct_020346f0 *a) {
    if (func_02042de0(a) == 9 && (s32) a->mUnk_680 > 0) {
        return 1;
    }
    return 0;
}

void func_0203d5c4(UnkStruct_020346f0 *a) {
    if (func_02042de0(a) == 9) {
        func_0206bd20(&a->mUnk_2f8->mUnk_19b0, func_02042d84(a), (s32) a);
    }
    a->mUnk_680 = 0;
}

void func_0203d5fc(UnkStruct_020346f0 *a) {
    s32 b = a->mUnk_680 - 1;
    a->mUnk_680 = b;
    if (b == 0) {
        func_0203d5c4(a);
    }
}
