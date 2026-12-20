#include "ov013/code_020feab8.h"
#include "ov013/code_020fa000.h"
#include "ov013/code_020ff000.h"
#include "ov013/code_02100000.h"
#include "ov013/code_02101000.h"
#include "ov013/code_02102000.h"
#include "ov013/unk_02107000.h"
#include "main/code_02006e80.h"
#include "main/code_02097f74.h"
#include "main/code_0208de18.h"
#include "main/code_0208e160.h"
#include "main/code_0208e6f4.h"
#include "main/code_0208e8bc.h"
#include "main/code_0201950c.h"
#include "main/code_0201dba4.h"
#include "main/code_020147d4.h"
#include "main/code_020201f0.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"
#include "main/code_02074ad4.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020faff0.h"
#include "ov013/code_020ffa38.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02092d04.h"
#include "main/code_02007bc4.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"
#include "ov013/code_020fa3a0_ov013.h"

#pragma thumb on
UnkStruct_0201e8d0B *func_ov013_020feab8(UnkStruct_021033d4 *a, s32 b, s32 c) {
    s32 d = 1;
    if (a->mUnk_b5b0 != 0) {
        func_0208e6f4(a->mUnk_b5b0);
    }
    switch (a->mUnk_bd6e) {
        case 0: {
            s32 i;
            s32 e = 0;
            s32 f = -0x56;
            s32 g = 0;
            if (a->mUnk_b5b0 == 0) {
                a->mUnk_b5b0 = new UnkStruct_0208e818B;
                func_0208e818(a->mUnk_b5b0, (s32) data_ov013_02107f2c);
                func_02029f10(&a->mUnk_b5b0->mUnk_0e00, 24, -0x20);
                func_02029f5c(&a->mUnk_b5b0->mUnk_0e00, 0);
                func_0208e6e0(a->mUnk_b5b0, 22, 21);
            }
            func_ov013_02102c84(a, 1);
            func_ov013_02100398(a, func_02097f74(data_020f474c, 17, 0x00d50005));
            if (a->mUnk_bd30 == 0) {
                a->mUnk_bd30 = (u16 **) func_020b20e8(0x1c);
            }
            a->mUnk_bd78 = 0;
            for (i = 0; i < 7; i++) {
                s32 h = i + 0x1039;
                if (func_02015550(data_020f18ac, h)) {
                    a->mUnk_bd30[a->mUnk_bd78] = func_02015408(data_020f18ac, h);
                    a->mUnk_bd34[a->mUnk_bd78] = i;
                    a->mUnk_bd78 += 1;
                }
            }
            func_ov013_020fabac(a, a->mUnk_bd78, a->mUnk_bd30);
            for (i = 0; i < 5; i++) {
                if (func_02015500(data_020f18ac, a->mUnk_bd34[i] + 0x1039)) {
                    func_02029f5c(a->mUnk_b604[i], e);
                } else {
                    func_02029f5c(a->mUnk_b604[i], 1);
                }
                func_0208e448(a->mUnk_b5e4[i], a->mUnk_b604[i], f, g);
                if (!func_02019824(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]])) {
                    func_0208df34(a->mUnk_b5e4[i], 1);
                }
            }
            a->mUnk_bd6e = 1;
            break;
        }
        case 1: {
            s32 i;
            for (i = 0; i < 4; i++) {
                Unk0208fc40 *p = a->mUnk_b5e4[i];
                if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                    d = 0;
                }
            }
            if (d == 1) {
                a->mUnk_bd6e = 4;
            }
            break;
        }
        case 3: {
            UnkStruct_0208e818 *p;
            if (func_0208e8e8(OFFSET_PTR(UnkStruct_0208eebc, a, 0xb540)) == 0) {
                func_ov013_020faeac(a);
                a->mUnk_bd6e = 4;
                a->mUnk_bd60 = 0;
                a->mUnk_b5b0->mUnk_0e4c = 4;
                p = a->mUnk_b5b0;
                p->mUnk_0e50 = 8;
                p->mUnk_0e52 = 0;
                a->mUnk_bd69 = 1;
            }
            break;
        }
        case 4:
            if (a->mUnk_bd60 != 0) {
                a->mUnk_bd60 -= 1;
            }
            func_ov013_020fa848(a, b, c, a->mUnk_bd30);
            if (a->mUnk_bd5c != -1) {
                if (func_02019824(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]])) {
                    UnkStruct_0208e818 *p;
                    s32 r = (a->mUnk_bd7c + a->mUnk_bd5c) % 5;
                    func_0208df44(a->mUnk_b5e4[r], 0, 2, 2, 0, 0);
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x23);
                    func_ov013_021000f4(a, a->mUnk_bd34[a->mUnk_bd7c + a->mUnk_bd5c]);
                    func_ov013_020fa788(a, a->mUnk_bd34[a->mUnk_bd7c + a->mUnk_bd5c]);
                    a->mUnk_b5b0->mUnk_0e4c = 3;
                    p = a->mUnk_b5b0;
                    p->mUnk_0e50 = 8;
                    p->mUnk_0e52 = 0;
                    a->mUnk_bd69 = 2;
                    a->mUnk_bd6e = 8;
                } else if (a->mUnk_bd60 == 0) {
                    func_ov013_02100398(a, func_02097f74(data_020f474c, 17, 0x00d50048));
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
                    a->mUnk_bd60 = 90;
                }
            } else if (func_ov013_020ff9e4(a, b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd6e = 10;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
            }
            break;
        case 8: {
            s32 r = (a->mUnk_bd7c + a->mUnk_bd5c) % 5;
            if (a->mUnk_b5e4[r]->mUnk_64 == 0) {
                func_ov013_02102ee8(a, data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(a, func_02097f74(data_020f474c, 17, 0x00d5000c));
                func_ov013_020fade4(a, 1, 24, 49, 232, 134);
                a->mUnk_bd6e = 9;
            }
            break;
        }
        case 9:
            if (func_ov013_020fac8c(a)) {
                if (a->mUnk_bd80 == 0) {
                    func_02020214(a, 60);
                    func_020201f0(a, 60);
                    a->func_v85(60);
                    a->mUnk_bd6e = 21;
                } else {
                    a->mUnk_bd6e = 3;
                }
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0) {
                s32 i;
                s32 h = 4;
                s32 z = 0;
                if ((u32) a->mUnk_bd78 < 5) {
                    h = a->mUnk_bd78;
                }
                for (i = 0; i < h; i++) {
                    s32 v = func_02029ef4(a->mUnk_b5e4[i]);
                    func_0208e468(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], v, i * 28 + 156, z, 8);
                }
                func_0208e020(a->mUnk_b5e4[(a->mUnk_bd7c + 4) % 5], 1);
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0xb648)->func_v1(1);
                a->mUnk_bd6e = 11;
            }
            break;
        case 11: {
            s32 i = 0;
            s32 h = a->mUnk_bd7c;
            s32 z = 0;
            for (; i < 4; i++) {
                Unk0208fc40 *p = a->mUnk_b5e4[(h + i) % 5];
                if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                    d = z;
                }
            }
            if (d == 1) {
                for (i = 0; i < 5; i++) {
                    func_0208e448(a->mUnk_b5e4[i], 0, 0, 0);
                    func_0208e020(a->mUnk_b5e4[i], 1);
                    func_02029f5c(a->mUnk_b604[i], 1);
                }
                func_ov013_02101adc(a);
                func_ov013_020fa788(a, -1);
                if (a->mUnk_bd30 != 0) {
                    func_020b20b0(a->mUnk_bd30);
                    a->mUnk_bd30 = 0;
                }
                if (a->mUnk_b5b0 != 0) {
                    UnkStruct_0208e818 *p = a->mUnk_b5b0;
                    if (p != 0) {
                        p->mUnk_0e00.Unk020295fc::~Unk020295fc();
                        func_020b20cc(p);
                    }
                    a->mUnk_b5b0 = 0;
                }
                func_ov013_020fafb4(a, 0);
            }
            break;
        }
        case 21:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
                    func_0201e320(data_020f18c8, a->mUnk_bd34[a->mUnk_bd7c + a->mUnk_bd5c] + 0x1039);
                    return data_020f18f8;
                }
            }
            break;
    }
    return 0;
}
#pragma thumb off
