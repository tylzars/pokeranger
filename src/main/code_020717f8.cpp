#include "main/code_020717f8.h"
#include "main/code_0208d6bc.h"
#include "main/code_02018fcc.h"
#include "main/code_02074ad4.h"
#include "main/code_020202dc.h"
#include "main/code_020201f0.h"
#include "main/code_0202025c.h"
#include "main/code_0208e140.h"
#include "main/code_02020294.h"
#include "main/code_020878ac.h"
#include "registers.h"
#include "main/code_02029ee4.h"
#include "main/code_020147d4.h"
#include "main/code_0208cca4.h"
#include "main/code_02097f74.h"
#include "main/code_02001afc.h"
#include "main/code_0207107c.h"

#pragma thumb on

// non-matching: frame, pool, regs, order: in each loop the load of data_020f18ac comes first and the last call's first
// argument is loaded from r6 with an offset register vs the add of #0x7588 to r6 after the call to func_0208e140 and
// that argument loaded through r7; the literal pool words are 4 bytes lower vs higher; 266 words differ (first +0x8)
s32 UnkStruct_020737c8::func_020717f8(u16 a, u16 b) {
    s32 i;
    s32 k;
    s32 m;
    s32 n;
    u8 v5;
    u8 v6;
    switch (mUnk_764a) {
        case 0:
            func_02072d54(this);
            func_020729b8(this, func_02097f74(data_020f474c, 18, 0xd80001));
            k = mUnk_764d % 6;
            for (i = 0; i < 6; i++) {
                m = (k + i) % 6;
                func_020721ec(this, m, func_02097f74(data_020f474c, 18, mUnk_75ec[mUnk_75f0[mUnk_764d + i]].mUnk_02));
                func_0208e020(mUnk_7570[m], 0);
                func_0208e140(mUnk_7570[m], func_02029ef4(mUnk_7570[0]), i * 30 + 49);
                func_02029f5c(mUnk_7588[m], func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                          mUnk_75f0[mUnk_764d + i]) == 0
                                                ? 1
                                                : 0);
                func_0208e448(mUnk_7570[m], mUnk_7588[m], -93, 0);
            }
            if (mUnk_7640 > 5) {
                func_0208dc04(OFFSET_PTR(UnkStruct_0208d59c, this, 0x75b4), mUnk_7640 - 5, mUnk_764d);
            } else {
                func_0208dc04(OFFSET_PTR(UnkStruct_0208d59c, this, 0x75b4), 0, 0);
            }
            func_02072500(this, func_02097f74(data_020f474c, 18, mUnk_75ec->mUnk_06));
            func_020731a0(this, mUnk_75ec->mUnk_01);
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x600;
            func_020202dc(this, 10);
            func_02020294(this, 10);
            mUnk_764a = 1;
            break;
        case 1:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    mUnk_764a = 2;
                }
            }
            break;
        case 2:
            func_0208dc20(OFFSET_PTR(UnkStruct_0208d59c, this, 0x75b4), a, b);
            if (mUnk_764e == 1) {
                for (i = 0; i < 6; i++) {
                    if (mUnk_7570[i]->mUnk_7c != 0) {
                        break;
                    }
                    if (mUnk_7570[i]->mUnk_7b != 0) {
                        break;
                    }
                }
                if (i == 6) {
                    mUnk_764e = 0;
                }
            }
            if (mUnk_764e == 0) {
                v5 = mUnk_75b4.mUnk_15;
                v6 = mUnk_764d;
                if (v5 != v6) {
                    n = (v6 + 5) % 6;
                    if (v6 < v5) {
                        if (v5 - v6 > 1) {
                            mUnk_764d = v5 - 1;
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_764d + i) % 6;
                                func_020721ec(
                                    this, m,
                                    func_02097f74(data_020f474c, 18, mUnk_75ec[mUnk_75f0[mUnk_764d + i]].mUnk_02));
                                func_0208e020(mUnk_7570[m], 0);
                                func_0208e140(mUnk_7570[m], func_02029ef4(mUnk_7570[0]), i * 30 + 49);
                                func_0208e468(mUnk_7570[m], func_02029ef4(mUnk_7570[i]), (i - 1) * 30 + 49, 0, 10);
                                func_02029f5c(mUnk_7588[m],
                                              func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                            mUnk_75f0[mUnk_764d + i]) == 0
                                                  ? 1
                                                  : 0);
                                func_0208e448(mUnk_7570[m], mUnk_7588[m], -93, 0);
                            }
                        } else {
                            func_020721ec(this, n,
                                          func_02097f74(data_020f474c, 18, mUnk_75ec[mUnk_75f0[v6 + 5]].mUnk_02));
                            func_02029f5c(mUnk_7588[n],
                                          func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                        mUnk_75f0[mUnk_764d + 5]) == 0
                                              ? 1
                                              : 0);
                            func_0208e140(mUnk_7570[n], (s16) func_02029ef4(mUnk_7570[0]), 199);
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_764d + i) % 6;
                                func_0208e468(mUnk_7570[m], func_02029ef4(mUnk_7570[i]), (i - 1) * 30 + 49, 0, 10);
                                func_0208e020(mUnk_7570[m], 0);
                                if (n != m) {
                                    func_02029f5c(mUnk_7588[m],
                                                  func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                                mUnk_75f0[mUnk_764d + i]) == 0
                                                      ? 1
                                                      : 0);
                                    func_0208e448(mUnk_7570[m], mUnk_7588[m], -93, 0);
                                }
                            }
                        }
                        mUnk_764d++;
                    } else {
                        if (v6 - v5 > 1) {
                            mUnk_764d = v5;
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_764d + i) % 6;
                                func_020721ec(
                                    this, m,
                                    func_02097f74(data_020f474c, 18, mUnk_75ec[mUnk_75f0[mUnk_764d + i]].mUnk_02));
                                func_0208e020(mUnk_7570[m], 0);
                                func_0208e140(mUnk_7570[m], func_02029ef4(mUnk_7570[0]), (i - 1) * 30 + 49);
                                func_0208e468(mUnk_7570[m], func_02029ef4(mUnk_7570[i]), i * 30 + 49, 0, 10);
                                func_02029f5c(mUnk_7588[m],
                                              func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                            mUnk_75f0[mUnk_764d + i]) == 0
                                                  ? 1
                                                  : 0);
                                func_0208e448(mUnk_7570[m], mUnk_7588[m], -93, 0);
                            }
                        } else {
                            func_020721ec(this, n,
                                          func_02097f74(data_020f474c, 18, mUnk_75ec[mUnk_75f0[v6 - 1]].mUnk_02));
                            func_0208e140(mUnk_7570[n], (s16) func_02029ef4(mUnk_7570[0]), 19);
                            func_02029f5c(mUnk_7588[n],
                                          func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                        mUnk_75f0[mUnk_764d - 1]) == 0
                                              ? 1
                                              : 0);
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_764d + i) % 6;
                                func_0208e468(mUnk_7570[m], func_02029ef4(mUnk_7570[i]), ((i + 1) % 6) * 30 + 49, 0,
                                              10);
                                func_0208e020(mUnk_7570[m], 0);
                                if (n != m) {
                                    func_02029f5c(mUnk_7588[m],
                                                  func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                                mUnk_75f0[mUnk_764d + i]) == 0
                                                      ? 1
                                                      : 0);
                                    func_0208e448(mUnk_7570[m], mUnk_7588[m], -93, 0);
                                }
                            }
                            mUnk_764d--;
                        }
                    }
                    mUnk_764e = 1;
                    if (mUnk_75b4.mUnk_18 != 0) {
                        ((Unk020737c8C *) &mUnk_0050)->vfunc_2(37);
                    }
                } else {
                    mUnk_7644 = func_0207218c(this, a, b);
                }
            }
            if (mUnk_7644 != -1) {
                mUnk_764c = mUnk_764d + mUnk_7644;
                mUnk_764b = mUnk_75f0[mUnk_764c];
                func_02019124(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], mUnk_75f0[mUnk_764c]);
                func_0208df44(mUnk_7570[mUnk_764c % 6], 0, 0, 1, 0, 0);
                ((Unk020737c8C *) &mUnk_0050)->vfunc_2(29);
                mUnk_764a = 3;
            } else {
                if (func_0207211c(this, a, b) != 0 || mUnk_0014.mUnk_22 == 1) {
                    func_0208df44(mUnk_75a0, 0, 2, 1, 0, 0);
                    ((Unk020737c8C *) &mUnk_0050)->vfunc_2(32);
                    mUnk_764a = 5;
                }
            }
            break;
        case 3:
            if (mUnk_7570[(mUnk_764d + mUnk_7644) % 6]->mUnk_64 == 0) {
                func_02020214(this, 10);
                func_020201f0(this, 10);
                mUnk_764a = 4;
            }
            break;
        case 4:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    func_02072b4c(this);
                    ((Unk020737c8C *) &mUnk_75b4)->vfunc_1(1);
                    func_020714f8(this, mUnk_75ec[mUnk_764b].mUnk_00);
                }
            }
            break;
        case 5:
            if (mUnk_75a0->mUnk_64 == 0) {
                func_v4();
                mUnk_764a = 6;
            }
            break;
        case 6:
            if (func_v5() != 0) {
                return 3;
            }
            break;
    }
    return 29;
}
