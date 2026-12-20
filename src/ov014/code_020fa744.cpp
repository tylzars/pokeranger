#include "ov014/code_020fa744.h"
#include "main/code_0208d6bc.h"
#include "main/code_02018fcc.h"
#include "main/code_02074ad4.h"
#include "main/code_020202dc.h"
#include "main/code_020201cc.h"
#include "main/code_020201a8.h"
#include "main/code_0202025c.h"
#include "main/code_0208e140.h"
#include "main/code_0208e160.h"
#include "main/code_0208de18.h"
#include "main/code_02020294.h"
#include "main/code_020878ac.h"
#include "main/code_02097f74.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"
#include "registers.h"
#include "ov014/code_020fc080.h"
#include "ov014/code_020fa3a0_ov014.h"
#include "main/code_020147d4.h"
#include "main/code_0208cca4.h"
#include "main/code_02001afc.h"

#pragma thumb on

UnkStruct_0201e8d0B *UnkStruct_020fc498::func_ov014_020fa744(s32 a, s32 b) {
    s32 i;
    s32 m;
    s32 n;
    s32 t;
    u8 v5;
    u8 v6;
    switch (mUnk_9c8a) {
        case 0:
            m = mUnk_9c90 % 6;
            for (i = 0; i < 6; i++) {
                n = (m + i) % 6;
                func_ov014_020fb038(n, func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c30[mUnk_9c90 + i]].mUnk_02));
                func_0208e020(mUnk_9bb8[n], 0);
                func_0208e140(mUnk_9bb8[n], func_02029ef4(mUnk_9bb8[0]), i * 30 + 49);
                func_02029f5c(mUnk_9bd0[n], func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                          mUnk_9c30[mUnk_9c90 + i]) == 0
                                                ? 1
                                                : 0);
            }
            if (mUnk_9c80 > 6) {
                func_0208dc04(OFFSET_PTR(UnkStruct_0208d59c, this, 0x9bf4), mUnk_9c80 - 6, mUnk_9c90);
            } else {
                func_0208dc04(OFFSET_PTR(UnkStruct_0208d59c, this, 0x9bf4), 0, 0);
            }
            func_ov014_020fb344(func_02097f74(data_020f474c, 18, mUnk_9c2c->mUnk_06));
            func_ov014_020fc03c();
            func_ov014_020fbf08(mUnk_9c2c->mUnk_01);
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
            func_020202dc(this, 10);
            func_02020294(this, 10);
            mUnk_9c8a = 1;
            break;
        case 1:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    mUnk_9c8a = 2;
                }
            }
            break;
        case 2:
            func_0208dc20(OFFSET_PTR(UnkStruct_0208d59c, this, 0x9bf4), a, b);
            if (mUnk_9c91 == 1) {
                for (i = 0; i < 6; i++) {
                    if (mUnk_9bb8[i]->mUnk_7c != 0) {
                        break;
                    }
                    if (mUnk_9bb8[i]->mUnk_7b != 0) {
                        break;
                    }
                }
                if (i == 6) {
                    mUnk_9c91 = 0;
                }
            }
            if (mUnk_9c91 == 0) {
                v5 = mUnk_9c09;
                v6 = mUnk_9c90;
                if (v5 != v6) {
                    n = (v6 + 5) % 6;
                    if (v6 < v5) {
                        if (v5 - v6 > 1) {
                            mUnk_9c90 = v5 - 1;
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_9c90 + i) % 6;
                                func_ov014_020fb038(
                                    m, func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c30[mUnk_9c90 + i]].mUnk_02));
                                func_0208e020(mUnk_9bb8[m], 0);
                                func_0208e140(mUnk_9bb8[m], func_02029ef4(mUnk_9bb8[0]), i * 30 + 49);
                                func_0208e468(mUnk_9bb8[m], func_02029ef4(mUnk_9bb8[i]), (i - 1) * 30 + 49, 0, 10);
                                func_02029f5c(mUnk_9bd0[m],
                                              func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                            mUnk_9c30[mUnk_9c90 + i]) == 0
                                                  ? 1
                                                  : 0);
                            }
                        } else {
                            func_ov014_020fb038(n,
                                                func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c30[v6 + 5]].mUnk_02));
                            func_02029f5c(mUnk_9bd0[n],
                                          func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                        mUnk_9c30[mUnk_9c90 + 5]) == 0);
                            t = func_02029ef4(mUnk_9bb8[0]);
                            func_0208e140(mUnk_9bb8[n], (s16) t, 199);
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_9c90 + i) % 6;
                                t = func_02029ef4(mUnk_9bb8[i]);
                                func_0208e468(mUnk_9bb8[m], t, (i - 1) * 30 + 49, 0, 10);
                                func_0208e020(mUnk_9bb8[m], 0);
                                if (n != m) {
                                    func_02029f5c(mUnk_9bd0[m],
                                                  func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                                mUnk_9c30[mUnk_9c90 + i]) == 0
                                                      ? 1
                                                      : 0);
                                }
                            }
                        }
                        mUnk_9c90++;
                    } else {
                        if (v6 - v5 > 1) {
                            mUnk_9c90 = v5;
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_9c90 + i) % 6;
                                func_ov014_020fb038(
                                    m, func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c30[mUnk_9c90 + i]].mUnk_02));
                                func_0208e020(mUnk_9bb8[m], 0);
                                func_0208e140(mUnk_9bb8[m], func_02029ef4(mUnk_9bb8[0]), (i - 1) * 30 + 49);
                                func_0208e468(mUnk_9bb8[m], func_02029ef4(mUnk_9bb8[i]), i * 30 + 49, 0, 10);
                                func_02029f5c(mUnk_9bd0[m],
                                              func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                            mUnk_9c30[mUnk_9c90 + i]) == 0
                                                  ? 1
                                                  : 0);
                            }
                        } else {
                            func_ov014_020fb038(n,
                                                func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c30[v6 - 1]].mUnk_02));
                            t = func_02029ef4(mUnk_9bb8[0]);
                            func_0208e140(mUnk_9bb8[n], (s16) t, 19);
                            func_02029f5c(mUnk_9bd0[n],
                                          func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                        mUnk_9c30[mUnk_9c90 - 1]) == 0
                                              ? 1
                                              : 0);
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_9c90 + i) % 6;
                                t = func_02029ef4(mUnk_9bb8[i]);
                                func_0208e468(mUnk_9bb8[m], t, ((i + 1) % 6) * 30 + 49, 0, 10);
                                func_0208e020(mUnk_9bb8[m], 0);
                                if (n != m) {
                                    func_02029f5c(mUnk_9bd0[m],
                                                  func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                                mUnk_9c30[mUnk_9c90 + i]) == 0
                                                      ? 1
                                                      : 0);
                                }
                            }
                            mUnk_9c90--;
                        }
                    }
                    mUnk_9c91 = 1;
                    if (mUnk_9c0c != 0) {
                        OFFSET_PTR(Unk020737c8C, this, 0x8c)->vfunc_2(37);
                    }
                } else {
                    mUnk_9c84 = func_ov014_020fafd8(a, b);
                }
            }
            if (mUnk_9c84 != -1) {
                func_0208df44(mUnk_9bb8[(mUnk_9c90 + mUnk_9c84) % 6], 0, 0, 1, 0, 0);
                mUnk_9c8c = mUnk_9c30[mUnk_9c90 + mUnk_9c84];
                func_02019124(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], mUnk_9c8c);
                OFFSET_PTR(Unk020737c8C, this, 0x8c)->vfunc_2(29);
                mUnk_9c8a = 3;
            } else {
                if (func_ov014_020faf70(a, b) != 0) {
                    func_0208df44(mUnk_9be8, 0, 2, 1, 0, 0);
                    OFFSET_PTR(Unk020737c8C, this, 0x8c)->vfunc_2(32);
                    mUnk_9c8a = 5;
                }
            }
            break;
        case 3:
            if (mUnk_9bb8[(mUnk_9c90 + mUnk_9c84) % 6]->mUnk_64 == 0) {
                func_020201cc(this, 10);
                func_020201a8(this, 10);
                mUnk_9c8a = 4;
            }
            break;
        case 4:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    for (i = 0; i < 6; i++) {
                        func_0208e020(mUnk_9bb8[i], 1);
                        func_02029f5c(mUnk_9bd0[i], 1);
                    }
                    OFFSET_PTR(Unk020737c8C, this, 0x9bf4)->vfunc_1(1);
                    func_ov014_020fa3a0(mUnk_9c2c[mUnk_9c8c].mUnk_00);
                }
            }
            break;
        case 5:
            if (mUnk_9be8->mUnk_64 == 0) {
                func_020201cc(this, 10);
                func_020201a8(this, 10);
                func_v85(30);
                mUnk_9c8a = 6;
            }
            break;
        case 6:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    return data_020f18f8;
                }
            }
            break;
    }
    for (i = 0; i < 6; i++) {
        t = func_02029eec(mUnk_9bb8[i]);
        func_02029f10(mUnk_9bd0[i], func_02029ef4(mUnk_9bd0[i]), t);
    }
    return 0;
}
