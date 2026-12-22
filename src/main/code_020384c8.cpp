#include "main/code_020384c8.h"
#include "main/code_020a5c54.h"
#include "main/code_0203041c.h"
#include "main/code_02038000.h"
#include "main/code_0203d000.h"
#include "main/code_02041000.h"
#include "main/code_02042000.h"
#include "main/code_020415d8.h"
#include "main/code_02047210.h"
#include "main/code_02042acc.h"
#include "main/code_020426a4.h"
#include "main/code_02041714.h"
#include "main/code_02041584.h"
#include "main/code_02040018.h"
#include "main/code_02041324.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203a618.h"
#include "main/code_02042e7c.h"
#include "main/code_02042b8c.h"
#include "main/code_02042d84.h"

#pragma thumb on

void UnkStruct_020346f0::func_020384c8(Vec3 *b) {
    int l;
    int c;
    int d;
    s32 e;
    s32 f;
    s32 g;
    int i;
    Vec3 q;
    Vec3 w;
    func_02038394();
    switch (mUnk_61a) {
        case 0:
            mUnk_6bc = func_02044844(func_020415d8());
            mUnk_654 = 0;
            if (mUnk_618 != 101) {
                if (mUnk_4a0 == 1) {
                    if (data_020f18c8->vfunc_66()) {
                        Unk0204fe90 *m = (Unk0204fe90 *) mUnk_2f8;
                        if (func_0204fe90(m, vfunc_76(), -32, -32)) {
                            func_0203fd6c(4);
                            return;
                        }
                    }
                }
                if (mUnk_653 == 0 && mUnk_4a0 != 1) {
                    func_02040518(this);
                }
            }
            if (mUnk_618 == 11) {
                func_020426a4();
                func_02042e7c();
                func_02042acc();
            }
            mUnk_653 = 0;
            mUnk_61a = func_02042b5c() ? 2 : 10;
            if (mUnk_654 != 0) {
                mUnk_61a = 20;
            }
            if (mUnk_4a4 == 9) {
                if (mUnk_625 != 0) {
                    if (mUnk_4d4 != 0) {
                        if (func_02041714() == 0) {
                            func_02041724(6);
                            mUnk_61a = 1;
                        }
                    }
                    func_02042e3c(0);
                    func_020421ec();
                    func_020a5d28(data_020f4fb8, 0x205c);
                }
            } else if (mUnk_623 != 0) {
                if (mUnk_4f8 != 0 && func_02041714() != 13) {
                    func_02041724(15);
                    mUnk_61a = 1;
                } else {
                    func_02041724(13);
                }
            } else {
                if (mUnk_4d4 != 0 && func_02041714() != 1) {
                    func_02041724(6);
                    mUnk_61a = 1;
                } else {
                    func_02041724(1);
                }
            }
            func_0203a5d0();
            break;
        case 1:
            if (mUnk_625 == 0) {
                func_02041458();
            }
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                if (func_02041714() == 15) {
                    func_02041724(13);
                } else if (func_02041714() == 10) {
                    func_02041724(5);
                } else if (func_02041714() != 5) {
                    func_02041724(1);
                }
                if (mUnk_625 != 0) {
                    mUnk_65d = 1;
                    if (func_02042b5c()) {
                        mUnk_6bc = func_020414fc();
                        func_020415bc();
                    }
                    mUnk_61a = 10;
                } else {
                    mUnk_61a = func_02042b5c() ? 2 : 10;
                }
                if (mUnk_654 != 0) {
                    mUnk_61a = 20;
                }
            }
            break;
        case 2:
            mUnk_6c0 = func_020414fc();
            func_02041424(mUnk_6c0);
            d = func_02044728(mUnk_6bc, mUnk_6c0, 0x3243);
            if (d < 0) {
                d = -d;
            }
            if (d < 0x648) {
                mUnk_61a = 10;
            }
            break;
        case 10:
            if (mUnk_4a0 == 0 && mUnk_623 == 0) {

                int m;
                int h;
                int k;
                s32 j;
                m = mUnk_6bc;
                q = *vfunc_76();
                j = -6434;
                l = 0;
                k = 0;
                for (; k < 5; k++) {
                    h = func_0204487c(m + j);
                    j += 0xc91;
                    if (h >= 0) {
                        e = data_020df688[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        e = -data_020df688[(((-h << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    f = q.x + (-e << 1);
                    if (h < 0) {
                        h = -h;
                    }
                    g = data_020df688[((((h << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1)];
                    func_020b1468(&w, f, q.y, q.z + (-g << 1));
                    if (func_02040e78(&w)) {
                        l = 1;
                        break;
                    }
                }
                if (l != 0) {
                    mUnk_6c0 = func_020414fc();
                    d = func_02044728(mUnk_6bc, mUnk_6c0, 0x3243);
                    if (d < 0) {
                        d = -d;
                    }
                    if (d > 0) {
                        func_02041424(mUnk_6c0);
                        break;
                    }
                }
            }
            mUnk_61a = 11;
        case 11:
            if (mUnk_4a0 == 1) {
                s32 x = mUnk_694.x;
                s32 y = mUnk_694.y;
                s32 z = mUnk_694.z;
                mUnk_688 = x;
                mUnk_68c = y;
                mUnk_690 = z;
            }
            if (mUnk_618 == 101) {
                i = mUnk_6f8;
            } else if (mUnk_652 != 0) {
                i = func_02041324();
            } else {
                i = func_02041378();
            }
            if (i > 0) {
                c = func_0203a618(b, i);
                if (c == 0) {
                    break;
                }
                if (mUnk_4a0 == 0 || mUnk_4a0 == 2) {
                    func_0203d5c4(this);
                }
                switch (mUnk_618) {
                    case 50:
                        switch (c) {
                            case 4:
                            case 5:
                                c = 2;
                                break;
                        }
                        break;
                    case 11:
                        d = func_02042b8c();
                        if (mUnk_682 < d) {
                            mUnk_682 = d;
                        }
                        break;
                    case 101:
                        c = 2;
                        break;
                }
                if (mUnk_663 != 0) {
                    mUnk_664 = 1;
                }
                func_0203fd6c(c);
            } else {
                if (mUnk_663 != 0) {
                    mUnk_664 = 1;
                }
                func_0203fd6c(2);
            }
            break;
        case 20:
            mUnk_6c0 = func_020414fc();
            func_02041424(mUnk_6c0);
            d = func_02044728(mUnk_6bc, mUnk_6c0, 0x3243);
            if (d < 0) {
                d = -d;
            }
            if (d == 0) {
                func_0203fd6c((u16) func_0203fcf4());
            }
            break;
    }
    if (mUnk_666 != 0) {
        if ((mUnk_620 & 0x1f) == 0) {
            func_020425e0();
        }
    }
    if (mUnk_623 == 0) {
        if (mUnk_4a4 != 6 && mUnk_4a4 != 7 && mUnk_4a4 != 8) {
            func_0203a99c(b);
        }
    }
}
#pragma thumb off
