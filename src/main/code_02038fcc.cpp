#include "main/code_02038fcc.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a91c.h"
#include "main/code_02038ecc.h"
#include "main/code_02041714.h"
#include "main/code_02042c94.h"
#include "main/code_0204124c.h"
#include "main/code_020446f0.h"
#include "main/code_0203fcf4.h"
#include "main/code_02042c50.h"
#include "main/code_02044ab4.h"

u16 func_020396d0(UnkStruct_020346f0 *a, Vec3 *b, int c) {
    u16 r = 0;
    s32 d = func_020411d0(a);
    s32 e;
    u32 g;
    if (func_0203a5a4(a)) {
        if (a->mUnk_6d0 != 0) {
            a->mUnk_6d0 = r;
            if (func_02041714(a) != 13) {
                if (a->mUnk_4f8 != 0) {
                    func_02041724(a, 15);
                }
            }
            a->mUnk_6dc = func_020414fc(a);
            switch (a->mUnk_618) {
                case 83:
                    a->mUnk_6c4 = func_02042c94(a);
                    break;
                case 22:
                    a->mUnk_6c4 = 0;
                    break;
                case 102:
                case 103:
                    break;
                default:
                    g = func_02044ab4(100);
                    if (g < func_02042c50(a) || a->mUnk_6c4 == 0) {
                        a->mUnk_6c4 = a->mUnk_6c4 > 0 ? 0 : func_02042c94(a);
                    }
                    break;
            }
            a->mUnk_6c8 = a->mUnk_6c4 - a->vfunc_76()->y;
            e = d / c;
            if (a->mUnk_6c8 > 0) {
                e = e / 2;
            }
            if (e < 1) {
                e = 1;
            }
            a->mUnk_6c8 = a->mUnk_6c8 / e;
            if (ABS(a->mUnk_6c8) > c) {
                a->mUnk_6c8 = a->mUnk_6c8 > 0 ? c : -c;
            }
        } else if (a->mUnk_6d1 == 0) {
            a->mUnk_6d8 = 60;
        }
        a->mUnk_6d6 = 60;
    }
    if (a->mUnk_6c4 == 0) {
        e = d / c;
        if (e < 1) {
            e = 1;
        }
        a->mUnk_6c8 = (a->mUnk_6c4 - a->vfunc_76()->y) / e;
        if (ABS(a->mUnk_6c8) > c) {
            a->mUnk_6c8 = a->mUnk_6c8 > 0 ? c : -c;
        }
    }
    b->y = a->mUnk_6c8;
    func_0203a91c(a, b, c, a->mUnk_6bc);
    if (b->y > 0) {
        if (b->y + a->vfunc_76()->y > a->mUnk_6c4) {
            b->y = 0;
        }
    }
    if (b->y < 0) {
        if (b->y + a->vfunc_76()->y < a->mUnk_6c4) {
            b->y = 0;
        }
    }
    if (func_02041714(a) == 15) {
        if (func_020020d4(&a->mUnk_2a8, a->mUnk_38)) {
            func_02041724(a, 13);
        }
    } else if (b->y > 0) {
        func_02041724(a, 12);
    } else {
        func_02041724(a, 13);
    }
    if (d < c * 2) {
        b->z = 0;
        b->x = b->z;
        if (b->y == 0 || ABS(a->mUnk_6c4 - a->vfunc_76()->y) < ABS(b->y) * 2) {
            r = a->mUnk_6c4 > 0 ? 5 : 4;
        }
    }
    if (r == 0) {
        if (a->vfunc_76()->y <= 0) {
            b->y++;
        }
    }
    if (r == 0 && a->mUnk_627 != 0) {
        r = func_0203fcf4(a);
    }
    return r;
}

s32 func_020394c4(UnkStruct_020346f0 *a, Vec3 *b, int c) {
    s32 r = 0;
    s32 d = func_020411d0(a);
    s32 e;
    if (func_0203a5a4(a)) {
        if (a->mUnk_6d0 != 0) {
            a->mUnk_6d0 = 0;
            if (func_02041714(a) != 13) {
                if (a->mUnk_4f8 != 0) {
                    func_02041724(a, 15);
                } else {
                    func_02041724(a, 13);
                }
            }
            a->mUnk_6dc = func_020414fc(a);
            a->mUnk_6c4 = func_02042c94(a);
            e = d / c;
            if (e < 1) {
                e = 1;
            }
            a->mUnk_6c8 = ((a->mUnk_6c4 - a->vfunc_76()->y) / e) << 1;
        } else if (a->mUnk_6d1 == 0) {
            a->mUnk_6d8 = 60;
        }
        a->mUnk_6d6 = 60;
    }
    if (func_02041714(a) == 15) {
        if (func_020020d4(&a->mUnk_2a8, a->mUnk_38)) {
            func_02041724(a, 13);
        }
    }
    if (a->mUnk_6c4 > 0) {
        if (a->vfunc_76()->y >= a->mUnk_6c4) {
            a->mUnk_6c4 = 0;
        }
    }
    if (a->mUnk_6c4 == 0) {
        e = d / c;
        if (e < 1) {
            e = 1;
        }
        a->mUnk_6c8 = -a->vfunc_76()->y / e;
    }
    if (ABS(a->mUnk_6c8) > c) {
        a->mUnk_6c8 = a->mUnk_6c8 > 0 ? c : -c;
    }
    b->y = a->mUnk_6c8;
    func_0203a91c(a, b, c, a->mUnk_6bc);
    e = b->y;
    if (e > 0 && e + a->vfunc_76()->y > a->mUnk_6c4) {
        b->y = a->mUnk_6c4 - a->vfunc_76()->y;
    } else if (e < 0 && b->y + a->vfunc_76()->y < a->mUnk_6c4) {
        b->y = a->mUnk_6c4 - a->vfunc_76()->y;
    }
    if (d < c * 2) {
        r = 4;
    }
    if (r == 0) {
        if (a->vfunc_76()->y <= 0) {
            b->y++;
        }
    }
    return r;
}

s32 func_020392cc(UnkStruct_020346f0 *a, Vec3 *b, int c) {
    s32 r = 0;
    s32 d = func_020411d0(a);
    s32 e;
    if (func_0203a5a4(a)) {
        a->mUnk_6d0 = r;
        if (func_02041714(a) != 13) {
            if (a->mUnk_4f8 != 0) {
                func_02041724(a, 15);
            } else {
                func_02041724(a, 13);
            }
        }
        a->mUnk_6dc = func_020414fc(a);
        switch (a->mUnk_618) {
            case 22:
            case 51:
            case 77:
            case 78:
                a->mUnk_6d4 = 1;
                a->mUnk_6c4 = 0;
                break;
            default:
                a->mUnk_6c4 = func_02042c94(a);
                break;
        }
    }
    if (func_02041714(a) == 15) {
        if (func_020020d4(&a->mUnk_2a8, a->mUnk_38)) {
            func_02041724(a, 13);
        }
    }
    e = d / c;
    if (e < 1) {
        e = 1;
    }
    a->mUnk_6c8 = (a->mUnk_6c4 - a->vfunc_76()->y) / e;
    if (ABS(a->mUnk_6c8) > c) {
        a->mUnk_6c8 = a->mUnk_6c8 > 0 ? c : -c;
    }
    b->y = a->mUnk_6c8;
    func_0203a91c(a, b, c, a->mUnk_6bc);
    if (b->y > 0) {
        if (b->y + a->vfunc_76()->y > a->mUnk_6c4) {
            b->y = 0;
        }
    }
    if (b->y < 0) {
        if (b->y + a->vfunc_76()->y < a->mUnk_6c4) {
            b->y = 0;
        }
    }
    c <<= 1;
    if (d < c) {
        b->z = 0;
        b->x = b->z;
        if (a->mUnk_6d4 != 0) {
            if (ABS(a->vfunc_76()->y - a->mUnk_6c4) < c) {
                r = 5;
            }
        } else {
            r = 5;
        }
    }
    if (r == 0) {
        if (a->vfunc_76()->y <= 0) {
            b->y++;
        }
    }
    return r;
}

// non-matching: size: the switch on mUnk_4a4 is a 9-entry table tested with subs/cmp #8/bhi; 8 bytes smaller than the
// cmp #23/bgt, signed low-bound test and cmp #37 after the table
s32 func_02038fcc(UnkStruct_020346f0 *a, Vec3 *b, int c) {
    s32 r = 0;
    s32 d = func_020411d0(a);
    s32 e;
    s32 f;
    s32 k;
    s32 v;
    if (func_0203a5a4(a)) {
        if (a->mUnk_6d0 != 0) {
            a->mUnk_6d0 = 0;
            a->mUnk_6fc = 0;
            a->mUnk_6e4[0] = 0;
        }
        if (a->mUnk_618 != 24 && func_02041714(a) != 13) {
            if (a->mUnk_4f8 != 0) {
                func_02041724(a, 15);
            } else {
                func_02041724(a, 13);
            }
        }
        a->mUnk_6dc = func_020414fc(a);
        f = d / c;
        if (a->mUnk_618 == 22) {
            a->mUnk_6c4 = 0;
        } else {
            a->mUnk_6c4 = func_02042c94(a);
        }
        a->mUnk_6c8 = (a->mUnk_6c4 - a->vfunc_76()->y) / f;
    }
    if (func_02041714(a) == 15) {
        if (func_020020d4(&a->mUnk_2a8, a->mUnk_38)) {
            func_02041724(a, 13);
        }
    }
    e = func_02038ecc(a, c);
    switch (a->mUnk_4a4) {
        case 23:
            f = (a->mUnk_6e4[0] & 32) ? 0xc91 : -0xc91;
            a->mUnk_6e4[0]++;
            b->y = a->mUnk_6c8 + e;
            v = a->mUnk_6bc;
            if (f >= 0) {
                k = data_020df688[(((f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                k = -data_020df688[(((-f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            func_0203a91c(a, b, c, v + k);
            break;
        case 18:
            f = data_020df688[(((a->mUnk_6e4[0] << 10) & 0xffff) >> 4) << 1] * 0xc91 >> 12;
            a->mUnk_6e4[0]++;
            b->y = a->mUnk_6c8 + e;
            v = a->mUnk_6bc;
            if (f >= 0) {
                k = data_020df688[(((f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                k = -data_020df688[(((-f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            func_0203a91c(a, b, c, v + k);
            break;
        case 15:
        case 16:
        case 17:
        case 19:
        case 20:
        case 21:
        case 22:
        default:
            b->y = a->mUnk_6c8 + e;
            func_0203a91c(a, b, c, a->mUnk_6bc);
            break;
    }
    if (b->y > 0) {
        if (b->y + a->vfunc_76()->y > a->mUnk_6c4) {
            b->y = 0;
        }
    }
    if (b->y < 0) {
        if (b->y + a->vfunc_76()->y < 0) {
            b->y = 0;
        }
    }
    if (d < c * 2 || a->mUnk_627 != 0) {
        if (a->mUnk_4a0 == 3) {
            r = 99;
        } else if (func_0204127c(a) > 0) {
            r = 5;
        } else {
            r = 2;
        }
    } else if (d < c * 60) {
        s32 g = func_02044728(a->mUnk_6bc, a->mUnk_6dc, 0x3243);
        if (g < 0) {
            g = -g;
        }
        if (g >= 0xc91) {
            b->z = 0;
            b->x = b->z;
        }
    }
    if (r == 0) {
        if (a->vfunc_76()->y <= 0) {
            b->y++;
        }
    }
    return r;
}
