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

u16 UnkStruct_020346f0::func_020396d0(Vec3 *b, int c) {
    u16 r = 0;
    s32 d = func_020411d0();
    s32 e;
    u32 g;
    if (func_0203a5a4()) {
        if (mUnk_6d0 != 0) {
            mUnk_6d0 = r;
            if (func_02041714() != 13) {
                if (mUnk_4f8 != 0) {
                    func_02041724(15);
                }
            }
            mUnk_6dc = func_020414fc();
            switch (mUnk_618) {
                case 83:
                    mUnk_6c4 = func_02042c94();
                    break;
                case 22:
                    mUnk_6c4 = 0;
                    break;
                case 102:
                case 103:
                    break;
                default:
                    g = func_02044ab4(100);
                    if (g < func_02042c50() || mUnk_6c4 == 0) {
                        mUnk_6c4 = mUnk_6c4 > 0 ? 0 : func_02042c94();
                    }
                    break;
            }
            mUnk_6c8 = mUnk_6c4 - vfunc_76()->y;
            e = d / c;
            if (mUnk_6c8 > 0) {
                e = e / 2;
            }
            if (e < 1) {
                e = 1;
            }
            mUnk_6c8 = mUnk_6c8 / e;
            if (ABS(mUnk_6c8) > c) {
                mUnk_6c8 = mUnk_6c8 > 0 ? c : -c;
            }
        } else if (mUnk_6d1 == 0) {
            mUnk_6d8 = 60;
        }
        mUnk_6d6 = 60;
    }
    if (mUnk_6c4 == 0) {
        e = d / c;
        if (e < 1) {
            e = 1;
        }
        mUnk_6c8 = (mUnk_6c4 - vfunc_76()->y) / e;
        if (ABS(mUnk_6c8) > c) {
            mUnk_6c8 = mUnk_6c8 > 0 ? c : -c;
        }
    }
    b->y = mUnk_6c8;
    func_0203a91c(b, c, mUnk_6bc);
    if (b->y > 0) {
        if (b->y + vfunc_76()->y > mUnk_6c4) {
            b->y = 0;
        }
    }
    if (b->y < 0) {
        if (b->y + vfunc_76()->y < mUnk_6c4) {
            b->y = 0;
        }
    }
    if (func_02041714() == 15) {
        if (func_020020d4(&mUnk_2a8, mUnk_38)) {
            func_02041724(13);
        }
    } else if (b->y > 0) {
        func_02041724(12);
    } else {
        func_02041724(13);
    }
    if (d < c * 2) {
        b->z = 0;
        b->x = b->z;
        if (b->y == 0 || ABS(mUnk_6c4 - vfunc_76()->y) < ABS(b->y) * 2) {
            r = mUnk_6c4 > 0 ? 5 : 4;
        }
    }
    if (r == 0) {
        if (vfunc_76()->y <= 0) {
            b->y++;
        }
    }
    if (r == 0 && mUnk_627 != 0) {
        r = func_0203fcf4();
    }
    return r;
}

s32 UnkStruct_020346f0::func_020394c4(Vec3 *b, int c) {
    s32 r = 0;
    s32 d = func_020411d0();
    s32 e;
    if (func_0203a5a4()) {
        if (mUnk_6d0 != 0) {
            mUnk_6d0 = 0;
            if (func_02041714() != 13) {
                if (mUnk_4f8 != 0) {
                    func_02041724(15);
                } else {
                    func_02041724(13);
                }
            }
            mUnk_6dc = func_020414fc();
            mUnk_6c4 = func_02042c94();
            e = d / c;
            if (e < 1) {
                e = 1;
            }
            mUnk_6c8 = ((mUnk_6c4 - vfunc_76()->y) / e) << 1;
        } else if (mUnk_6d1 == 0) {
            mUnk_6d8 = 60;
        }
        mUnk_6d6 = 60;
    }
    if (func_02041714() == 15) {
        if (func_020020d4(&mUnk_2a8, mUnk_38)) {
            func_02041724(13);
        }
    }
    if (mUnk_6c4 > 0) {
        if (vfunc_76()->y >= mUnk_6c4) {
            mUnk_6c4 = 0;
        }
    }
    if (mUnk_6c4 == 0) {
        e = d / c;
        if (e < 1) {
            e = 1;
        }
        mUnk_6c8 = -vfunc_76()->y / e;
    }
    if (ABS(mUnk_6c8) > c) {
        mUnk_6c8 = mUnk_6c8 > 0 ? c : -c;
    }
    b->y = mUnk_6c8;
    func_0203a91c(b, c, mUnk_6bc);
    e = b->y;
    if (e > 0 && e + vfunc_76()->y > mUnk_6c4) {
        b->y = mUnk_6c4 - vfunc_76()->y;
    } else if (e < 0 && b->y + vfunc_76()->y < mUnk_6c4) {
        b->y = mUnk_6c4 - vfunc_76()->y;
    }
    if (d < c * 2) {
        r = 4;
    }
    if (r == 0) {
        if (vfunc_76()->y <= 0) {
            b->y++;
        }
    }
    return r;
}

s32 UnkStruct_020346f0::func_020392cc(Vec3 *b, int c) {
    s32 r = 0;
    s32 d = func_020411d0();
    s32 e;
    if (func_0203a5a4()) {
        mUnk_6d0 = r;
        if (func_02041714() != 13) {
            if (mUnk_4f8 != 0) {
                func_02041724(15);
            } else {
                func_02041724(13);
            }
        }
        mUnk_6dc = func_020414fc();
        switch (mUnk_618) {
            case 22:
            case 51:
            case 77:
            case 78:
                mUnk_6d4 = 1;
                mUnk_6c4 = 0;
                break;
            default:
                mUnk_6c4 = func_02042c94();
                break;
        }
    }
    if (func_02041714() == 15) {
        if (func_020020d4(&mUnk_2a8, mUnk_38)) {
            func_02041724(13);
        }
    }
    e = d / c;
    if (e < 1) {
        e = 1;
    }
    mUnk_6c8 = (mUnk_6c4 - vfunc_76()->y) / e;
    if (ABS(mUnk_6c8) > c) {
        mUnk_6c8 = mUnk_6c8 > 0 ? c : -c;
    }
    b->y = mUnk_6c8;
    func_0203a91c(b, c, mUnk_6bc);
    if (b->y > 0) {
        if (b->y + vfunc_76()->y > mUnk_6c4) {
            b->y = 0;
        }
    }
    if (b->y < 0) {
        if (b->y + vfunc_76()->y < mUnk_6c4) {
            b->y = 0;
        }
    }
    c <<= 1;
    if (d < c) {
        b->z = 0;
        b->x = b->z;
        if (mUnk_6d4 != 0) {
            if (ABS(vfunc_76()->y - mUnk_6c4) < c) {
                r = 5;
            }
        } else {
            r = 5;
        }
    }
    if (r == 0) {
        if (vfunc_76()->y <= 0) {
            b->y++;
        }
    }
    return r;
}

s32 UnkStruct_020346f0::func_02038fcc(Vec3 *b, int c) {
    s32 r = 0;
    s32 d = func_020411d0();
    s32 e;
    s32 f;
    s32 k;
    s32 v;
    if (func_0203a5a4()) {
        if (mUnk_6d0 != 0) {
            mUnk_6d0 = 0;
            mUnk_6fc = 0;
            mUnk_6e4[0] = 0;
        }
        if (mUnk_618 != 24 && func_02041714() != 13) {
            if (mUnk_4f8 != 0) {
                func_02041724(15);
            } else {
                func_02041724(13);
            }
        }
        mUnk_6dc = func_020414fc();
        f = d / c;
        if (mUnk_618 == 22) {
            mUnk_6c4 = 0;
        } else {
            mUnk_6c4 = func_02042c94();
        }
        mUnk_6c8 = (mUnk_6c4 - vfunc_76()->y) / f;
    }
    if (func_02041714() == 15) {
        if (func_020020d4(&mUnk_2a8, mUnk_38)) {
            func_02041724(13);
        }
    }
    e = func_02038ecc(c);
    switch (mUnk_4a4) {
        case 23:
            f = (mUnk_6e4[0] & 32) ? 0xc91 : -0xc91;
            mUnk_6e4[0]++;
            b->y = mUnk_6c8 + e;
            v = mUnk_6bc;
            if (f >= 0) {
                k = data_020df688[(((f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                k = -data_020df688[(((-f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            func_0203a91c(b, c, v + k);
            break;
        case 18:
            f = data_020df688[(((mUnk_6e4[0] << 10) & 0xffff) >> 4) << 1] * 0xc91 >> 12;
            mUnk_6e4[0]++;
            b->y = mUnk_6c8 + e;
            v = mUnk_6bc;
            if (f >= 0) {
                k = data_020df688[(((f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                k = -data_020df688[(((-f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            func_0203a91c(b, c, v + k);
            break;
        case 15:
        case 16:
        case 17:
        case 19:
        case 20:
        case 21:
        case 37:
        default:
            b->y = mUnk_6c8 + e;
            func_0203a91c(b, c, mUnk_6bc);
            break;
    }
    if (b->y > 0) {
        if (b->y + vfunc_76()->y > mUnk_6c4) {
            b->y = 0;
        }
    }
    if (b->y < 0) {
        if (b->y + vfunc_76()->y < 0) {
            b->y = 0;
        }
    }
    if (d < c * 2 || mUnk_627 != 0) {
        if (mUnk_4a0 == 3) {
            r = 99;
        } else if (func_0204127c() > 0) {
            r = 5;
        } else {
            r = 2;
        }
    } else if (d < c * 60) {
        s32 g = func_02044728(mUnk_6bc, mUnk_6dc, 0x3243);
        if (g < 0) {
            g = -g;
        }
        if (g >= 0xc91) {
            b->z = 0;
            b->x = b->z;
        }
    }
    if (r == 0) {
        if (vfunc_76()->y <= 0) {
            b->y++;
        }
    }
    return r;
}
