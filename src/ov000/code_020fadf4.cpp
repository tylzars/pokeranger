#include "ov000/code_020fadf4.h"
#include "ov000/code_020fa3a0.h"
#include "ov000/code_020fc000.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_02074ad4.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208e938.h"
#include "main/code_0208ea0c.h"
#include "main/code_0208eb20.h"
#include "main/code_020147d4.h"
#include "main/code_0201950c.h"
#include "main/code_020200cc.h"
#include "main/code_020201f0.h"
#include "main/code_02020294.h"
#include "main/code_020202dc.h"
#include "main/code_02029e68.h"
#include "main/code_02097f74.h"
#include "main/code_02098a3c.h"
#include "main/code_02099b40.h"
#include "main/code_0209abc0.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020346f0.h"
#include "code_020c833c.h"
#include "code_020c39b8.h"
#include "registers.h"
#include "main/code_0209a3a8.h"
#include "ov000/code_020fcc28.h"
#include "ov000/code_020fb98c.h"
#include "ov000/code_020fc400.h"
#include "ov000/code_020fda54.h"
#include "main/code_02097160.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02001418.h"
#include "main/code_02085d20.h"

#pragma thumb on

s32 UnkStruct_020fb9a8::func_v2() {
    u32 r5 = func_02001af4(&data_020f1878->mUnk_1c);
    u16 r7 = data_020f1878->mUnk_1c.mUnk_02;
    u16 r8 = data_020f1878->mUnk_1c.mUnk_04;
    func_0208ea0c(&mUnk_1860);
    switch (mUnk_700c) {
        case 1:
            mUnk_6fb0 = func_02001d0c(data_020f187c);
            switch (mUnk_6fb0) {
                case 0: {
                    u16 *p;
                    if (mUnk_3ee0 != 0) {
                        p = func_02097f74(data_020f474c, 7, mUnk_3ee0);
                    } else {
                        p = func_02097f74(data_020f474c, 5, mUnk_3ee4);
                    }
                    if (mUnk_6fb4 == 0) {
                        mUnk_6fb4 = func_020b20e8(0x50);
                    }
                    MIi_CpuCopy16(p, mUnk_6fb4, 0x28);
                    data_020f474c->mUnk_20 = (u32) mUnk_6fb4;
                    mUnk_700c = 5;
                    break;
                }
                case 3:
                case 4:
                case 5:
                    mUnk_700c = 2;
                    break;
            }
            break;
        case 2:
            if (func_0202025c(this) == 0) {
                break;
            }
            data_ov000_02101ec0->func_ov000_020fc26c(0, 0x2d);
            func_ov000_020fab38(0);
            func_020200cc(this, 17);
            func_ov000_020fa3cc(1);
            func_ov000_020fa3b4(1);
            mUnk_7004 = 30;
            reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
            mUnk_700c = 3;
            func_020202dc(this, 30);
            func_02020294(this, 30);
            break;
        case 3:
            if (func_02020278(this) == 0) {
                break;
            }
            if (func_0202025c(this) == 0) {
                break;
            }
            if (mUnk_6fb0 == 4) {
                mUnk_185c = func_0209ac38(6, 0x012e0066, 0, 0, 0, 0);
            } else {
                mUnk_185c = func_0209ac38(6, 0x012e006e, 0, 0, 0, 0);
            }
            func_02099b40(mUnk_185c, 4);
            mUnk_7004 = 30;
            mUnk_700c = 4;
            break;
        case 4: {
            if (mUnk_7004 != 0) {
                mUnk_7004--;
                break;
            }
            if (mUnk_6fb0 == 4) {
                data_020f18c8->mUnk_14604 = 0;
                break;
            }
            if (func_0209ac08(6) != 0) {
                break;
            }
            func_0209abe0(6);
            if (func_02098a3c(data_020f4754, mUnk_185c) != 0) {
                UnkStruct_0209a610 *p = mUnk_185c;
                if (p != 0) {
                    p->UnkStruct_0209a610::~UnkStruct_0209a610();
                    func_020b20cc(p);
                }
            }
            func_020201f0(this, 30);
            func_02001d70(data_020f187c);
            mUnk_6fb0 = 7;
            mUnk_700c = 7;
            data_ov000_02101ec0->func_ov000_020fc26c(127, 0);
            func_ov000_020fca84(OFFSET_PTR(void, data_ov000_02101ec0, 0x12c));
            break;
        }
        case 5:
            if (mUnk_7050 != 0) {
                if (func_0202025c(this) != 0) {
                    func_ov000_020fab38(0);
                    func_ov000_020fa3cc(0);
                    func_ov000_020fa3b4(0);
                    mUnk_700c = 6;
                    func_02020294(this, 30);
                }
            } else {
                func_ov000_020fab38(1);
                func_ov000_020fa448();
                func_ov000_020fa414(0);
                func_ov000_020fa3e4(0);
                func_02020294(this, 30);
                mUnk_700c = 8;
            }
            func_020200cc(this, 30);
            break;
        case 6:
            if (mUnk_7009 != 0) {
                mUnk_7009--;
                if (mUnk_7009 == 0) {
                    if (mUnk_6ff4 != 0) {
                        if (func_02029e68(mUnk_6ff4) == 1) {
                            func_ov000_020fa3cc(0);
                            mUnk_7009 = 60;
                        } else {
                            func_ov000_020fa3cc(1);
                            mUnk_7009 = 30;
                        }
                    }
                }
            }
            if (mUnk_7004 != 0) {
                mUnk_7004--;
                break;
            }
            r5 &= 0x4001;
            if (r5 == 0) {
                break;
            }
            if (mUnk_6fb0 == 0) {
                mUnk_700c = 11;
                mUnk_0004.func_v2(33);
                func_02020214(this, 30);
                func_020201f0(this, 30);
                data_ov000_02101ec0->func_ov000_020fc26c(0, 0x2d);
            } else {
                mUnk_700c = 7;
                mUnk_0004.func_v2(33);
                func_02020214(this, 30);
                func_020201f0(this, 30);
            }
            break;
        case 7:
            if (func_02020278(this) == 0) {
                break;
            }
            if (func_0202025c(this) == 0) {
                break;
            }
            func_ov000_020fab38(1);
            func_ov000_020fa448();
            func_ov000_020fa3cc(1);
            func_ov000_020fa3b4(1);
            func_ov000_020fa414(0);
            func_ov000_020fa3e4(0);
            mUnk_7004 = 30;
            reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
            mUnk_700c = 8;
            func_020202dc(this, 30);
            func_02020294(this, 30);
            mUnk_7006 = 0x4b0;
            func_020200cc(this, 30);
            break;
        case 8: {
            if (func_02020278(this) == 0) {
                break;
            }
            if (func_0202025c(this) == 0) {
                break;
            }
            if (mUnk_7004 != 0) {
                mUnk_7004--;
                break;
            }
            mUnk_7006--;
            if (mUnk_7006 == 0) {
                mUnk_700c = 9;
                func_02020214(this, 30);
                func_020201f0(this, 30);
            }
            r5 &= 0x4000;
            if ((u16) r5 == 0) {
                break;
            }
            s32 i;
            for (i = 0; i < 4; i++) {
                if (mUnk_184c[i] != 0 && ((UnkStruct_021017fc *) mUnk_184c[i])->func_ov000_020fc9e4(r7, r8) != 0) {
                    mUnk_700b = mUnk_184c[i]->mUnk_108;
                    func_ov000_020fac28(i, 1);
                    Unk020fa3a0B *row = &data_ov000_02101104[mUnk_700a][i];
                    u32 a = row->mUnk_04;
                    if (a != 0 || row->mUnk_08 != 0) {
                        u32 b = row->mUnk_08;
                        reg_G2S_DB_WIN0H = 255;
                        reg_G2S_DB_WIN0V = ((a << 8) & 0xff00) | (b & 255);
                        u32 w = (reg_G2S_DB_WININ & ~0x3f) | 0x1f;
                        reg_G2S_DB_WININ = w | 0x20;
                        reg_G2S_DB_WINOUT = (reg_G2S_DB_WINOUT & ~0x3f) | 0x1f;
                        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffff1fff) | 0x2000;
                        G2x_SetBlendBrightness_(&reg_G2S_DB_BLDCNT, 16, -8);
                    }
                }
            }
            if (mUnk_700b == 0) {
                break;
            }
            mUnk_700c = 10;
            mUnk_0004.func_v2(33);
            switch (mUnk_700b) {
                case 2:
                    if (mUnk_700a == 1 || mUnk_700a == 3) {
                        func_0208cca4(this, 0, 1, 30, 0);
                        mUnk_700c = 21;
                        break;
                    }
                case 1:
                case 4:
                    func_ov000_020fca7c(OFFSET_PTR(void, data_ov000_02101ec0, 0x12c), 60);
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    break;
                case 3:
                    func_0208cca4(this, 0, 1, 30, 0);
                    break;
            }
            break;
        }
        case 9:
            if (func_02020278(this) == 0) {
                break;
            }
            if (func_0202025c(this) == 0) {
                break;
            }
            func_ov000_020fab38(0);
            func_ov000_020fa3cc(0);
            func_ov000_020fa3b4(0);
            func_ov000_020fa414(1);
            func_ov000_020fa3e4(1);
            reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
            mUnk_700c = 6;
            func_020202dc(this, 30);
            func_02020294(this, 30);
            mUnk_7009 = 60;
            mUnk_7004 = 30;
            break;
        case 10:
            if (func_0202025c(this) == 0) {
                break;
            }
            if (mUnk_700b == 3) {
                return 21;
            }
            return 26;
        case 11:
            if (func_02020278(this) == 0) {
                break;
            }
            if (func_0202025c(this) == 0) {
                break;
            }
            func_020200cc(this, 19);
            func_ov000_020fa3cc(1);
            func_ov000_020fa3b4(1);
            mUnk_7004 = 30;
            reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
            mUnk_700c = 12;
            func_020202dc(this, 30);
            func_02020294(this, 30);
            break;
        case 12:
            if (func_02020278(this) == 0) {
                break;
            }
            if (func_0202025c(this) == 0) {
                break;
            }
            if (func_0208e8e8(&mUnk_1860) != 0) {
                break;
            }
            mUnk_185c = func_0209ac38(6, 0x012e002f, 0, 0, 0, 0);
            func_02099b40(mUnk_185c, 4);
            mUnk_700c = 13;
            break;
        case 13:
            if (func_0209ac08(6) == 0) {
                break;
            }
            func_0208ee58(&mUnk_1860, 15, 128, 96, 30, 0);
            mUnk_700c = 14;
            break;
        case 14: {
            s32 t = func_v9(r7, r8);
            switch (t) {
                case 14:
                    mUnk_0004.func_v2(36);
                    func_0208e938(&mUnk_1860, (s8) (u8) t, 6, 6, 2, 10, 5);
                    mUnk_700c = 15;
                    func_0209abe0(6);
                    if (func_02098a3c(data_020f4754, mUnk_185c) != 0) {
                        UnkStruct_0209a610 *p = mUnk_185c;
                        if (p != 0) {
                            p->UnkStruct_0209a610::~UnkStruct_0209a610();
                            func_020b20cc(p);
                        }
                    }
                    break;
                case 15:
                    mUnk_0004.func_v2(37);
                    func_0208e938(&mUnk_1860, (s8) (u8) t, 6, 6, 2, 10, 5);
                    mUnk_700c = 17;
                    func_0209abe0(6);
                    if (func_02098a3c(data_020f4754, mUnk_185c) != 0) {
                        UnkStruct_0209a610 *p = mUnk_185c;
                        if (p != 0) {
                            p->UnkStruct_0209a610::~UnkStruct_0209a610();
                            func_020b20cc(p);
                        }
                    }
            }
            break;
        }
        case 15:
            if (func_0208e8e8(&mUnk_1860) != 0) {
                break;
            }
            func_ov000_020fca7c(OFFSET_PTR(void, data_ov000_02101ec0, 0x12c), 60);
            func_02020214(this, 60);
            func_020201f0(this, 60);
            mUnk_700c = 16;
            break;
        case 16:
            if (func_02020278(this) == 0) {
                break;
            }
            if (func_0202025c(this) == 0) {
                break;
            }
            func_02019d14(data_020f18ac, OFFSET_PTR(Unk02014c24, this, 0x3edc));
            func_02001d70(data_020f187c);
            mUnk_700b = 1;
            mUnk_700c = 10;
            break;
        case 17:
            if (func_0208e8e8(&mUnk_1860) != 0) {
                break;
            }
            mUnk_185c = func_0209ac38(6, 0x012e0031, 0, 0, 0, 0);
            func_02099b40(mUnk_185c, 4);
            mUnk_700c = 18;
            break;
        case 18:
            if (func_0209ac08(6) == 0) {
                break;
            }
            func_0208ee58(&mUnk_1860, 15, 128, 96, 30, 0);
            mUnk_700c = 19;
            break;
        case 19: {
            s32 t = func_v9(r7, r8);
            switch (t) {
                case 14:
                    mUnk_0004.func_v2(36);
                    func_0208e938(&mUnk_1860, (s8) (u8) t, 6, 6, 2, 10, 5);
                    mUnk_700c = 20;
                    func_0209abe0(6);
                    if (func_02098a3c(data_020f4754, mUnk_185c) != 0) {
                        UnkStruct_0209a610 *p = mUnk_185c;
                        if (p != 0) {
                            p->UnkStruct_0209a610::~UnkStruct_0209a610();
                            func_020b20cc(p);
                        }
                    }
                    break;
                case 15:
                    mUnk_0004.func_v2(37);
                    func_0208e938(&mUnk_1860, (s8) (u8) t, 6, 6, 2, 10, 5);
                    mUnk_700c = 12;
                    func_0209abe0(6);
                    if (func_02098a3c(data_020f4754, mUnk_185c) != 0) {
                        UnkStruct_0209a610 *p = mUnk_185c;
                        if (p != 0) {
                            p->UnkStruct_0209a610::~UnkStruct_0209a610();
                            func_020b20cc(p);
                        }
                    }
            }
            break;
        }
        case 20:
            if (func_0208e8e8(&mUnk_1860) != 0) {
                break;
            }
            mUnk_700c = 7;
            func_020201f0(this, 30);
            func_02001d70(data_020f187c);
            mUnk_6fb0 = 7;
            data_ov000_02101ec0->func_ov000_020fc26c(127, 0);
            func_ov000_020fca84(OFFSET_PTR(void, data_ov000_02101ec0, 0x12c));
            break;
        case 21:
            if (func_02020278(this) == 0) {
                break;
            }
            if (func_0202025c(this) == 0) {
                break;
            }
            mUnk_700c = 22;
            func_020202dc(this, 30);
            func_02020294(this, 30);
            func_020200cc(this, 1);
            if (func_02015338(data_020f18ac) != 0) {
                mUnk_185c = func_0209ac38(6, 0x00d4008d, 0, 0, 0, 0);
            } else {
                mUnk_185c = func_0209ac38(6, 0x00d4008b, 0, 0, 0, 0);
            }
            func_02099b40(mUnk_185c, 4);
            break;
        case 22:
            if (func_02020278(this) != 0 && func_0202025c(this) != 0) {
                mUnk_700c = 23;
            }
        case 23:
            if (func_0209ac08(6) != 0) {
                break;
            }
            r5 &= 0x4000;
            if ((u16) r5 == 0) {
                break;
            }
            mUnk_700c = 10;
            mUnk_700b = 2;
            func_ov000_020fca7c(OFFSET_PTR(void, data_ov000_02101ec0, 0x12c), 60);
            func_02020214(this, 60);
            func_020201f0(this, 60);
            break;
    }
    return 30;
}

#pragma thumb off
