#include "main/code_02049e1c.h"
#include "main/code_02017000.h"
#include "main/code_02020000.h"
#include "main/code_0204a000.h"
#include "main/code_0204e000.h"
#include "main/code_02070000.h"
#include "main/code_0204e954.h"
#include "main/code_0204efa8.h"
#include "main/code_0206facc.h"
#include "main/code_020147d4.h"
#include "main/code_0207018c.h"
#include "main/code_02047c6c.h"
#include "main/code_02007bc4.h"
#include "main/code_02001afc.h"

#pragma thumb off

int UnkStruct_02049e1c::func_02049e1c(UnkStruct_020346f0 *a) {
    s32 j;
    s32 i;
    s32 n;
    s32 k;
    s32 l;
    s32 m;
    s32 f;
    s32 x;
    s32 y;
    if (func_02020414(data_020f18c8) == 0) {
        return 0;
    }
    if (mUnk_1afe == 0 && mUnk_1b04 == 0 && mUnk_1b05 == 0 && mUnk_1b06 == 0) {
        if (a == 0) {
            if (mUnk_1aec == 5) {
                if (data_020f4724->mUnk_09c != 0) {
                    data_020f4724->mUnk_09c->vfunc_11(0x12);
                }
                vfunc_56(0);
                if (mUnk_1cb0 != -1) {
                    if (mUnk_1cbc[mUnk_1cb0].mUnk_00 != 0) {
                        mUnk_1cbc[mUnk_1cb0].mUnk_00->mUnk_418 &= ~0x200;
                    }
                }
                func_0204eb6c(this);
                func_0204ea7c(this);
                mUnk_1aec = 4;
            } else if (mUnk_1aec == 4) {
                if (mUnk_1cb0 != -1) {
                    if (mUnk_1cbc[mUnk_1cb0].mUnk_00 != 0) {
                        mUnk_1cbc[mUnk_1cb0].mUnk_00->mUnk_418 &= ~0x200;
                    }
                }
                func_0204eb6c(this);
                func_0204ea7c(this);
            }
            return 0;
        }
        if ((u32) (mUnk_1aec - 4) <= 1) {
            for (i = 0; i < mUnk_1cb8; i++) {
                if (mUnk_1cbc[i].mUnk_00 == a) {
                    if (mUnk_1cb0 == i) {
                        f = 1;
                    } else {
                        f = 0;
                    }
                    if (f == 0) {
                        if (mUnk_1cb0 != -1) {
                            if (mUnk_1cbc[mUnk_1cb0].mUnk_00 != 0) {
                                mUnk_1cbc[mUnk_1cb0].mUnk_00->mUnk_418 &= ~0x200;
                            }
                        }
                        a->mUnk_418 |= 0x200;
                        mUnk_1cb0 = i;
                        UnkStruct_020f18c8 *o = data_020f18c8;
                        x = a->vfunc_4();
                        y = a->vfunc_7();
                        o->vfunc_113(2, x, y, 0);
                    }
                    n = func_0204a378(this, f);
                    if (mUnk_1aec == 4) {
                        if (n != 0) {
                            func_02070aac(data_020f4724, 9, 0x80, 0x60, 0);
                            vfunc_56(1);
                            mUnk_1aec = 5;
                            if (mUnk_1cbc[i].mUnk_10 != -1) {
                                return 1;
                            }
                            return 2;
                        }
                        return 0;
                    } else if (mUnk_1aec == 5) {
                        if (n != 0) {
                            if (mUnk_1cbc[i].mUnk_10 != -1) {
                                return 1;
                            }
                            return 2;
                        }
                        if (data_020f4724->mUnk_09c != 0) {
                            data_020f4724->mUnk_09c->vfunc_11(0x12);
                        }
                        vfunc_56(0);
                        mUnk_1aec = 4;
                        return 0;
                    }
                }
            }
        } else if (mUnk_1aec == 25) {
            n = mUnk_1cb8;
            j = -1;
            for (i = 0; i < n; i++) {
                if (mUnk_1cbc[i].mUnk_00 == a) {
                    j = mUnk_1cbc[i].mUnk_10;
                    break;
                }
            }
            if (j != -1) {
                k = mUnk_1cb0;
                mUnk_1cb0 = j;
                if (func_020177fc(&data_020f18ac->mUnk_60dc[mUnk_1af0], j) == 0) {
                    a->mUnk_418 &= ~0x200;
                    mUnk_1af8 = 200;
                    mUnk_1af4 = a->vfunc_12();
                    if (mUnk_1cb0 != k) {
                        UnkStruct_020f18c8 *o = data_020f18c8;
                        l = a->vfunc_4();
                        m = a->vfunc_7();
                        o->vfunc_113(2, l, m, 0);
                    }
                    return 5;
                }
                if ((*(s32 *) &a->mUnk_418 & 0x3e0) == 0) {
                    a->mUnk_418 |= 0x200;
                    if (mUnk_1cb0 != k) {
                        UnkStruct_020f18c8 *o = data_020f18c8;
                        l = a->vfunc_4();
                        m = a->vfunc_7();
                        o->vfunc_113(2, l, m, 0);
                    }
                    return 3;
                }
                a->mUnk_418 &= ~0x200;
                data_020f18c8->vfunc_113(2, 0, 0, 0);
                func_0204ea7c(this);
                return 4;
            }
        }
    }
    return 0;
}
