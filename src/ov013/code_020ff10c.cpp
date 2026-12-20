#include "ov013/code_020ff10c.h"
#include "ov013/code_020fa000.h"
#include "ov013/code_020ff000.h"
#include "ov013/code_02100000.h"
#include "ov013/code_02101000.h"
#include "ov013/code_02102000.h"
#include "ov013/code_02106000.h"
#include "ov013/unk_02107000.h"
#include "main/code_02097f74.h"
#include "main/code_0208de18.h"
#include "main/code_0208e140.h"
#include "main/code_0208e160.h"
#include "main/code_0208fcd0.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_020147d4.h"
#include "main/code_020201f0.h"
#include "main/code_02074ad4.h"
#include "main/code_020346f0.h"
#include "main/code_02098ad4.h"
#include "main/code_02098a3c.h"
#include "main/code_02099b40.h"
#include "main/code_02099cc0.h"
#include "main/code_0209abc0.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "registers.h"
#include "code_020c39b8.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020faff0.h"
#include "ov013/code_020ffa38.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02007bc4.h"
#include "main/code_0209a708.h"
#include "main/code_02001418.h"
#include "main/code_02085d20.h"
#include "ov013/code_02102fd0.h"
#include "ov013/code_020fa3a0_ov013.h"

#pragma thumb on
UnkStruct_0201e8d0B *func_ov013_020ff10c(UnkStruct_021033d4 *a, s32 b, s32 c) {
    s32 i;
    switch (a->mUnk_bd6e) {
        case 0:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
                    data_020f18c8->mUnk_14605 = 0;
                    data_020f18c8->mUnk_14604 = 0;
                    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0, 16, 16);
                    a->mUnk_bd6b = 0;
                    if (a->mUnk_bd90 != 0) {
                        s32 z = 0;
                        s32 y = 0;
                        func_ov013_02102278(a);
                        for (i = 0; i < 2; i++) {
                            s32 k = i * 56;
                            func_0208e140(a->mUnk_b5d8[i], 0x80, (s16) (k - 52));
                            func_0208e468(a->mUnk_b5d8[i], 0x80, k + 60, z, 8);
                            func_0208e020(a->mUnk_b5d8[i], y);
                        }
                    } else {
                        s32 z = 0;
                        s32 y = 0;
                        func_ov013_021023dc(a);
                        for (i = 0; i < 2; i++) {
                            if (a->mUnk_b5d8[i] != 0) {
                                s32 k = i * 56;
                                func_0208e140(a->mUnk_b5d8[i], 0x80, (s16) (k - 52));
                                func_0208e468(a->mUnk_b5d8[i], 0x80, k + 60, z, 8);
                                func_0208e020(a->mUnk_b5d8[i], y);
                            }
                        }
                    }
                    if (a->mUnk_bda1 == 0) {
                        func_0208df34(a->mUnk_b5d8[0], 1);
                    }
                    func_ov013_02101878(a, 0x00d50015);
                    func_ov013_02100398(a, func_02097f74(data_020f474c, 17, 0x00d50004));
                    a->mUnk_bd6e = 1;
                }
            }
            break;
        case 1:
            for (i = 0; i < 3; i++) {
                Unk0208fc40 *p = a->mUnk_b5d8[i];
                if (p != 0) {
                    if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                        break;
                    }
                }
            }
            if (i == 3) {
                a->mUnk_bd6e = 4;
                a->mUnk_bd60 = 0;
            }
            break;
        case 4:
            if (a->mUnk_bd60 != 0) {
                a->mUnk_bd60 -= 1;
            }
            if (a->mUnk_bda2 == 0) {
                if (func_02015280(data_020f18ac)) {
                    if (func_02015244(data_020f18ac) == 0) {
                        if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x520) == 0x520) {
                            func_020152f4(data_020f18ac, 1);
                            a->mUnk_bda2 = 1;
                            OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v2(0x86);
                            func_ov013_02100398(a, func_02097f74(data_020f474c, 17, 0x00d50028));
                            func_ov013_02102ee8(a, data_ov013_021072a8, 0, 7);
                            func_ov013_021009ac(a, func_02097f74(data_020f474c, 17, 0x00d50053));
                            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
                            a->mUnk_bd6e = 5;
                        }
                    }
                }
            }
            a->mUnk_bd5c = func_ov013_020ffa98(a, b, c);
            if (a->mUnk_bd5c != -1) {
                if (a->mUnk_bd5c == 0 && a->mUnk_bda1 == 0) {
                    if (a->mUnk_bd60 == 0) {
                        func_ov013_02100398(a, func_02097f74(data_020f474c, 17, 0x00d50047));
                        OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
                        a->mUnk_bd60 = 90;
                    }
                } else {
                    func_0208df44(a->mUnk_b5d8[a->mUnk_bd5c], 0, 2, 2, 0, 0);
                    a->mUnk_bd6e = 8;
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(29);
                    if (a->mUnk_bd5c == 1) {
                        a->mUnk_b678.func_ov013_02106840(10);
                        a->mUnk_bd6b = 16;
                    } else if (a->mUnk_bd5c == 2) {
                        a->mUnk_b678.func_ov013_02106840(10);
                        a->mUnk_bd6b = 16;
                    }
                }
            } else if (func_ov013_020ff9e4(a, b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd6e = 10;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
            }
            break;
        case 8:
            if (a->mUnk_b5d8[a->mUnk_bd5c]->mUnk_64 == 0) {
                s32 z = 0;
                if (a->mUnk_bd90 != 0) {
                    for (i = 0; i < 2; i++) {
                        if (a->mUnk_b5d8[i] != 0) {
                            func_0208e468(a->mUnk_b5d8[i], 0x80, i * 56 + 172, z, 8);
                        }
                    }
                } else {
                    for (i = 0; i < 2; i++) {
                        if (a->mUnk_b5d8[i] != 0) {
                            func_0208e468(a->mUnk_b5d8[i], 0x80, i * 56 + 172, z, 8);
                        }
                    }
                }
                a->mUnk_bd6e = 9;
            }
            break;
        case 9: {
            s32 t = 1;
            for (i = 0; i < 3; i++) {
                Unk0208fc40 *p = a->mUnk_b5d8[i];
                if (p != 0) {
                    if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                        break;
                    }
                    func_0208e020(p, t);
                }
            }
            if (i == 3) {
                func_ov013_02101b18(a);
                if (a->mUnk_bd90 != 0) {
                    switch (a->mUnk_bd5c) {
                        case 0:
                            func_ov013_020fafb4(a, 1);
                            break;
                        case 1:
                            func_ov013_020fafb4(a, 11);
                            break;
                    }
                } else {
                    switch (a->mUnk_bd5c) {
                        case 0:
                            func_ov013_020fafb4(a, 1);
                            break;
                        case 1:
                            func_ov013_020fafb4(a, 16);
                            break;
                    }
                }
            }
            break;
        }
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0) {
                func_02020214(a, 60);
                func_020201f0(a, 60);
                a->func_v85(60);
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
                    return data_020f18fc;
                }
            }
            break;
        case 5:
            if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                a->mUnk_bd6e = 12;
            }
            break;
        case 12:
            data_020f4754->mUnk_30 = 0x20;
            a->mUnk_627c = func_0209accc(7);
            func_02099b40(a->mUnk_627c, 2);
            func_02099e20(a->mUnk_627c, 0x012e0016);
            a->mUnk_bd6e = 13;
            a->mUnk_bd9c = 0;
            a->mUnk_bda0 = 0;
            break;
        case 13: {
            s32 s;
            if (a->mUnk_bda0 != 0) {
                s = func_02001d0c(data_020f187c);
                if (s == 0) {
                    a->mUnk_bda0 = 0;
                }
            }
            if (a->mUnk_bda0 == 0) {
                a->mUnk_bd98 = (Unk020f18ac *) func_020b2118(0x260c);
                func_0201579c(data_020f18ac, a->mUnk_bd98);
                s = func_02001dd8(data_020f187c, a->mUnk_bd98, 0x260c, 0, 0);
                a->mUnk_bd6e = 14;
            }
            switch (s) {
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54(a);
                    break;
            }
            break;
        }
        case 14:
            switch (func_02001d0c(data_020f187c)) {
                case 0:
                    a->mUnk_627c->mUnk_4d |= 7;
                    if (func_02098a3c(data_020f4754, a->mUnk_627c)) {
                        delete a->mUnk_627c;
                    }
                    if (a->mUnk_bd98 != 0) {
                        func_020b20cc(a->mUnk_bd98);
                        a->mUnk_bd98 = 0;
                    }
                    a->mUnk_bd6e = 15;
                    break;
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54(a);
                    break;
            }
            break;
        case 15:
            func_ov013_02102fd0(a, 0x00d50054);
            a->mUnk_bd6e = 16;
            break;
        case 16:
            if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                for (i = 0; i < 2; i++) {
                    if (a->mUnk_b5d8[i] != 0) {
                        func_0208e468(a->mUnk_b5d8[i], 0x80, i * 56 + 172, 0, 8);
                    }
                }
                a->mUnk_bd6e = 17;
            }
            break;
        case 17: {
            s32 t = 1;
            for (i = 0; i < 3; i++) {
                Unk0208fc40 *p = a->mUnk_b5d8[i];
                if (p != 0) {
                    if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                        break;
                    }
                    func_0208e020(p, t);
                }
            }
            if (i == 3) {
                func_ov013_02101b18(a);
                func_ov013_020fafb4(a, 0);
            }
            break;
        }
    }
    func_02098b48(OFFSET_PTR(Unk020f4754, a, 0x6210));
    return 0;
}
#pragma thumb off
