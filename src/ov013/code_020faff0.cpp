#include "ov013/code_020faff0.h"
#include "ov013/code_020fa000.h"
#include "ov013/code_02101000.h"
#include "ov013/code_02102000.h"
#include "ov013/unk_02107000.h"
#include "main/code_02097f4c.h"
#include "main/code_0208de18.h"
#include "main/code_0208e140.h"
#include "main/code_0208e160.h"
#include "main/code_0208fc40.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_020147d4.h"
#include "main/code_020201f0.h"
#include "main/code_02073eb8.h"
#include "main/code_020346f0.h"
#include "main/code_02098a3c.h"
#include "main/code_0209abc0.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "registers.h"
#include "code_020c39b8.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02102fd0.h"
#include "ov013/code_020ffa38.h"
#include "main/code_02047210.h"
#include "main/code_020519cc.h"
#include "main/code_02007bc4.h"
#include "main/code_02001418.h"
#include "main/code_02085d20.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "main/code_02006e80.h"
#include "main/code_0208e6f4.h"
#include "main/code_0208e8bc.h"
#include "main/code_0201950c.h"
#include "main/code_0201dba4.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"
#include "main/code_02092d04.h"
#include "main/code_020a2fb4.h"
#include "ov015/code_02108400.h"
#include "ov013/code_020fa598.h"
#include "ov013/code_02106228.h"
#include "ov015/code_02108000.h"
#include "main/code_020b0aa8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0209ade8.h"
#include "ov013/code_021019e4.h"
#include "ov013/code_020faeec.h"
#include "main/code_020202dc.h"
#include "ov013/code_02102e28.h"
#include "code_020c833c.h"
#include "ov015/code_0210a354.h"
#include "main/code_0208eb20.h"
#include "main/code_0208e938.h"
#include "main/code_0208f5ec.h"
#include "ov013/code_02104588.h"

#pragma thumb on
UnkStruct_0201e8d0B *ModeCommu::func_ov013_020ff10c(s32 b, s32 c) {
    s32 i;
    switch (mUnk_bd6e) {
        case 0:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    data_020f18c8->mUnk_14605 = 0;
                    data_020f18c8->mUnk_14604 = 0;
                    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0, 16, 16);
                    mUnk_bd6b = 0;
                    if (mUnk_bd90 != 0) {
                        s32 z = 0;
                        s32 y = 0;
                        func_ov013_02102278();
                        for (i = 0; i < 2; i++) {
                            s32 k = i * 56;
                            func_0208e140(mUnk_b5d8[i], 0x80, (s16) (k - 52));
                            func_0208e468(mUnk_b5d8[i], 0x80, k + 60, z, 8);
                            func_0208e020(mUnk_b5d8[i], y);
                        }
                    } else {
                        s32 z = 0;
                        s32 y = 0;
                        func_ov013_021023dc();
                        for (i = 0; i < 2; i++) {
                            if (mUnk_b5d8[i] != 0) {
                                s32 k = i * 56;
                                func_0208e140(mUnk_b5d8[i], 0x80, (s16) (k - 52));
                                func_0208e468(mUnk_b5d8[i], 0x80, k + 60, z, 8);
                                func_0208e020(mUnk_b5d8[i], y);
                            }
                        }
                    }
                    if (mUnk_bda1 == 0) {
                        func_0208df34(mUnk_b5d8[0], 1);
                    }
                    func_ov013_02101878(0x00d50015);
                    func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50004));
                    mUnk_bd6e = 1;
                }
            }
            break;
        case 1:
            for (i = 0; i < 3; i++) {
                CursorObjBase *p = mUnk_b5d8[i];
                if (p != 0) {
                    if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                        break;
                    }
                }
            }
            if (i == 3) {
                mUnk_bd6e = 4;
                mUnk_bd60 = 0;
            }
            break;
        case 4:
            if (mUnk_bd60 != 0) {
                mUnk_bd60 -= 1;
            }
            if (mUnk_bda2 == 0) {
                if (func_02015280(data_020f18ac)) {
                    if (func_02015244(data_020f18ac) == 0) {
                        if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x520) == 0x520) {
                            func_020152f4(data_020f18ac, 1);
                            mUnk_bda2 = 1;
                            mUnk_009c.func_v2(0x86);
                            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50028));
                            func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                            func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d50053));
                            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
                            mUnk_bd6e = 5;
                        }
                    }
                }
            }
            mUnk_bd5c = func_ov013_020ffa98(b, c);
            if (mUnk_bd5c != -1) {
                if (mUnk_bd5c == 0 && mUnk_bda1 == 0) {
                    if (mUnk_bd60 == 0) {
                        func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50047));
                        mUnk_008c.func_v2(0x20);
                        mUnk_bd60 = 90;
                    }
                } else {
                    func_0208df44(mUnk_b5d8[mUnk_bd5c], 0, 2, 2, 0, 0);
                    mUnk_bd6e = 8;
                    mUnk_008c.func_v2(29);
                    if (mUnk_bd5c == 1) {
                        mUnk_b678.func_ov013_02106840(10);
                        mUnk_bd6b = 16;
                    } else if (mUnk_bd5c == 2) {
                        mUnk_b678.func_ov013_02106840(10);
                        mUnk_bd6b = 16;
                    }
                }
            } else if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            }
            break;
        case 8:
            if (mUnk_b5d8[mUnk_bd5c]->mUnk_64 == 0) {
                s32 z = 0;
                if (mUnk_bd90 != 0) {
                    for (i = 0; i < 2; i++) {
                        if (mUnk_b5d8[i] != 0) {
                            func_0208e468(mUnk_b5d8[i], 0x80, i * 56 + 172, z, 8);
                        }
                    }
                } else {
                    for (i = 0; i < 2; i++) {
                        if (mUnk_b5d8[i] != 0) {
                            func_0208e468(mUnk_b5d8[i], 0x80, i * 56 + 172, z, 8);
                        }
                    }
                }
                mUnk_bd6e = 9;
            }
            break;
        case 9: {
            s32 t = 1;
            for (i = 0; i < 3; i++) {
                CursorObjBase *p = mUnk_b5d8[i];
                if (p != 0) {
                    if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                        break;
                    }
                    func_0208e020(p, t);
                }
            }
            if (i == 3) {
                func_ov013_02101b18();
                if (mUnk_bd90 != 0) {
                    switch (mUnk_bd5c) {
                        case 0:
                            func_ov013_020fafb4(1);
                            break;
                        case 1:
                            func_ov013_020fafb4(11);
                            break;
                    }
                } else {
                    switch (mUnk_bd5c) {
                        case 0:
                            func_ov013_020fafb4(1);
                            break;
                        case 1:
                            func_ov013_020fafb4(16);
                            break;
                    }
                }
            }
            break;
        }
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                func_02020214(this, 60);
                func_020201f0(this, 60);
                func_v85(60);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    return data_020f18fc;
                }
            }
            break;
        case 5:
            if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                mUnk_bd6e = 12;
            }
            break;
        case 12:
            data_020f4754->mUnk_30 = 0x20;
            mUnk_627c = func_0209accc(7);
            func_02099b40(mUnk_627c, 2);
            func_02099e20(mUnk_627c, 0x012e0016);
            mUnk_bd6e = 13;
            mUnk_bd9c = 0;
            mUnk_bda0 = 0;
            break;
        case 13: {
            s32 s;
            if (mUnk_bda0 != 0) {
                s = func_02001d0c(data_020f187c);
                if (s == 0) {
                    mUnk_bda0 = 0;
                }
            }
            if (mUnk_bda0 == 0) {
                mUnk_bd98 = (Unk020f18ac *) ::operator new(0x260c);
                func_0201579c(data_020f18ac, mUnk_bd98);
                s = func_02001dd8(data_020f187c, mUnk_bd98, 0x260c, 0, 0);
                mUnk_bd6e = 14;
            }
            switch (s) {
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        }
        case 14:
            switch (func_02001d0c(data_020f187c)) {
                case 0:
                    mUnk_627c->mUnk_4d |= 7;
                    if (func_02098a3c(data_020f4754, mUnk_627c)) {
                        delete mUnk_627c;
                    }
                    if (mUnk_bd98 != 0) {
                        ::operator delete(mUnk_bd98);
                        mUnk_bd98 = 0;
                    }
                    mUnk_bd6e = 15;
                    break;
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        case 15:
            func_ov013_02102fd0(0x00d50054);
            mUnk_bd6e = 16;
            break;
        case 16:
            if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                mUnk_008c.func_v2(0x20);
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                for (i = 0; i < 2; i++) {
                    if (mUnk_b5d8[i] != 0) {
                        func_0208e468(mUnk_b5d8[i], 0x80, i * 56 + 172, 0, 8);
                    }
                }
                mUnk_bd6e = 17;
            }
            break;
        case 17: {
            s32 t = 1;
            for (i = 0; i < 3; i++) {
                CursorObjBase *p = mUnk_b5d8[i];
                if (p != 0) {
                    if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                        break;
                    }
                    func_0208e020(p, t);
                }
            }
            if (i == 3) {
                func_ov013_02101b18();
                func_ov013_020fafb4(0);
            }
            break;
        }
    }
    func_02098b48(&mUnk_6210);
    return 0;
}
#pragma thumb off
#pragma thumb on

#pragma thumb on
UnkStruct_0201e8d0B *ModeCommu::func_ov013_020feab8(s32 b, s32 c) {
    s32 d = 1;
    if (mUnk_b5b0 != 0) {
        func_0208e6f4(mUnk_b5b0);
    }
    switch (mUnk_bd6e) {
        case 0: {
            s32 i;
            s32 e = 0;
            s32 f = -0x56;
            s32 g = 0;
            if (mUnk_b5b0 == 0) {
                mUnk_b5b0 = new UnkStruct_0208e818B;
                func_0208e818(mUnk_b5b0, (s32) data_ov013_02107f2c);
                func_02029f10(&mUnk_b5b0->mUnk_0e00, 24, -0x20);
                func_02029f5c(&mUnk_b5b0->mUnk_0e00, 0);
                func_0208e6e0(mUnk_b5b0, 22, 21);
            }
            func_ov013_02102c84(1);
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50005));
            if (mUnk_bd30 == 0) {
                mUnk_bd30 = (u16 **) func_020b20e8(0x1c);
            }
            mUnk_bd78 = 0;
            for (i = 0; i < 7; i++) {
                s32 h = i + 0x1039;
                if (func_02015550(data_020f18ac, h)) {
                    mUnk_bd30[mUnk_bd78] = func_02015408(data_020f18ac, h);
                    mUnk_bd34[mUnk_bd78] = i;
                    mUnk_bd78 += 1;
                }
            }
            func_ov013_020fabac(mUnk_bd78, mUnk_bd30);
            for (i = 0; i < 5; i++) {
                if (func_02015500(data_020f18ac, mUnk_bd34[i] + 0x1039)) {
                    func_02029f5c(mUnk_b604[i], e);
                } else {
                    func_02029f5c(mUnk_b604[i], 1);
                }
                func_0208e448(mUnk_b5e4[i], mUnk_b604[i], f, g);
                if (!func_02019824(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]])) {
                    func_0208df34(mUnk_b5e4[i], 1);
                }
            }
            mUnk_bd6e = 1;
            break;
        }
        case 1: {
            s32 i;
            for (i = 0; i < 4; i++) {
                CursorObjBase *p = mUnk_b5e4[i];
                if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                    d = 0;
                }
            }
            if (d == 1) {
                mUnk_bd6e = 4;
            }
            break;
        }
        case 3: {
            UnkStruct_0208e818 *p;
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 4;
                mUnk_bd60 = 0;
                mUnk_b5b0->mUnk_0e4c = 4;
                p = mUnk_b5b0;
                p->mUnk_0e50 = 8;
                p->mUnk_0e52 = 0;
                mUnk_bd69 = 1;
            }
            break;
        }
        case 4:
            if (mUnk_bd60 != 0) {
                mUnk_bd60 -= 1;
            }
            func_ov013_020fa848(b, c, mUnk_bd30);
            if (mUnk_bd5c != -1) {
                if (func_02019824(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]])) {
                    UnkStruct_0208e818 *p;
                    s32 r = (mUnk_bd7c + mUnk_bd5c) % 5;
                    func_0208df44(mUnk_b5e4[r], 0, 2, 2, 0, 0);
                    mUnk_008c.func_v2(0x23);
                    func_ov013_021000f4(mUnk_bd34[mUnk_bd7c + mUnk_bd5c]);
                    func_ov013_020fa788(mUnk_bd34[mUnk_bd7c + mUnk_bd5c]);
                    mUnk_b5b0->mUnk_0e4c = 3;
                    p = mUnk_b5b0;
                    p->mUnk_0e50 = 8;
                    p->mUnk_0e52 = 0;
                    mUnk_bd69 = 2;
                    mUnk_bd6e = 8;
                } else if (mUnk_bd60 == 0) {
                    func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50048));
                    mUnk_008c.func_v2(0x20);
                    mUnk_bd60 = 90;
                }
            } else if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            }
            break;
        case 8: {
            s32 r = (mUnk_bd7c + mUnk_bd5c) % 5;
            if (mUnk_b5e4[r]->mUnk_64 == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000c));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                mUnk_bd6e = 9;
            }
            break;
        }
        case 9:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    func_v85(60);
                    mUnk_bd6e = 21;
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                s32 i;
                s32 h = 4;
                s32 z = 0;
                if ((u32) mUnk_bd78 < 5) {
                    h = mUnk_bd78;
                }
                for (i = 0; i < h; i++) {
                    s32 v = func_02029ef4(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], v, i * 28 + 156, z, 8);
                }
                func_0208e020(mUnk_b5e4[(mUnk_bd7c + 4) % 5], 1);
                mUnk_b648.func_v1(1);
                mUnk_bd6e = 11;
            }
            break;
        case 11: {
            s32 i = 0;
            s32 h = mUnk_bd7c;
            s32 z = 0;
            for (; i < 4; i++) {
                CursorObjBase *p = mUnk_b5e4[(h + i) % 5];
                if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                    d = z;
                }
            }
            if (d == 1) {
                for (i = 0; i < 5; i++) {
                    func_0208e448(mUnk_b5e4[i], 0, 0, 0);
                    func_0208e020(mUnk_b5e4[i], 1);
                    func_02029f5c(mUnk_b604[i], 1);
                }
                func_ov013_02101adc();
                func_ov013_020fa788(-1);
                if (mUnk_bd30 != 0) {
                    func_020b20b0(mUnk_bd30);
                    mUnk_bd30 = 0;
                }
                if (mUnk_b5b0 != 0) {
                    delete mUnk_b5b0;
                    mUnk_b5b0 = 0;
                }
                func_ov013_020fafb4(0);
            }
            break;
        }
        case 21:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    func_0201e320(data_020f18c8, mUnk_bd34[mUnk_bd7c + mUnk_bd5c] + 0x1039);
                    return data_020f18f8;
                }
            }
            break;
    }
    return 0;
}
#pragma thumb off
#pragma thumb on

#pragma thumb on
UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fe7e4(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd6e = 1;
            break;
        case 1:
            if (func_ov015_021086a8((u8 *) mUnk_bc48, func_ov013_02106f20, (u32) mUnk_bc44) == 0) {
                func_ov013_020faf98(0);
                func_ov015_02108784();
            } else {
                mUnk_009c.func_v2(0x85);
                func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50006));
                func_ov013_02101878(0xd50016);
                func_02029f10(mUnk_b618, 0xf0, 0xb4);
                mUnk_b618->mUnk_4c = 0;
                mUnk_b618->func_ov013_02106eb8(1);
                mUnk_b678.func_ov013_02106840(4);
                mUnk_bd6e = 4;
            }
            break;
        case 3:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            } else if (mUnk_bd60 == 0) {
                if (mUnk_bc3c == 2 || mUnk_bc3c == 4) {
                    if (func_ov015_02108400()) {
                        func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50007));
                        mUnk_b678.func_ov013_02106840(5);
                        mUnk_b688.func_ov013_02105e08(0);
                        mUnk_bd60 = 60;
                        mUnk_009c.func_v2(0x86);
                    }
                } else if (mUnk_bc3c == 5) {
                    func_ov013_020faf98(0);
                    mUnk_b618->func_ov013_02106eb8(0);
                    mUnk_009c.func_v4(0);
                    func_ov015_02108784();
                }
            } else if ((s8) mUnk_b678.mUnk_04[0]->mUnk_2e8 == 5 && (s8) mUnk_b678.mUnk_04[1]->mUnk_2e8 == 5) {
                mUnk_bd60--;
                if (mUnk_bd60 == 0) {
                    func_ov013_020fafb4(3);
                }
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(func_02097f74(data_020f474c, 0x11, 0xd5000e));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    func_v85(60);
                    mUnk_009c.func_v4(0);
                    mUnk_bd6e = 21;
                    mUnk_b618->func_ov013_02106eb8(0);
                    func_ov015_02108784();
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}
#pragma thumb off
#pragma thumb on

#pragma thumb on
UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fe45c(s32 b, s32 c) {
    u8 *p = func_ov015_02108400();
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd6e = 4;
            func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
            func_ov013_021009ac((u16 *) (p + 0x2c));
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50008));
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            func_ov013_02101ff8(0x00d50018, 0x80, 0x68, 0);
            break;
        case 3:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                if (p != 0) {
                    func_ov013_021009ac((u16 *) (p + 0x2c));
                }
                func_0208e020(mUnk_b5f8, 0);
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                if (func_0208fd3c(mUnk_b5f8, b, c)) {
                    func_0208df44(mUnk_b5f8, 0, 2, 1, 0, 0);
                    mUnk_008c.func_v2(29);
                    mUnk_bd6e = 5;
                }
            }
            break;
        case 5:
            if (mUnk_b5f8->mUnk_64 == 0) {
                func_0208e020(mUnk_b5f8, 1);
                if (func_02015550(data_020f18ac, func_ov013_020fa55c((p + 4)) + 0x1039)) {
                    func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                    func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d50013));
                    func_ov013_020fade4(1, 24, 49, 232, 134);
                    mUnk_bd6e = 6;
                } else {
                    mUnk_bd6e = 9;
                }
            }
            break;
        case 6:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 1) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    func_v85(60);
                    mUnk_bd6e = 21;
                    mUnk_b618->func_ov013_02106eb8(0);
                    func_ov015_02108784();
                } else {
                    mUnk_bd6e = 9;
                }
            }
            break;
        case 9:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 9;
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                func_0208e020(mUnk_b5f8, 1);
                func_ov013_020fafb4(4);
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                func_0208e020(mUnk_b5f8, 1);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    func_v85(60);
                    mUnk_bd6e = 21;
                    mUnk_b618->func_ov013_02106eb8(0);
                    func_ov015_02108784();
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fe158(s32 b, s32 c) {
    if (mUnk_bc40 != 0) {
        mUnk_bc40 -= 1;
    }
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bc40 = 0x1c20;
            mUnk_bd6e = 4;
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50009));
            mUnk_b688.func_ov013_02105de4(1);
            mUnk_b678.func_ov013_02106840(7);
            mUnk_bd70 = 0;
            mUnk_bd60 = 15;
            mUnk_009c.func_v2(0x87);
            break;
        case 3:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            } else {
                s32 n = func_ov015_021084a4() * 7 / func_ov015_02108490();
                if (mUnk_bd60 != 0) {
                    mUnk_bd60 -= 1;
                } else if (mUnk_bd70 < n) {
                    mUnk_bd70 += 1;
                    mUnk_bd60 = 15;
                    mUnk_b688.mUnk_00.func_ov013_02105d88(0, mUnk_bd70);
                }
                if (mUnk_bd70 == 7 && mUnk_bc3c == 4) {
                    Unk020b0aa8A s;
                    mUnk_bc4c = func_ov015_0210847c();
                    mUnk_b618->func_ov013_02106eb8(0);
                    func_020b0bdc(&s, mUnk_bc48, mUnk_bc4c);
                    if (func_020b0b0c(&s) && func_ov015_02108440()) {
                        func_ov013_020fa500((Unk020fa500B *) func_020b0b58(&s, 0));
                        func_ov015_02108784();
                        func_ov013_020fafb4(7);
                    } else {
                        mUnk_009c.func_v4(0);
                        func_ov015_02108784();
                        func_ov013_020faf98(1);
                    }
                } else if (mUnk_bc3c == 5 || mUnk_bc40 == 0) {
                    func_ov013_020faf98(0);
                    mUnk_b618->func_ov013_02106eb8(0);
                    mUnk_009c.func_v4(0);
                    func_ov015_02108784();
                } else if (n < 7 && func_ov015_0210842c() <= 1) {
                    func_ov013_020fafb4(8);
                }
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    mUnk_009c.func_v4(0);
                    func_v85(60);
                    mUnk_bd6e = 21;
                    mUnk_b618->func_ov013_02106eb8(0);
                    func_ov015_02108784();
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fdcec(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0: {
            Unk020b0aa8A s;
            Unk020b4f84 t;
            mUnk_bc50 = func_0209ade8(mUnk_bc48, 0);
            if (mUnk_bc50 == 0) {
                func_ov013_020faf98(0);
                break;
            }
            func_020b0bdc(&s, mUnk_bc48, mUnk_bc4c);
            if (func_020b0b0c(&s)) {
                Unk020b0aa8B *p = (Unk020b0aa8B *) func_020b0b58(&s, 0);
                u8 *q = func_020b0b58(&s, 0) + p->mUnk_10;
                s32 r = p->mUnk_14;
                u16 *u;
                s32 i;
                func_020b5124(&t);
                func_020b5148(&t, q, r);
                mUnk_bd54 =
                    func_02015550(data_020f18ac, func_ov013_020fa55c(func_020b4fb0(&t, data_ov013_02107ea0)) + 0x1039);
                u = func_020b0b28(&s);
                for (i = 0;; i++) {
                    mUnk_bc66[i] = u[i];
                    if (mUnk_bc66[i] == 0) {
                        break;
                    }
                }
            } else {
                func_ov013_020faf98(0);
                break;
            }
            mUnk_b678.func_ov013_02106840(5);
            mUnk_b688.func_ov013_02105e08(0);
            func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
            func_ov013_021009ac(mUnk_bc66);
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50008));
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            func_ov013_02101ff8(0x00d50018, 0x80, 0x68, 0);
            mUnk_bd6e = 1;
            break;
        }
        case 1:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    data_020f18c8->mUnk_14605 = 0;
                    data_020f18c8->mUnk_14604 = 0;
                    mUnk_bd6e = 4;
                }
            }
            break;
        case 3:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(mUnk_bc66);
                func_0208e020(mUnk_b5f8, 0);
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                if (func_0208fd3c(mUnk_b5f8, b, c)) {
                    func_0208df44(mUnk_b5f8, 0, 2, 1, 0, 0);
                    mUnk_008c.func_v2(29);
                    mUnk_bd6e = 5;
                }
            }
            break;
        case 5:
            if (mUnk_b5f8->mUnk_64 == 0) {
                func_0208e020(mUnk_b5f8, 1);
                if (mUnk_bd54 != 0) {
                    func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d50013));
                    func_ov013_020fade4(1, 24, 49, 232, 134);
                    mUnk_bd6e = 6;
                } else {
                    mUnk_bd6e = 9;
                }
            }
            break;
        case 6:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 1) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    func_v85(60);
                    mUnk_bd6e = 21;
                } else {
                    mUnk_bd6e = 9;
                }
            }
            break;
        case 9:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 9;
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                func_0208e020(mUnk_b5f8, 1);
                if (func_0209ade8(mUnk_bc48, 0)) {
                    func_ov013_020fafb4(6);
                } else {
                    func_ov013_020faf98(0);
                }
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                func_0208e020(mUnk_b5f8, 1);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    func_v85(60);
                    mUnk_bd6e = 21;
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fdb10(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd6e = 4;
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50009));
            mUnk_b688.func_ov013_02105de4(1);
            mUnk_b678.func_ov013_02106840(7);
            mUnk_bd70 = 0;
            mUnk_bd60 = 15;
            mUnk_009c.func_v2(0x87);
            break;
        case 3:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c) == 0) {
                if (mUnk_bd60 != 0) {
                    mUnk_bd60 -= 1;
                    if (mUnk_bd60 == 0) {
                        mUnk_bd60 = 15;
                        mUnk_bd70 += 1;
                        mUnk_b688.mUnk_00.func_ov013_02105d88(0, mUnk_bd70);
                    }
                }
                if (mUnk_bc50 == 0) {
                    func_ov013_020faf98(0);
                } else if (mUnk_bd70 == 7) {
                    func_ov013_020fafb4(7);
                }
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    func_v85(60);
                    mUnk_bd6e = 21;
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

static inline void func_ov013_020fd7b0_inline(s32 a, BOOL b) {
    u32 t = (reg_G2_WININ & ~0x3f) | a;
    if (b) {
        t |= 0x20;
    }
    reg_G2_WININ = t;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fd7b0(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            mUnk_008c.func_v2(0x88);
            mUnk_b678.func_ov013_02106840(8);
            mUnk_b688.func_ov013_02105de4(0);
            mUnk_b688.mUnk_00.func_ov013_02105d88(1, 0);
            func_ov013_02101878(0x00d50017);
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5000b));
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            func_ov013_020fd7b0_inline(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            mUnk_bd60 = 120;
            mUnk_bd6e = 12;
            break;
        case 12:
            if (mUnk_bd60 != 0) {
                mUnk_bd60 -= 1;
            } else {
                data_020f4754->mUnk_30 = 0x20;
                mUnk_627c = func_0209accc(7);
                func_02099b40(mUnk_627c, 2);
                func_02099e20(mUnk_627c, 0x012e0016);
                mUnk_bd6e = 13;
                mUnk_bd9c = 0;
                mUnk_bda0 = 0;
            }
            break;
        case 13: {
            s32 s;
            if (mUnk_bda0 != 0) {
                s = func_02001d0c(data_020f187c);
                if (s == 0) {
                    mUnk_bda0 = 0;
                }
            }
            if (mUnk_bda0 == 0) {
                Unk020b0aa8A t;
                func_020b0bdc(&t, mUnk_bc48, mUnk_bc4c);
                if (mUnk_bd9c != func_020b0bb0(&t)) {
                    Unk020f18ac *g = data_020f18ac;
                    Unk020f187c *h;
                    func_020155c8(g, (Unk020155c8 *) func_020b0b58(&t, mUnk_bd9c));
                    h = data_020f187c;
                    s = func_02001d80(h, func_020b0b58(&t, mUnk_bd9c), func_020b0b78(&t, mUnk_bd9c),
                                      func_020b0b3c(&t, mUnk_bd9c));
                    mUnk_bd9c += 1;
                } else {
                    mUnk_bd98 = (Unk020f18ac *) ::operator new(0x260c);
                    func_0201579c(data_020f18ac, mUnk_bd98);
                    s = func_02001dd8(data_020f187c, mUnk_bd98, 0x260c, 0, 0);
                    mUnk_bd6e = 14;
                }
            }
            switch (s) {
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        }
        case 14:
            switch (func_02001d0c(data_020f187c)) {
                case 0:
                    mUnk_627c->mUnk_4d |= 7;
                    if (func_02098a3c(data_020f4754, mUnk_627c)) {
                        delete mUnk_627c;
                    }
                    if (mUnk_bd98 != 0) {
                        ::operator delete(mUnk_bd98);
                        mUnk_bd98 = 0;
                    }
                    func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                    data_020f474c->mUnk_20 = (u32) mUnk_bc66;
                    func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000d));
                    func_ov013_020fade4(0, 24, 49, 232, 134);
                    mUnk_bd6e = 10;
                    break;
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        case 10:
            data_020f4754->mUnk_30 = 0x20;
            mUnk_627c = func_0209accc(7);
            func_02099b40(mUnk_627c, 2);
            func_02099e20(mUnk_627c, 0x012e001e);
            mUnk_bd6e = 21;
            break;
        case 21:
            break;
    }
    func_02098b48(&mUnk_6210);
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fd61c(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd62 = 0x1c20;
            mUnk_bd6e = 4;
            func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
            func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000f));
            func_ov013_020fade4(0, 24, 49, 232, 134);
            func_02029f10(mUnk_b61c, 200, 104);
            mUnk_b61c->func_ov013_02106eb8(1);
            break;
        case 4:
            if (func_ov015_021084a4() * 7 / func_ov015_02108490() == 7 || func_ov015_0210842c() > 1) {
                func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d50010));
                mUnk_bd60 = 60;
                mUnk_bd6e = 10;
            } else {
                mUnk_bd62 -= 1;
                if (mUnk_bd62 == 0) {
                    mUnk_b61c->func_ov013_02106eb8(0);
                    func_ov013_020faeac();
                    mUnk_b618->func_ov013_02106eb8(0);
                    mUnk_009c.func_v4(0);
                    func_ov015_02108784();
                    func_ov013_020faf98(0);
                }
            }
            break;
        case 10:
            if (mUnk_bd60 != 0) {
                mUnk_bd60 -= 1;
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            mUnk_b61c->func_ov013_02106eb8(0);
            func_ov013_020faeac();
            func_ov013_020fafb4(mUnk_bd6d);
            mUnk_bd6e = 4;
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fd4c4(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd6e = 4;
            mUnk_b688.func_ov013_02105de4(0);
            mUnk_b678.func_ov013_02106840(9);
            func_ov013_02100398(func_02097f74(data_020f474c, 17, data_ov013_021071cc[mUnk_bd74]));
            func_ov013_02101878(0x00d50016);
            mUnk_bd60 = 60;
            break;
        case 4:
            if (mUnk_bd60 != 0) {
                mUnk_bd60 -= 1;
                break;
            }
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_008c.func_v2(0x20);
                mUnk_bd6e = 10;
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                mUnk_008c.func_v2(0x20);
                mUnk_bd6e = 10;
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                func_02020214(this, 60);
                func_020201f0(this, 60);
                func_v85(60);
                mUnk_bd6e = 21;
            }
            break;
        case 21:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

#pragma thumb on
UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fd164(s32 b, s32 c) {
    func_ov013_02101bc8();
    switch (mUnk_bd6e) {
        case 0:
            func_ov013_020fa420(0x00461028, 20);
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 30, 16, 16);
            mUnk_bc18.func_ov013_021055fc(1);
            func_ov013_02102ee8(data_ov013_02107ec8, 128, 0);
            mUnk_bd68 = 2;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
            reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 2;
            func_ov013_02101d70();
            func_ov013_02102c84(3);
            mUnk_bd69 = 2;
            mUnk_bd60 = 30;
            mUnk_bd6e = 1;
            break;
        case 1:
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50028));
            func_ov013_020fff18(mUnk_bd94, 0);
            mUnk_bd6e = 2;
            break;
        case 2:
            if (mUnk_bd68 == 0) {
                if (--mUnk_bd60 == 0) {
                    mUnk_bd6e = 4;
                    switch (mUnk_bd94) {
                        case 0:
                        case 1:
                            mUnk_bc18.func_ov013_021055fc(2);
                            break;
                        case 2:
                        case 3:
                            mUnk_bc18.func_ov013_021055fc(3);
                            break;
                        case 4:
                        case 5:
                            mUnk_bc18.func_ov013_021055fc(4);
                            break;
                        case 6:
                        case 7:
                            mUnk_bc18.func_ov013_021055fc(5);
                            break;
                        case 8:
                            mUnk_bc18.func_ov013_021055fc(6);
                            break;
                    }
                }
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bc18.func_ov013_021055fc(8);
                mUnk_bd68 = 1;
                mUnk_bd69 = 1;
                mUnk_bd6e = 11;
                mUnk_008c.func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                mUnk_bc18.func_ov013_021055fc(8);
                mUnk_bd68 = 1;
                mUnk_bd69 = 1;
                mUnk_bd6e = 9;
                mUnk_008c.func_v2(0x1d);
            }
            break;
        case 9:
            if (mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                func_ov013_02101a1c();
                func_ov013_020fafb4(12);
            }
            break;
        case 11:
            if (mUnk_b600->mUnk_64 == 0 && mUnk_bd69 == 0) {
                func_ov013_02101a1c();
                func_ov013_020faeec();
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fd3dc(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    if (func_02098a3c(data_020f4754, mUnk_627c)) {
                        delete mUnk_627c;
                        mUnk_627c = 0;
                    }
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x0a00;
                    func_ov013_02102ee8(data_ov013_02107f10, 0, 0);
                    func_ov013_02102e28(data_ov013_02107f10);
                    mUnk_bd6e = 1;
                    func_020202dc(this, 1);
                }
            }
            break;
        case 1:
            if (func_02020278(this)) {
                data_020f4754->mUnk_30 = 0x20;
                mUnk_627c = func_0209accc(6);
                func_02099b40(mUnk_627c, 1);
                func_02099e20(mUnk_627c, 0x012e0069);
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            break;
    }
    func_02098b48(&mUnk_6210);
    return 0;
}

#pragma thumb on
UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fcb10(s32 b, s32 c) {
    func_ov013_02101c04();
    func_ov013_02101b54();
    switch (mUnk_bd6e) {
        case 0:
            func_ov013_02102ee8(data_ov013_02107ee0, 0x80, 0);
            mUnk_bd68 = 2;
            func_ov013_02101878(0x00d50016);
            mUnk_bd69 = 2;
            func_ov013_02102964(1);
            func_ov013_020fff18(9, 0);
            if (mUnk_bd6d == 14) {
                func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50030));
                mUnk_bd6e = 1;
            } else {
                func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5002c));
                func_ov013_02101e78();
                mUnk_bd60 = 30;
                mUnk_bd6e = 4;
            }
            break;
        case 1:
            if (mUnk_bc64 == 0) {
                mUnk_bd60 = 10;
                mUnk_bd6e = 6;
            }
            break;
        case 4:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd60 != 0) {
                    mUnk_bd60 -= 1;
                    break;
                }
                if (func_ov013_020ff9e4(b, c)) {
                    func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                    mUnk_bd68 = 1;
                    mUnk_bd69 = 1;
                    mUnk_bd6e = 10;
                    mUnk_008c.func_v2(0x20);
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                    if (func_0208fd3c(mUnk_b5fc, b, c)) {
                        func_0208df44(mUnk_b5fc, 0, 2, 1, 0, 0);
                        mUnk_bd69 = 1;
                        mUnk_bd6e = 5;
                        mUnk_008c.func_v2(29);
                    }
                }
            }
            break;
        case 5:
            if (mUnk_b5fc->mUnk_64 == 0) {
                if (mUnk_bd69 == 0) {
                    func_ov013_02101a54();
                    func_02029f5c(mUnk_b620, 1);
                    mUnk_bd60 = 10;
                    mUnk_bd6e = 6;
                }
            }
            break;
        case 6:
            mUnk_bd60 -= 1;
            if (mUnk_bd60 == 0) {
                func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50030));
                func_ov013_02100858(func_02097f74(data_020f474c, 17, 0x00d5002f));
                func_ov013_02102964(2);
                func_ov013_020fff18(10, 0);
                mUnk_bd69 = 2;
                mUnk_bd6e = 7;
                mUnk_009c.func_v2(0x85);
                mUnk_bd60 = 0xe10;
                mUnk_bd6f = 1;
                func_ov013_020fa440();
                func_ov015_02109048();
                func_02029f10(mUnk_b618, 0, 0xe0);
                mUnk_b618->mUnk_4c = 1;
                mUnk_b618->func_ov013_02106eb8(1);
                mUnk_bc64 = 1;
            }
            break;
        case 7:
            if (func_ov013_020ff9e4(b, c)) {
                if (mUnk_bd69 == 0) {
                    func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                    mUnk_bd68 = 1;
                    mUnk_bd69 = 1;
                    mUnk_bd6e = 10;
                    mUnk_008c.func_v2(0x20);
                    if (mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                }
            } else {
                switch (mUnk_bd6f) {
                    case 1:
                        if (func_ov015_02108e80()) {
                            mUnk_bd6f = 2;
                            func_ov015_02108dc8();
                            func_ov013_02100858(func_02097f74(data_020f474c, 17, 0x00d50032));
                            func_ov013_020fff18(11, 0);
                            mUnk_008c.func_v2(0x86);
                            mUnk_bd60 = 0x1c20;
                            mUnk_bd6f = 4;
                        } else {
                            mUnk_bd60 -= 1;
                            if (mUnk_bd60 == 0) {
                                func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50028));
                                func_ov013_02100858(func_02097f74(data_020f474c, 17, 0x00d50033));
                                mUnk_bd6f = 6;
                                mUnk_bd60 = 60;
                                mUnk_009c.func_v4(0);
                                if (mUnk_bc64 != 0) {
                                    func_ov015_02108c9c();
                                }
                            }
                        }
                        break;
                    case 4:
                        mUnk_bd60 -= 1;
                        if (mUnk_bd60 == 0 || func_ov015_02108d04() == 0) {
                            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50028));
                            func_ov013_02100858(func_02097f74(data_020f474c, 17, 0x00d50034));
                            mUnk_bd6f = 7;
                            mUnk_bd60 = 60;
                            mUnk_009c.func_v4(0);
                            if (mUnk_bc64 != 0) {
                                func_ov015_02108c9c();
                            }
                        } else if (func_ov015_02108e5c()) {
                            mUnk_008c.func_v2(0x39);
                            func_ov013_02100858(func_02097f74(data_020f474c, 17, 0x00d5004b));
                            mUnk_bd60 = 30;
                            mUnk_bd6f = 5;
                        }
                        break;
                    case 5:
                        if (func_ov015_02108cec()) {
                            if (mUnk_bd60 != 0) {
                                mUnk_bd60 -= 1;
                            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                                s32 r;
                                mUnk_008c.func_v2(29);
                                r = func_ov015_02108e5c();
                                if (r == 1) {
                                    mUnk_bc60 = 0;
                                    func_ov015_02108ec0(func_ov015_02108e24(0));
                                    mUnk_bd6e = 8;
                                } else {
                                    mUnk_bc60 = r;
                                    mUnk_bd6e = 9;
                                }
                                mUnk_bd68 = 1;
                                mUnk_bd69 = 1;
                            }
                        } else {
                            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50028));
                            func_ov013_02100858(func_02097f74(data_020f474c, 17, 0x00d50034));
                            mUnk_bd6f = 7;
                            mUnk_bd60 = 60;
                            mUnk_009c.func_v4(0);
                            if (mUnk_bc64 != 0) {
                                func_ov015_02108c9c();
                            }
                        }
                        break;
                    case 6:
                    case 7:
                        if (mUnk_bd60 != 0) {
                            mUnk_bd60 -= 1;
                        } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                            mUnk_bd68 = 1;
                            mUnk_bd69 = 1;
                            mUnk_bd6e = 10;
                            mUnk_008c.func_v2(0x20);
                        }
                        break;
                }
            }
            break;
        case 8: {
            vu16 d = 0;
            MIi_CpuClear16(d, mUnk_bc58, 4);
            func_ov015_02108da0(mUnk_bc58);
            mUnk_bd6e = 9;
            break;
        }
        case 9:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd69 == 0) {
                    if (mUnk_bc60 != 0) {
                        func_ov013_020fafb4(13);
                    } else {
                        func_ov013_020fafb4(14);
                    }
                }
            }
            break;
        case 10:
            mUnk_009c.func_v4(0);
            mUnk_bd6e = 11;
            break;
        case 11:
            if (mUnk_b600->mUnk_64 == 0) {
                if (mUnk_bd69 == 0) {
                    func_ov013_02101a54();
                    func_02029f5c(mUnk_b620, 1);
                    func_ov013_020faeec();
                }
            }
            break;
    }
    return 0;
}
#pragma thumb off
#pragma thumb on

#pragma thumb on
UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fc504(s32 b, s32 c) {
    s32 f = 1;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    vu16 z;
    u8 z2;
    u16 *e;
    CursorObjBase *o;
    func_ov013_02101b54();
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd78 = func_ov015_02108e5c();
            if (mUnk_bd78 != 0) {
                func_ov013_021004f0(func_02097f74(data_020f474c, 0x11, 0xd50037));
                func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50038));
                func_ov013_02102964(2);
                func_ov013_020fff18(12, mUnk_bd78);
                mUnk_bd69 = 2;
                if (mUnk_bd30 == 0) {
                    mUnk_bd30 = (u16 **) func_020b20e8(mUnk_bd78 * 4);
                }
                if (mUnk_bd58 == 0) {
                    mUnk_bd58 = (u32 *) func_020b20e8(mUnk_bd78 * 4);
                }
                for (i = 0; i < mUnk_bd78; i++) {
                    mUnk_bd58[i] = func_ov015_02108e24(i);
                    e = func_ov015_0210a354(mUnk_bd58[i]);
                    for (j = 0;; j++) {
                        mUnk_6280[i][j] = e[j];
                        if (mUnk_6280[i][j] == 0) {
                            break;
                        }
                    }
                    mUnk_bd30[i] = mUnk_6280[i];
                }
                func_ov013_020fabac(mUnk_bd78, mUnk_bd30);
                mUnk_bd60 = 30;
                mUnk_bd6e = 1;
            } else {
                if (mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                func_ov013_02102ee8(data_ov013_02107ee0, 0x80, 0);
                mUnk_bd68 = 2;
                mUnk_bd60 = 30;
                mUnk_bd6e = 18;
            }
            break;
        case 1:
            if (--mUnk_bd60 == 0) {
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            func_ov013_020fa848(b, c, mUnk_bd30);
            if (mUnk_bd5c != -1) {
                mUnk_bc60 = mUnk_bd7c + mUnk_bd5c;
                func_ov015_02108ec0(mUnk_bd58[mUnk_bc60]);
                func_0208df44(mUnk_b5e4[(mUnk_bd7c + mUnk_bd5c) % 5], 0, 2, 2, 0, 0);
                mUnk_bd6e = 5;
                mUnk_008c.func_v2(0x23);
            } else if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, f, 0, 0);
                mUnk_bd69 = f;
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            }
            break;
        case 5:
            z = 0;
            MIi_CpuClear16(z, mUnk_bc58, 4);
            func_ov015_02108da0(mUnk_bc58);
            mUnk_bd6e = 8;
            break;
        case 8:
            if (mUnk_b5e4[(mUnk_bd7c + mUnk_bd5c) % 5]->mUnk_64 == 0) {
                n = 4;
                if (mUnk_bd78 < 5) {
                    n = mUnk_bd78;
                }
                z2 = 0;
                for (i = 0; i < n; i++) {
                    j = func_02029ef4(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], j, i * 28 + 156, z2, 8);
                }
                func_0208e020(mUnk_b5e4[(mUnk_bd7c + 4) % 5], 1);
                mUnk_b648.func_v1(1);
                mUnk_bd6e = 9;
            }
            break;
        case 9:
            i = 0;
            k = mUnk_bd7c;
            for (; i < 4; i++) {
                o = mUnk_b5e4[(k + i) % 5];
                if (o->mUnk_7c != 0 || o->mUnk_7b != 0) {
                    f = 0;
                }
            }
            if (f == 1) {
                if (mUnk_bd69 == 0) {
                    func_ov013_02101adc();
                    if (mUnk_bd30 != 0) {
                        func_020b20b0(mUnk_bd30);
                        mUnk_bd30 = 0;
                    }
                    if (mUnk_bd58 != 0) {
                        func_020b20b0(mUnk_bd58);
                        mUnk_bd58 = 0;
                    }
                    func_ov013_021004f0(func_02097f74(data_020f474c, 0x11, 0xd50000));
                    func_ov013_020fafb4(14);
                }
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                if (mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                n = 4;
                if (mUnk_bd78 < 5) {
                    n = mUnk_bd78;
                }
                z2 = 0;
                for (i = 0; i < n; i++) {
                    j = func_02029ef4(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], j, i * 28 + 156, z2, 8);
                }
                func_0208e020(mUnk_b5e4[(mUnk_bd7c + 4) % 5], 1);
                mUnk_b648.func_v1(1);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            k = 0;
            for (i = 0; i < 4; i++) {
                if (mUnk_b5e4 != 0) {
                    o = mUnk_b5e4[(mUnk_bd7c + i) % 5];
                    if (o != 0) {
                        if (o->mUnk_7c != 0 || o->mUnk_7b != 0) {
                            f = k;
                        }
                    } else {
                        f = 1;
                    }
                }
            }
            if (f == 1) {
                if (mUnk_bd69 == 0) {
                    func_ov013_02101adc();
                    if (mUnk_bd30 != 0) {
                        func_020b20b0(mUnk_bd30);
                        mUnk_bd30 = 0;
                    }
                    if (mUnk_bd58 != 0) {
                        func_020b20b0(mUnk_bd58);
                        mUnk_bd58 = 0;
                    }
                    func_ov013_021004f0(func_02097f74(data_020f474c, 0x11, 0xd50000));
                    func_ov013_020faeec();
                }
            }
            break;
        case 18:
            func_ov013_02100858(func_02097f74(data_020f474c, 0x11, 0xd5004a));
            mUnk_bd6e = 20;
            break;
        case 20:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd60 != 0) {
                    mUnk_bd60--;
                } else if (func_ov013_020ff9e4(b, c)) {
                    func_0208df44(mUnk_b600, 0, 2, f, 0, 0);
                    mUnk_008c.func_v2(0x20);
                    mUnk_bd68 = f;
                    if (mUnk_bd66 != 0x100) {
                        mUnk_bd69 = f;
                    }
                    mUnk_bd6e = 11;
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                    mUnk_008c.func_v2(0x20);
                    mUnk_bd68 = f;
                    if (mUnk_bd66 != 0x100) {
                        mUnk_bd69 = f;
                    }
                    mUnk_bd6e = 11;
                }
            }
            break;
    }
    return 0;
}
#pragma thumb off
#pragma thumb on

#pragma thumb on
static inline void func_ov013_020fbebc_inline(s32 a, BOOL b) {
    u32 t = (reg_G2_WININ & 0xffffc0ff) | (a << 8);
    if (b) {
        t |= 0x2000;
    }
    reg_G2_WININ = t;
}

static inline void func_ov013_020fbebc_inline2(s32 a, BOOL b) {
    u32 t = (reg_G2_WINOUT & ~0x3f) | a;
    if (b) {
        t |= 0x20;
    }
    reg_G2_WINOUT = t;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fbebc(s32 b, s32 c) {
    s32 r;
    func_ov013_02101c38(0x80, 0x6e);
    func_ov013_02101b54();
    switch (mUnk_bd6e) {
        case 0:
            if (func_ov015_02108cec()) {
                if (func_ov015_02108d40()) {
                    func_ov013_02102ee8(data_ov013_02107ef8, 0x80, 0);
                    mUnk_bd68 = 2;
                    func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd5003c));
                    func_ov013_02102964(2);
                    func_ov013_020fff18(13, 0);
                    mUnk_bd69 = 2;
                    reg_G2_WIN1H = 0x10f0;
                    reg_G2_WIN1V = 0x50c0;
                    func_ov013_020fbebc_inline(0x1d, TRUE);
                    func_ov013_020fbebc_inline2(0x1f, TRUE);
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                    func_ov013_02101ff8(0xd5003b, 0x80, 0x6e - mUnk_bd64, 3);
                    mUnk_bd60 = 30;
                    mUnk_bd6e = 1;
                }
            } else {
                mUnk_bd6e = 18;
            }
            break;
        case 1:
            if (mUnk_bd60 == 30) {
                func_ov013_02100648(0);
            }
            r = 0x50 - mUnk_bd64;
            if (r < 0) {
                r = 0;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (--mUnk_bd60 == 0) {
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov015_02108cec() == 0) {
                mUnk_bd68 = 1;
                mUnk_bd6e = 18;
            } else if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                if (func_0208fd3c(mUnk_b5f8, b, c)) {
                    func_0208df44(mUnk_b5f8, 0, 2, 1, 0, 0);
                    mUnk_bd6e = 5;
                    mUnk_008c.func_v2(0x1d);
                }
            }
            break;
        case 5:
            if (mUnk_b5f8->mUnk_64 == 0) {
                mUnk_bd6e = 8;
                func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd5003e));
                reg_G2_WIN0H = 0x18e8;
                reg_G2_WIN0V = 0x548f;
                reg_G2_WININ = (reg_G2_WININ & ~0x3f) | 0x12;
                func_ov013_020fbebc_inline2(0x1f, TRUE);
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, -8);
                func_0208ee58(&mUnk_b540, 0x1b, 0x80, 0x7d, 30, 0);
                if (mUnk_b540.mUnk_48[0] != 0) {
                    func_0208f600(mUnk_b540.mUnk_48[0], 90, 0x7d);
                }
                if (mUnk_b540.mUnk_48[1] != 0) {
                    func_0208f600(mUnk_b540.mUnk_48[1], 160, 0x7d);
                }
                func_ov013_02100cc0();
                mUnk_bd80 = -1;
            }
            break;
        case 18:
            r = 0x50 - mUnk_bd64;
            if (r < 0) {
                r += 0x200;
            }
            if (r > 192) {
                r = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (mUnk_bd68 == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                func_ov013_02101a98();
                func_ov013_02102ee8(data_ov013_02107ee0, 0x80, 0);
                mUnk_bd68 = 2;
                mUnk_bd60 = 30;
                if (mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                mUnk_bd6e = 19;
            }
            break;
        case 19:
            func_ov013_02100858(func_02097f74(data_020f474c, 0x11, 0xd5004a));
            mUnk_bd6e = 20;
            break;
        case 20:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd60 != 0) {
                    mUnk_bd60--;
                } else if (func_ov013_020ff9e4(b, c)) {
                    func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                    mUnk_008c.func_v2(0x20);
                    mUnk_bd68 = 1;
                    if (mUnk_bd66 != 0x100) {
                        mUnk_bd69 = 1;
                    }
                    mUnk_bd6e = 21;
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                    mUnk_008c.func_v2(0x20);
                    mUnk_bd68 = 1;
                    if (mUnk_bd66 != 0x100) {
                        mUnk_bd69 = 1;
                    }
                    mUnk_bd6e = 21;
                }
            }
            break;
        case 8:
            if (mUnk_bd80 == -1) {
                if (func_ov015_02108cec() == 0) {
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                    func_0208e938(&mUnk_b540, 0, 6, 6, 2, 10, 5);
                    mUnk_bd68 = 1;
                    mUnk_bd6e = 18;
                } else {
                    func_ov013_020fac8c();
                }
            } else if (func_0208e8e8(&mUnk_b540) == 0) {
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                if (mUnk_bd80 == 0) {
                    mUnk_bd6e = 9;
                    mUnk_bd68 = 1;
                    mUnk_bd69 = 1;
                } else {
                    mUnk_bd6e = 10;
                }
            }
            break;
        case 9:
            r = 0x50 - mUnk_bd64;
            if (r < 0) {
                r += 0x200;
            }
            if (r > 192) {
                r = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                func_ov013_02101a98();
                func_ov013_020fafb4(15);
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0 && func_0208e8e8(&mUnk_b540) == 0) {
                if (mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                mUnk_bd68 = 1;
                mUnk_bd69 = 1;
                mUnk_bd6e = 11;
            }
            break;
        case 11:
        case 21:
            r = 0x50 - mUnk_bd64;
            if (r < 0) {
                r += 0x200;
            }
            if (r > 192) {
                r = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                func_ov013_02101a98();
                func_ov013_020faeec();
            }
            break;
    }
    return 0;
}
#pragma thumb off
#pragma thumb on

#pragma thumb on
static inline void func_ov013_020fb840_inline(s32 a, BOOL b) {
    u32 t = (reg_G2_WININ & ~0x3f) | a;
    if (b) {
        t |= 0x20;
    }
    reg_G2_WININ = t;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fb840(s32 b, s32 c) {
    vu16 z;
    s32 i;
    u16 *p;
    Unk020194b0 *g;
    Unk020f18ac *q;
    u32 n;
    func_ov013_02101bc8();
    func_ov013_02101b94();
    func_ov013_02101b54();
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bc18.func_ov013_021055fc(1);
            func_ov013_02102ee8(data_ov013_02107ec8, 0x80, 0);
            mUnk_bd68 = 2;
            func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50042));
            func_ov013_02102c84(4);
            func_ov013_020ffc40(0);
            mUnk_bd69 = 2;
            func_ov013_02101c6c();
            func_ov013_02101d70();
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            func_ov013_020fb840_inline(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            mUnk_bd60 = 30;
            mUnk_bd6e = 1;
            break;
        case 1:
            if (mUnk_bd68 == 0) {
                if (--mUnk_bd60 == 0) {
                    mUnk_009c.func_v2(0x85);
                    z = 0;
                    MIi_CpuClear16(z, mUnk_bc5c, 4);
                    n = data_020f18ac->mUnk_0010;
                    g = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]];
                    p = &g->mUnk_002;
                    for (i = 0; p[i] != 0; i++) {
                        ((u16 *) mUnk_bc5c)[i] = p[i];
                    }
                    for (i = 0; i < 8; i++) {
                        ((u16 *) ((u8 *) mUnk_bc5c + 24))[7 - i] = n % 10 + 48;
                        n = n / 10;
                    }
                    func_ov015_02108df8(mUnk_bc5c, 4, 1);
                    mUnk_bd60 = 0xe10;
                    mUnk_bd6e = 4;
                }
            }
            break;
        case 4:
            if (func_ov015_02108d70()) {
                mUnk_009c.func_v4(0);
                mUnk_bc18.func_ov013_021055fc(7);
                func_ov013_02101878(0xd50015);
                func_02015294(data_020f18ac);
                mUnk_bd6e = 12;
            } else {
                if (--mUnk_bd60 == 0 || !func_ov015_02108cec()) {
                    if (mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    mUnk_009c.func_v4(0);
                    mUnk_bd6e = 18;
                    mUnk_bd68 = 1;
                    mUnk_bc18.func_ov013_021055fc(8);
                }
            }
            break;
        case 12:
            mUnk_bd98 = (Unk020f18ac *) ::operator new(0x260c);
            func_0201579c(data_020f18ac, mUnk_bd98);
            i = func_02001dd8(data_020f187c, mUnk_bd98, 0x260c, 0, 1);
            switch (i) {
                case 3:
                case 4:
                case 5:
                    if (mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    func_ov013_020faf54();
                    break;
                default:
                    mUnk_bd6e = 14;
                    break;
            }
            break;
        case 14:
            switch (func_02001d0c(data_020f187c)) {
                case 0:
                    func_ov015_02108df8(mUnk_bc5c, 4, 2);
                    mUnk_bd6e = 15;
                    mUnk_bd60 = 0xe10;
                    break;
                case 3:
                case 4:
                case 5:
                    if (mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    func_ov013_020faf54();
                    break;
            }
            break;
        case 15:
            if (func_ov015_02108d70()) {
                if (mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                i = func_02001f54(data_020f187c, mUnk_bd98, 0);
                switch (i) {
                    case 3:
                    case 4:
                    case 5:
                        mUnk_009c.func_v4(0);
                        func_ov013_020faf54();
                        break;
                    default:
                        if (mUnk_bd98 != 0) {
                            ::operator delete(mUnk_bd98);
                            mUnk_bd98 = 0;
                        }
                        mUnk_bd60 = 30;
                        mUnk_bd6e = 10;
                        break;
                }
            } else {
                if (--mUnk_bd60 == 0) {
                    mUnk_009c.func_v4(0);
                    if (mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    q = (Unk020f18ac *) ::operator new(0x56e0);
                    if (func_02001f94(data_020f187c, q, 0x260c, 0) == 0) {
                        func_02015730(data_020f18ac, q);
                    }
                    ::operator delete(q);
                    mUnk_bd6e = 18;
                    mUnk_bd68 = 1;
                }
            }
            break;
        case 18:
            if (mUnk_bd68 == 0) {
                func_ov013_02101a1c();
                func_ov013_02102ee8(data_ov013_02107ee0, 0x80, 0);
                mUnk_bd68 = 2;
                mUnk_bd60 = 30;
                mUnk_bd6e = 19;
            }
            break;
        case 19:
            func_ov013_02100858(func_02097f74(data_020f474c, 0x11, 0xd50049));
            func_ov013_02100398((u16 *) data_ov013_02107060);
            mUnk_bd6e = 20;
            break;
        case 20:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd60 != 0) {
                    if (--mUnk_bd60 == 0) {
                        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                        G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, 0);
                    }
                } else {
                    if (func_ov013_020ff9e4(b, c)) {
                        mUnk_008c.func_v2(0x20);
                        func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                        mUnk_bd68 = 1;
                        mUnk_bd69 = 1;
                        mUnk_bd6e = 11;
                    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                        mUnk_008c.func_v2(0x20);
                        mUnk_bd68 = 1;
                        mUnk_bd69 = 1;
                        mUnk_bd6e = 11;
                    }
                }
            }
            break;
        case 10:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd60 != 0) {
                    if (mUnk_bd60 == 30) {
                        func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50043));
                    }
                    if (--mUnk_bd60 != 0) {
                        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                        G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, 0);
                    }
                } else {
                    if (func_ov013_020ff9e4(b, c)) {
                        mUnk_008c.func_v2(0x20);
                        func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                        func_02020214(this, 60);
                        func_020201f0(this, 60);
                        func_v85(60);
                        mUnk_bd6e = 21;
                    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                        mUnk_008c.func_v2(0x20);
                        func_02020214(this, 60);
                        func_020201f0(this, 60);
                        func_v85(60);
                        mUnk_bd6e = 21;
                    }
                }
            }
            break;
        case 11:
            if (mUnk_b600->mUnk_64 == 0 && mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                func_ov013_02101a1c();
                func_ov013_021019e4();
                func_ov013_020faeec();
            }
            break;
        case 21:
            if (mUnk_b600->mUnk_64 == 0) {
                if (func_02020278(this)) {
                    if (func_0202025c(this)) {
                        return data_020f18fc;
                    }
                }
            }
            break;
    }
    return 0;
}
#pragma thumb off

#pragma thumb on
UnkStruct_0201e8d0B *ModeCommu::func_ov013_020faff0(s32 b, s32 c) {
    s32 s;
    if (mUnk_bc34 != 0) {
        mUnk_bc34->func_ov013_02104b70(mUnk_bc38, mUnk_bd64, mUnk_bd66);
    }
    switch (mUnk_bd6e) {
        case 0:
            mUnk_009c.func_v4(0);
            mUnk_008c.func_v2(0x88);
            mUnk_b678.func_ov013_02106840(8);
            mUnk_b688.func_ov013_02105de4(0);
            mUnk_b688.mUnk_00.func_ov013_02105d88(1, 0);
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5000b));
            func_02015254(data_020f18ac);
            mUnk_bd60 = 120;
            mUnk_bd6e = 12;
            break;
        case 12:
            if (mUnk_bd60 != 0) {
                mUnk_bd60--;
            } else {
                data_020f4754->mUnk_30 = 0x20;
                mUnk_627c = func_0209accc(7);
                func_02099b40(mUnk_627c, 2);
                func_02099e20(mUnk_627c, 0x012e0016);
                mUnk_bd6e = 13;
                mUnk_bd9c = 0;
                mUnk_bda0 = 0;
            }
            break;
        case 13:
            if (mUnk_bda0 != 0) {
                s = func_02001d0c(data_020f187c);
                if (s == 0) {
                    mUnk_bda0 = 0;
                }
            }
            if (mUnk_bda0 == 0) {
                mUnk_bd98 = (Unk020f18ac *) ::operator new(0x260c);
                func_0201579c(data_020f18ac, mUnk_bd98);
                s = func_02001dd8(data_020f187c, mUnk_bd98, 0x260c, 0, 0);
                mUnk_bd6e = 14;
            }
            switch (s) {
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        case 14:
            switch (func_02001d0c(data_020f187c)) {
                case 0:
                    mUnk_627c->mUnk_4d |= 7;
                    if (func_02098a3c(data_020f4754, mUnk_627c)) {
                        delete mUnk_627c;
                    }
                    if (mUnk_bd98 != 0) {
                        ::operator delete(mUnk_bd98);
                        mUnk_bd98 = 0;
                    }
                    func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                    data_020f474c->mUnk_20 = (u32) data_ov013_021074dc;
                    func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000d));
                    func_ov013_020fade4(0, 24, 49, 232, 134);
                    mUnk_bd6e = 10;
                    break;
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        case 10:
            data_020f4754->mUnk_30 = 0x20;
            mUnk_627c = func_0209accc(7);
            func_02099b40(mUnk_627c, 2);
            func_02099e20(mUnk_627c, 0x012e001e);
            mUnk_bd6e = 21;
            break;
        case 21:
            break;
    }
    func_02098b48(&mUnk_6210);
    return 0;
}

static inline void func_ov013_020fb2ac_inline(s32 a, BOOL b) {
    u32 t = (reg_G2_WININ & ~0x3f) | a;
    if (b) {
        t |= 0x20;
    }
    reg_G2_WININ = t;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fb2ac(s32 b, s32 c) {
    if (mUnk_bc34 != 0) {
        mUnk_bc34->func_ov013_02104b70(mUnk_bc38, mUnk_bd64, mUnk_bd66);
    }
    switch (mUnk_bd6e) {
        case 0:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0, 16, 16);
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            func_ov013_020fb2ac_inline(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            mUnk_b688.func_ov013_02105e08(0);
            mUnk_b678.func_ov013_02106840(7);
            mUnk_bd60 = 30;
            mUnk_bd6e = 1;
            break;
        case 1:
            if (mUnk_b678.mUnk_04[0]->mUnk_2e9 == 0 && mUnk_b678.mUnk_04[1]->mUnk_2e9 == 0) {
                if (--mUnk_bd60 == 0) {
                    mUnk_b688.func_ov013_02105de4(1);
                    func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50009));
                    mUnk_009c.func_v2(0x87);
                    mUnk_bd60 = 0;
                    mUnk_bd6e = 4;
                }
            }
            break;
        case 4:
            if (++mUnk_bd60 >= 15) {
                if (++mUnk_bd70 == 8) {
                    mUnk_bd6e = 9;
                } else {
                    mUnk_bd60 = 0;
                    mUnk_b688.mUnk_00.func_ov013_02105d88(0, mUnk_bd70);
                }
            }
            break;
        case 9:
            if (mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                func_ov013_020fafb4(18);
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fb490(s32 b, s32 c) {
    s32 e = 0;
    vu16 z;
    vu16 y;
    if (mUnk_bc34 != 0) {
        e = mUnk_bc34->func_ov013_02104b70(mUnk_bc38, mUnk_bd64, mUnk_bd66);
    }
    switch (mUnk_bd6e) {
        case 0:
            reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
            reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 2;
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 0x3f, 16, 16);
            func_ov013_02102ee8(data_ov013_02107eb0, 128, 0);
            mUnk_bd68 = 2;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            func_ov013_02102c84(5);
            mUnk_bd69 = 2;
            mUnk_bd60 = 30;
            mUnk_bd6e = 1;
            mUnk_bc34 = new UnkStruct_021048b0(12);
            mUnk_bc38 = (u16 *) func_020b20e8(26);
            z = 0;
            MIi_CpuClear16(z, mUnk_bc38, 26);
            func_ov013_02100b00(mUnk_bc38);
            break;
        case 1:
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5004f));
            func_ov013_020ffaec();
            mUnk_bd6e = 2;
            break;
        case 2:
            if (mUnk_bd68 == 0) {
                if (--mUnk_bd60 == 0) {
                    mUnk_bd6e = 4;
                    mUnk_bc34->mUnk_2a = 1;
                }
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                mUnk_bc34->mUnk_2a = 0;
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd68 = 1;
                mUnk_bd69 = 1;
                mUnk_bd6e = 11;
                mUnk_008c.func_v2(0x20);
            } else {
                if (e != 0) {
                    mUnk_bc34->mUnk_2a = 0;
                    if (func_ov013_02106fa0(mUnk_bc38, 12)) {
                        func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50050));
                        mUnk_bd6e = 6;
                        mUnk_bd60 = 10;
                    } else {
                        func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50052));
                        mUnk_bd6e = 5;
                    }
                }
                if (mUnk_bc34->mUnk_2b != 0) {
                    func_ov013_02100b00(mUnk_bc38);
                }
            }
            break;
        case 5:
            if (func_ov013_020ff9e4(b, c)) {
                mUnk_bc34->mUnk_2a = 0;
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd68 = 1;
                mUnk_bd69 = 1;
                mUnk_bd6e = 11;
                mUnk_008c.func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                y = 0;
                MIi_CpuClear16(y, mUnk_bc38, 26);
                mUnk_bc34->func_ov013_02104df8();
                mUnk_bc34->mUnk_2a = 1;
                func_ov013_02100b00(mUnk_bc38);
                func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5004f));
                mUnk_bd6e = 4;
            }
            break;
        case 6:
            if (--mUnk_bd60 == 0) {
                mUnk_bd68 = 1;
                mUnk_bd6e = 9;
            }
            break;
        case 9:
            if (mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
                reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
                func_ov013_020fafb4(17);
            }
            break;
        case 11:
            if (mUnk_b600->mUnk_64 == 0 && mUnk_bd69 == 0) {
                delete mUnk_bc34;
                mUnk_bc34 = 0;
                func_020b20b0(mUnk_bc38);
                mUnk_b678.func_ov013_02106840(1);
                reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
                reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
                func_ov013_020fafb4(0);
            }
            break;
    }
    return 0;
}
#pragma thumb off
#pragma thumb on
