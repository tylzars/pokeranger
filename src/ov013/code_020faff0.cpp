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
UnkStruct_0201e8d0B *func_ov013_020ff10c(ModeCommu *a, s32 b, s32 c) {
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
                    a->func_ov013_02101878(0x00d50015);
                    a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50004));
                    a->mUnk_bd6e = 1;
                }
            }
            break;
        case 1:
            for (i = 0; i < 3; i++) {
                CursorObjBase *p = a->mUnk_b5d8[i];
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
                            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50028));
                            a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                            a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d50053));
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
                        a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50047));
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
            } else if (a->func_ov013_020ff9e4(b, c)) {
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
                CursorObjBase *p = a->mUnk_b5d8[i];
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
                a->mUnk_bd98 = (Unk020f18ac *) ::operator new(0x260c);
                func_0201579c(data_020f18ac, a->mUnk_bd98);
                s = func_02001dd8(data_020f187c, a->mUnk_bd98, 0x260c, 0, 0);
                a->mUnk_bd6e = 14;
            }
            switch (s) {
                case 3:
                case 4:
                case 5:
                    a->func_ov013_020faf54();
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
                        ::operator delete(a->mUnk_bd98);
                        a->mUnk_bd98 = 0;
                    }
                    a->mUnk_bd6e = 15;
                    break;
                case 3:
                case 4:
                case 5:
                    a->func_ov013_020faf54();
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
                CursorObjBase *p = a->mUnk_b5d8[i];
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
#pragma thumb on

#pragma thumb on
UnkStruct_0201e8d0B *func_ov013_020feab8(ModeCommu *a, s32 b, s32 c) {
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
            a->func_ov013_02102c84(1);
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50005));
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
                CursorObjBase *p = a->mUnk_b5e4[i];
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
                a->func_ov013_020faeac();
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
                    a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50048));
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
                    a->mUnk_bd60 = 90;
                }
            } else if (a->func_ov013_020ff9e4(b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd6e = 10;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
            }
            break;
        case 8: {
            s32 r = (a->mUnk_bd7c + a->mUnk_bd5c) % 5;
            if (a->mUnk_b5e4[r]->mUnk_64 == 0) {
                a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000c));
                a->func_ov013_020fade4(1, 24, 49, 232, 134);
                a->mUnk_bd6e = 9;
            }
            break;
        }
        case 9:
            if (a->func_ov013_020fac8c()) {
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
                CursorObjBase *p = a->mUnk_b5e4[(h + i) % 5];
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
                        p->mUnk_0e00.Obj::~Obj();
                        ::operator delete(p);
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
#pragma thumb on

#pragma thumb on
UnkStruct_0201e8d0B *func_ov013_020fe7e4(ModeCommu *a, s32 b, s32 c) {
    switch (a->mUnk_bd6e) {
        case 0:
            a->mUnk_bd6e = 1;
            break;
        case 1:
            if (func_ov015_021086a8((u8 *) a->mUnk_bc48, func_ov013_02106f20, (u32) a->mUnk_bc44) == 0) {
                a->func_ov013_020faf98(0);
                func_ov015_02108784();
            } else {
                OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v2(0x85);
                a->func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50006));
                a->func_ov013_02101878(0xd50016);
                func_02029f10(a->mUnk_b618, 0xf0, 0xb4);
                a->mUnk_b618->mUnk_4c = 0;
                a->mUnk_b618->func_ov013_02106eb8(1);
                a->mUnk_b678.func_ov013_02106840(4);
                a->mUnk_bd6e = 4;
            }
            break;
        case 3:
            if (func_0208e8e8(&a->mUnk_b540) == 0) {
                a->func_ov013_020faeac();
                a->mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (a->func_ov013_020ff9e4(b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd6e = 10;
                OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
            } else if (a->mUnk_bd60 == 0) {
                if (a->mUnk_bc3c == 2 || a->mUnk_bc3c == 4) {
                    if (func_ov015_02108400()) {
                        a->func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50007));
                        a->mUnk_b678.func_ov013_02106840(5);
                        a->mUnk_b688.func_ov013_02105e08(0);
                        a->mUnk_bd60 = 60;
                        OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v2(0x86);
                    }
                } else if (a->mUnk_bc3c == 5) {
                    a->func_ov013_020faf98(0);
                    a->mUnk_b618->func_ov013_02106eb8(0);
                    OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v4(0);
                    func_ov015_02108784();
                }
            } else if ((s8) a->mUnk_b678.mUnk_04[0]->mUnk_2e8 == 5 && (s8) a->mUnk_b678.mUnk_04[1]->mUnk_2e8 == 5) {
                a->mUnk_bd60--;
                if (a->mUnk_bd60 == 0) {
                    a->func_ov013_020fafb4(3);
                }
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0) {
                a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                a->func_ov013_021009ac(func_02097f74(data_020f474c, 0x11, 0xd5000e));
                a->func_ov013_020fade4(1, 24, 49, 232, 134);
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (a->func_ov013_020fac8c()) {
                if (a->mUnk_bd80 == 0) {
                    func_02020214(a, 60);
                    func_020201f0(a, 60);
                    a->func_v85(60);
                    OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v4(0);
                    a->mUnk_bd6e = 21;
                    a->mUnk_b618->func_ov013_02106eb8(0);
                    func_ov015_02108784();
                } else {
                    a->mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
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
UnkStruct_0201e8d0B *func_ov013_020fe45c(ModeCommu *a, s32 b, s32 c) {
    u8 *p = func_ov015_02108400();
    switch (a->mUnk_bd6e) {
        case 0:
            a->mUnk_bd6e = 4;
            a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
            a->func_ov013_021009ac((u16 *) (p + 0x2c));
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50008));
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            func_ov013_02101ff8(a, 0x00d50018, 0x80, 0x68, 0);
            break;
        case 3:
            if (func_0208e8e8(&a->mUnk_b540) == 0) {
                a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                if (p != 0) {
                    a->func_ov013_021009ac((u16 *) (p + 0x2c));
                }
                func_0208e020(a->mUnk_b5f8, 0);
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                a->mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (a->func_ov013_020ff9e4(b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd6e = 10;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                if (func_0208fd3c(a->mUnk_b5f8, b, c)) {
                    func_0208df44(a->mUnk_b5f8, 0, 2, 1, 0, 0);
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(29);
                    a->mUnk_bd6e = 5;
                }
            }
            break;
        case 5:
            if (a->mUnk_b5f8->mUnk_64 == 0) {
                func_0208e020(a->mUnk_b5f8, 1);
                if (func_02015550(data_020f18ac, a->func_ov013_020fa55c((p + 4)) + 0x1039)) {
                    a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                    a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d50013));
                    a->func_ov013_020fade4(1, 24, 49, 232, 134);
                    a->mUnk_bd6e = 6;
                } else {
                    a->mUnk_bd6e = 9;
                }
            }
            break;
        case 6:
            if (a->func_ov013_020fac8c()) {
                if (a->mUnk_bd80 == 1) {
                    func_02020214(a, 60);
                    func_020201f0(a, 60);
                    a->func_v85(60);
                    a->mUnk_bd6e = 21;
                    a->mUnk_b618->func_ov013_02106eb8(0);
                    func_ov015_02108784();
                } else {
                    a->mUnk_bd6e = 9;
                }
            }
            break;
        case 9:
            if (func_0208e8e8(&a->mUnk_b540) == 0) {
                a->func_ov013_020faeac();
                a->mUnk_bd6e = 9;
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                func_0208e020(a->mUnk_b5f8, 1);
                a->func_ov013_020fafb4(4);
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0) {
                a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                a->func_ov013_020fade4(1, 24, 49, 232, 134);
                func_0208e020(a->mUnk_b5f8, 1);
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (a->func_ov013_020fac8c()) {
                if (a->mUnk_bd80 == 0) {
                    func_02020214(a, 60);
                    func_020201f0(a, 60);
                    a->func_v85(60);
                    a->mUnk_bd6e = 21;
                    a->mUnk_b618->func_ov013_02106eb8(0);
                    func_ov015_02108784();
                } else {
                    a->mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *func_ov013_020fe158(ModeCommu *a, s32 b, s32 c) {
    if (a->mUnk_bc40 != 0) {
        a->mUnk_bc40 -= 1;
    }
    switch (a->mUnk_bd6e) {
        case 0:
            a->mUnk_bc40 = 0x1c20;
            a->mUnk_bd6e = 4;
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50009));
            a->mUnk_b688.func_ov013_02105de4(1);
            a->mUnk_b678.func_ov013_02106840(7);
            a->mUnk_bd70 = 0;
            a->mUnk_bd60 = 15;
            OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v2(0x87);
            break;
        case 3:
            if (func_0208e8e8(&a->mUnk_b540) == 0) {
                a->func_ov013_020faeac();
                a->mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (a->func_ov013_020ff9e4(b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd6e = 10;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
            } else {
                s32 n = func_ov015_021084a4() * 7 / func_ov015_02108490();
                if (a->mUnk_bd60 != 0) {
                    a->mUnk_bd60 -= 1;
                } else if (a->mUnk_bd70 < n) {
                    a->mUnk_bd70 += 1;
                    a->mUnk_bd60 = 15;
                    OFFSET_PTR(UnkStruct_0210600c, a, 0xb688)->func_ov013_02105d88(0, a->mUnk_bd70);
                }
                if (a->mUnk_bd70 == 7 && a->mUnk_bc3c == 4) {
                    Unk020b0aa8A s;
                    a->mUnk_bc4c = func_ov015_0210847c();
                    a->mUnk_b618->func_ov013_02106eb8(0);
                    func_020b0bdc(&s, a->mUnk_bc48, a->mUnk_bc4c);
                    if (func_020b0b0c(&s) && func_ov015_02108440()) {
                        func_ov013_020fa500(a, func_020b0b58(&s, 0));
                        func_ov015_02108784();
                        a->func_ov013_020fafb4(7);
                    } else {
                        OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v4(0);
                        func_ov015_02108784();
                        a->func_ov013_020faf98(1);
                    }
                } else if (a->mUnk_bc3c == 5 || a->mUnk_bc40 == 0) {
                    a->func_ov013_020faf98(0);
                    a->mUnk_b618->func_ov013_02106eb8(0);
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v4(0);
                    func_ov015_02108784();
                } else if (n < 7 && func_ov015_0210842c() <= 1) {
                    a->func_ov013_020fafb4(8);
                }
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0) {
                a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                a->func_ov013_020fade4(1, 24, 49, 232, 134);
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (a->func_ov013_020fac8c()) {
                if (a->mUnk_bd80 == 0) {
                    func_02020214(a, 60);
                    func_020201f0(a, 60);
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v4(0);
                    a->func_v85(60);
                    a->mUnk_bd6e = 21;
                    a->mUnk_b618->func_ov013_02106eb8(0);
                    func_ov015_02108784();
                } else {
                    a->mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *func_ov013_020fdcec(ModeCommu *a, s32 b, s32 c) {
    switch (a->mUnk_bd6e) {
        case 0: {
            Unk020b0aa8A s;
            Unk020b4f84 t;
            a->mUnk_bc50 = func_0209ade8(a->mUnk_bc48, 0);
            if (a->mUnk_bc50 == 0) {
                a->func_ov013_020faf98(0);
                break;
            }
            func_020b0bdc(&s, a->mUnk_bc48, a->mUnk_bc4c);
            if (func_020b0b0c(&s)) {
                Unk020b0aa8B *p = (Unk020b0aa8B *) func_020b0b58(&s, 0);
                u8 *q = func_020b0b58(&s, 0) + p->mUnk_10;
                s32 r = p->mUnk_14;
                u16 *u;
                s32 i;
                func_020b5124(&t);
                func_020b5148(&t, q, r);
                a->mUnk_bd54 = func_02015550(data_020f18ac,
                                             a->func_ov013_020fa55c(func_020b4fb0(&t, data_ov013_02107ea0)) + 0x1039);
                u = func_020b0b28(&s);
                for (i = 0;; i++) {
                    a->mUnk_bc66[i] = u[i];
                    if (a->mUnk_bc66[i] == 0) {
                        break;
                    }
                }
            } else {
                a->func_ov013_020faf98(0);
                break;
            }
            a->mUnk_b678.func_ov013_02106840(5);
            a->mUnk_b688.func_ov013_02105e08(0);
            a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
            a->func_ov013_021009ac(a->mUnk_bc66);
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50008));
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            func_ov013_02101ff8(a, 0x00d50018, 0x80, 0x68, 0);
            a->mUnk_bd6e = 1;
            break;
        }
        case 1:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
                    data_020f18c8->mUnk_14605 = 0;
                    data_020f18c8->mUnk_14604 = 0;
                    a->mUnk_bd6e = 4;
                }
            }
            break;
        case 3:
            if (func_0208e8e8(&a->mUnk_b540) == 0) {
                a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                a->func_ov013_021009ac(a->mUnk_bc66);
                func_0208e020(a->mUnk_b5f8, 0);
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                a->mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (a->func_ov013_020ff9e4(b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd6e = 10;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                if (func_0208fd3c(a->mUnk_b5f8, b, c)) {
                    func_0208df44(a->mUnk_b5f8, 0, 2, 1, 0, 0);
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(29);
                    a->mUnk_bd6e = 5;
                }
            }
            break;
        case 5:
            if (a->mUnk_b5f8->mUnk_64 == 0) {
                func_0208e020(a->mUnk_b5f8, 1);
                if (a->mUnk_bd54 != 0) {
                    a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d50013));
                    a->func_ov013_020fade4(1, 24, 49, 232, 134);
                    a->mUnk_bd6e = 6;
                } else {
                    a->mUnk_bd6e = 9;
                }
            }
            break;
        case 6:
            if (a->func_ov013_020fac8c()) {
                if (a->mUnk_bd80 == 1) {
                    func_02020214(a, 60);
                    func_020201f0(a, 60);
                    a->func_v85(60);
                    a->mUnk_bd6e = 21;
                } else {
                    a->mUnk_bd6e = 9;
                }
            }
            break;
        case 9:
            if (func_0208e8e8(&a->mUnk_b540) == 0) {
                a->func_ov013_020faeac();
                a->mUnk_bd6e = 9;
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                func_0208e020(a->mUnk_b5f8, 1);
                if (func_0209ade8(a->mUnk_bc48, 0)) {
                    a->func_ov013_020fafb4(6);
                } else {
                    a->func_ov013_020faf98(0);
                }
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0) {
                a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                a->func_ov013_020fade4(1, 24, 49, 232, 134);
                func_0208e020(a->mUnk_b5f8, 1);
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (a->func_ov013_020fac8c()) {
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
        case 21:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *func_ov013_020fdb10(ModeCommu *a, s32 b, s32 c) {
    switch (a->mUnk_bd6e) {
        case 0:
            a->mUnk_bd6e = 4;
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50009));
            a->mUnk_b688.func_ov013_02105de4(1);
            a->mUnk_b678.func_ov013_02106840(7);
            a->mUnk_bd70 = 0;
            a->mUnk_bd60 = 15;
            OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v2(0x87);
            break;
        case 3:
            if (func_0208e8e8(&a->mUnk_b540) == 0) {
                a->func_ov013_020faeac();
                a->mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (a->func_ov013_020ff9e4(b, c) == 0) {
                if (a->mUnk_bd60 != 0) {
                    a->mUnk_bd60 -= 1;
                    if (a->mUnk_bd60 == 0) {
                        a->mUnk_bd60 = 15;
                        a->mUnk_bd70 += 1;
                        OFFSET_PTR(UnkStruct_0210600c, a, 0xb688)->func_ov013_02105d88(0, a->mUnk_bd70);
                    }
                }
                if (a->mUnk_bc50 == 0) {
                    a->func_ov013_020faf98(0);
                } else if (a->mUnk_bd70 == 7) {
                    a->func_ov013_020fafb4(7);
                }
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0) {
                a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                a->func_ov013_020fade4(1, 24, 49, 232, 134);
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (a->func_ov013_020fac8c()) {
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
        case 21:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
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

UnkStruct_0201e8d0B *func_ov013_020fd7b0(ModeCommu *a, s32 b, s32 c) {
    switch (a->mUnk_bd6e) {
        case 0:
            OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x88);
            a->mUnk_b678.func_ov013_02106840(8);
            a->mUnk_b688.func_ov013_02105de4(0);
            OFFSET_PTR(UnkStruct_0210600c, a, 0xb688)->func_ov013_02105d88(1, 0);
            a->func_ov013_02101878(0x00d50017);
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5000b));
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            func_ov013_020fd7b0_inline(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            a->mUnk_bd60 = 120;
            a->mUnk_bd6e = 12;
            break;
        case 12:
            if (a->mUnk_bd60 != 0) {
                a->mUnk_bd60 -= 1;
            } else {
                data_020f4754->mUnk_30 = 0x20;
                a->mUnk_627c = func_0209accc(7);
                func_02099b40(a->mUnk_627c, 2);
                func_02099e20(a->mUnk_627c, 0x012e0016);
                a->mUnk_bd6e = 13;
                a->mUnk_bd9c = 0;
                a->mUnk_bda0 = 0;
            }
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
                Unk020b0aa8A t;
                func_020b0bdc(&t, a->mUnk_bc48, a->mUnk_bc4c);
                if (a->mUnk_bd9c != func_020b0bb0(&t)) {
                    Unk020f18ac *g = data_020f18ac;
                    Unk020f187c *h;
                    func_020155c8(g, (Unk020155c8 *) func_020b0b58(&t, a->mUnk_bd9c));
                    h = data_020f187c;
                    s = func_02001d80(h, func_020b0b58(&t, a->mUnk_bd9c), func_020b0b78(&t, a->mUnk_bd9c),
                                      func_020b0b3c(&t, a->mUnk_bd9c));
                    a->mUnk_bd9c += 1;
                } else {
                    a->mUnk_bd98 = (Unk020f18ac *) ::operator new(0x260c);
                    func_0201579c(data_020f18ac, a->mUnk_bd98);
                    s = func_02001dd8(data_020f187c, a->mUnk_bd98, 0x260c, 0, 0);
                    a->mUnk_bd6e = 14;
                }
            }
            switch (s) {
                case 3:
                case 4:
                case 5:
                    a->func_ov013_020faf54();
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
                        ::operator delete(a->mUnk_bd98);
                        a->mUnk_bd98 = 0;
                    }
                    a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                    data_020f474c->mUnk_20 = (u32) a->mUnk_bc66;
                    a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000d));
                    a->func_ov013_020fade4(0, 24, 49, 232, 134);
                    a->mUnk_bd6e = 10;
                    break;
                case 3:
                case 4:
                case 5:
                    a->func_ov013_020faf54();
                    break;
            }
            break;
        case 10:
            data_020f4754->mUnk_30 = 0x20;
            a->mUnk_627c = func_0209accc(7);
            func_02099b40(a->mUnk_627c, 2);
            func_02099e20(a->mUnk_627c, 0x012e001e);
            a->mUnk_bd6e = 21;
            break;
        case 21:
            break;
    }
    func_02098b48(&a->mUnk_6210);
    return 0;
}

UnkStruct_0201e8d0B *func_ov013_020fd61c(ModeCommu *a, s32 b, s32 c) {
    switch (a->mUnk_bd6e) {
        case 0:
            a->mUnk_bd62 = 0x1c20;
            a->mUnk_bd6e = 4;
            a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
            a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000f));
            a->func_ov013_020fade4(0, 24, 49, 232, 134);
            func_02029f10(a->mUnk_b61c, 200, 104);
            a->mUnk_b61c->func_ov013_02106eb8(1);
            break;
        case 4:
            if (func_ov015_021084a4() * 7 / func_ov015_02108490() == 7 || func_ov015_0210842c() > 1) {
                a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d50010));
                a->mUnk_bd60 = 60;
                a->mUnk_bd6e = 10;
            } else {
                a->mUnk_bd62 -= 1;
                if (a->mUnk_bd62 == 0) {
                    a->mUnk_b61c->func_ov013_02106eb8(0);
                    a->func_ov013_020faeac();
                    a->mUnk_b618->func_ov013_02106eb8(0);
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v4(0);
                    func_ov015_02108784();
                    a->func_ov013_020faf98(0);
                }
            }
            break;
        case 10:
            if (a->mUnk_bd60 != 0) {
                a->mUnk_bd60 -= 1;
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
            a->mUnk_b61c->func_ov013_02106eb8(0);
            a->func_ov013_020faeac();
            a->func_ov013_020fafb4(a->mUnk_bd6d);
            a->mUnk_bd6e = 4;
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *func_ov013_020fd4c4(ModeCommu *a, s32 b, s32 c) {
    switch (a->mUnk_bd6e) {
        case 0:
            a->mUnk_bd6e = 4;
            a->mUnk_b688.func_ov013_02105de4(0);
            a->mUnk_b678.func_ov013_02106840(9);
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, data_ov013_021071cc[a->mUnk_bd74]));
            a->func_ov013_02101878(0x00d50016);
            a->mUnk_bd60 = 60;
            break;
        case 4:
            if (a->mUnk_bd60 != 0) {
                a->mUnk_bd60 -= 1;
                break;
            }
            if (a->func_ov013_020ff9e4(b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
                a->mUnk_bd6e = 10;
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
                a->mUnk_bd6e = 10;
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0) {
                func_02020214(a, 60);
                func_020201f0(a, 60);
                a->func_v85(60);
                a->mUnk_bd6e = 21;
            }
            break;
        case 21:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

#pragma thumb on
UnkStruct_0201e8d0B *func_ov013_020fd164(ModeCommu *a, s32 b, s32 c) {
    func_ov013_02101bc8(a);
    switch (a->mUnk_bd6e) {
        case 0:
            a->func_ov013_020fa420(0x00461028, 20);
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 30, 16, 16);
            func_ov013_021055fc(&a->mUnk_bc18, 1);
            a->func_ov013_02102ee8(data_ov013_02107ec8, 128, 0);
            a->mUnk_bd68 = 2;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
            reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 2;
            func_ov013_02101d70(a);
            a->func_ov013_02102c84(3);
            a->mUnk_bd69 = 2;
            a->mUnk_bd60 = 30;
            a->mUnk_bd6e = 1;
            break;
        case 1:
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50028));
            func_ov013_020fff18(a, a->mUnk_bd94, 0);
            a->mUnk_bd6e = 2;
            break;
        case 2:
            if (a->mUnk_bd68 == 0) {
                if (--a->mUnk_bd60 == 0) {
                    a->mUnk_bd6e = 4;
                    switch (a->mUnk_bd94) {
                        case 0:
                        case 1:
                            func_ov013_021055fc(&a->mUnk_bc18, 2);
                            break;
                        case 2:
                        case 3:
                            func_ov013_021055fc(&a->mUnk_bc18, 3);
                            break;
                        case 4:
                        case 5:
                            func_ov013_021055fc(&a->mUnk_bc18, 4);
                            break;
                        case 6:
                        case 7:
                            func_ov013_021055fc(&a->mUnk_bc18, 5);
                            break;
                        case 8:
                            func_ov013_021055fc(&a->mUnk_bc18, 6);
                            break;
                    }
                }
            }
            break;
        case 4:
            if (a->func_ov013_020ff9e4(b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                func_ov013_021055fc(&a->mUnk_bc18, 8);
                a->mUnk_bd68 = 1;
                a->mUnk_bd69 = 1;
                a->mUnk_bd6e = 11;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                func_ov013_021055fc(&a->mUnk_bc18, 8);
                a->mUnk_bd68 = 1;
                a->mUnk_bd69 = 1;
                a->mUnk_bd6e = 9;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x1d);
            }
            break;
        case 9:
            if (a->mUnk_bd68 == 0 && a->mUnk_bd69 == 0) {
                a->func_ov013_02101a1c();
                a->func_ov013_020fafb4(12);
            }
            break;
        case 11:
            if (a->mUnk_b600->mUnk_64 == 0 && a->mUnk_bd69 == 0) {
                a->func_ov013_02101a1c();
                func_ov013_020faeec(a);
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *func_ov013_020fd3dc(ModeCommu *a, s32 b, s32 c) {
    switch (a->mUnk_bd6e) {
        case 0:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
                    if (func_02098a3c(data_020f4754, a->mUnk_627c)) {
                        delete a->mUnk_627c;
                        a->mUnk_627c = 0;
                    }
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x0a00;
                    a->func_ov013_02102ee8(data_ov013_02107f10, 0, 0);
                    func_ov013_02102e28(a, data_ov013_02107f10);
                    a->mUnk_bd6e = 1;
                    func_020202dc(a, 1);
                }
            }
            break;
        case 1:
            if (func_02020278(a)) {
                data_020f4754->mUnk_30 = 0x20;
                a->mUnk_627c = func_0209accc(6);
                func_02099b40(a->mUnk_627c, 1);
                func_02099e20(a->mUnk_627c, 0x012e0069);
                a->mUnk_bd6e = 4;
            }
            break;
        case 4:
            break;
    }
    func_02098b48(&a->mUnk_6210);
    return 0;
}

#pragma thumb on
UnkStruct_0201e8d0B *func_ov013_020fcb10(ModeCommu *a, s32 b, s32 c) {
    func_ov013_02101c04(a);
    func_ov013_02101b54(a);
    switch (a->mUnk_bd6e) {
        case 0:
            a->func_ov013_02102ee8(data_ov013_02107ee0, 0x80, 0);
            a->mUnk_bd68 = 2;
            a->func_ov013_02101878(0x00d50016);
            a->mUnk_bd69 = 2;
            func_ov013_02102964(a, 1);
            func_ov013_020fff18(a, 9, 0);
            if (a->mUnk_bd6d == 14) {
                a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50030));
                a->mUnk_bd6e = 1;
            } else {
                a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5002c));
                func_ov013_02101e78(a);
                a->mUnk_bd60 = 30;
                a->mUnk_bd6e = 4;
            }
            break;
        case 1:
            if (a->mUnk_bc64 == 0) {
                a->mUnk_bd60 = 10;
                a->mUnk_bd6e = 6;
            }
            break;
        case 4:
            if (a->mUnk_bd68 == 0) {
                if (a->mUnk_bd60 != 0) {
                    a->mUnk_bd60 -= 1;
                    break;
                }
                if (a->func_ov013_020ff9e4(b, c)) {
                    func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                    a->mUnk_bd68 = 1;
                    a->mUnk_bd69 = 1;
                    a->mUnk_bd6e = 10;
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                    if (func_0208fd3c(a->mUnk_b5fc, b, c)) {
                        func_0208df44(a->mUnk_b5fc, 0, 2, 1, 0, 0);
                        a->mUnk_bd69 = 1;
                        a->mUnk_bd6e = 5;
                        OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(29);
                    }
                }
            }
            break;
        case 5:
            if (a->mUnk_b5fc->mUnk_64 == 0) {
                if (a->mUnk_bd69 == 0) {
                    func_ov013_02101a54(a);
                    func_02029f5c(a->mUnk_b620, 1);
                    a->mUnk_bd60 = 10;
                    a->mUnk_bd6e = 6;
                }
            }
            break;
        case 6:
            a->mUnk_bd60 -= 1;
            if (a->mUnk_bd60 == 0) {
                a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50030));
                func_ov013_02100858(a, func_02097f74(data_020f474c, 17, 0x00d5002f));
                func_ov013_02102964(a, 2);
                func_ov013_020fff18(a, 10, 0);
                a->mUnk_bd69 = 2;
                a->mUnk_bd6e = 7;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v2(0x85);
                a->mUnk_bd60 = 0xe10;
                a->mUnk_bd6f = 1;
                func_ov013_020fa440(a);
                func_ov015_02109048();
                func_02029f10(a->mUnk_b618, 0, 0xe0);
                a->mUnk_b618->mUnk_4c = 1;
                a->mUnk_b618->func_ov013_02106eb8(1);
                a->mUnk_bc64 = 1;
            }
            break;
        case 7:
            if (a->func_ov013_020ff9e4(b, c)) {
                if (a->mUnk_bd69 == 0) {
                    func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                    a->mUnk_bd68 = 1;
                    a->mUnk_bd69 = 1;
                    a->mUnk_bd6e = 10;
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
                    if (a->mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                }
            } else {
                switch (a->mUnk_bd6f) {
                    case 1:
                        if (func_ov015_02108e80()) {
                            a->mUnk_bd6f = 2;
                            func_ov015_02108dc8();
                            func_ov013_02100858(a, func_02097f74(data_020f474c, 17, 0x00d50032));
                            func_ov013_020fff18(a, 11, 0);
                            OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x86);
                            a->mUnk_bd60 = 0x1c20;
                            a->mUnk_bd6f = 4;
                        } else {
                            a->mUnk_bd60 -= 1;
                            if (a->mUnk_bd60 == 0) {
                                a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50028));
                                func_ov013_02100858(a, func_02097f74(data_020f474c, 17, 0x00d50033));
                                a->mUnk_bd6f = 6;
                                a->mUnk_bd60 = 60;
                                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v4(0);
                                if (a->mUnk_bc64 != 0) {
                                    func_ov015_02108c9c();
                                }
                            }
                        }
                        break;
                    case 4:
                        a->mUnk_bd60 -= 1;
                        if (a->mUnk_bd60 == 0 || func_ov015_02108d04() == 0) {
                            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50028));
                            func_ov013_02100858(a, func_02097f74(data_020f474c, 17, 0x00d50034));
                            a->mUnk_bd6f = 7;
                            a->mUnk_bd60 = 60;
                            OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v4(0);
                            if (a->mUnk_bc64 != 0) {
                                func_ov015_02108c9c();
                            }
                        } else if (func_ov015_02108e5c()) {
                            OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x39);
                            func_ov013_02100858(a, func_02097f74(data_020f474c, 17, 0x00d5004b));
                            a->mUnk_bd60 = 30;
                            a->mUnk_bd6f = 5;
                        }
                        break;
                    case 5:
                        if (func_ov015_02108cec()) {
                            if (a->mUnk_bd60 != 0) {
                                a->mUnk_bd60 -= 1;
                            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                                s32 r;
                                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(29);
                                r = func_ov015_02108e5c();
                                if (r == 1) {
                                    a->mUnk_bc60 = 0;
                                    func_ov015_02108ec0(func_ov015_02108e24(0));
                                    a->mUnk_bd6e = 8;
                                } else {
                                    a->mUnk_bc60 = r;
                                    a->mUnk_bd6e = 9;
                                }
                                a->mUnk_bd68 = 1;
                                a->mUnk_bd69 = 1;
                            }
                        } else {
                            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50028));
                            func_ov013_02100858(a, func_02097f74(data_020f474c, 17, 0x00d50034));
                            a->mUnk_bd6f = 7;
                            a->mUnk_bd60 = 60;
                            OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v4(0);
                            if (a->mUnk_bc64 != 0) {
                                func_ov015_02108c9c();
                            }
                        }
                        break;
                    case 6:
                    case 7:
                        if (a->mUnk_bd60 != 0) {
                            a->mUnk_bd60 -= 1;
                        } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                            a->mUnk_bd68 = 1;
                            a->mUnk_bd69 = 1;
                            a->mUnk_bd6e = 10;
                            OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
                        }
                        break;
                }
            }
            break;
        case 8: {
            vu16 d = 0;
            MIi_CpuClear16(d, a->mUnk_bc58, 4);
            func_ov015_02108da0(a->mUnk_bc58);
            a->mUnk_bd6e = 9;
            break;
        }
        case 9:
            if (a->mUnk_bd68 == 0) {
                if (a->mUnk_bd69 == 0) {
                    if (a->mUnk_bc60 != 0) {
                        func_ov013_020fafb4(a, 13);
                    } else {
                        func_ov013_020fafb4(a, 14);
                    }
                }
            }
            break;
        case 10:
            OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v4(0);
            a->mUnk_bd6e = 11;
            break;
        case 11:
            if (a->mUnk_b600->mUnk_64 == 0) {
                if (a->mUnk_bd69 == 0) {
                    func_ov013_02101a54(a);
                    func_02029f5c(a->mUnk_b620, 1);
                    func_ov013_020faeec(a);
                }
            }
            break;
    }
    return 0;
}
#pragma thumb off
#pragma thumb on

#pragma thumb on
UnkStruct_0201e8d0B *func_ov013_020fc504(ModeCommu *a, s32 b, s32 c) {
    s32 f = 1;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    vu16 z;
    u8 z2;
    u16 *e;
    CursorObjBase *o;
    func_ov013_02101b54(a);
    switch (a->mUnk_bd6e) {
        case 0:
            a->mUnk_bd78 = func_ov015_02108e5c();
            if (a->mUnk_bd78 != 0) {
                func_ov013_021004f0(a, func_02097f74(data_020f474c, 0x11, 0xd50037));
                a->func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50038));
                func_ov013_02102964(a, 2);
                func_ov013_020fff18(a, 12, a->mUnk_bd78);
                a->mUnk_bd69 = 2;
                if (a->mUnk_bd30 == 0) {
                    a->mUnk_bd30 = (u16 **) func_020b20e8(a->mUnk_bd78 * 4);
                }
                if (a->mUnk_bd58 == 0) {
                    a->mUnk_bd58 = (u32 *) func_020b20e8(a->mUnk_bd78 * 4);
                }
                for (i = 0; i < a->mUnk_bd78; i++) {
                    a->mUnk_bd58[i] = func_ov015_02108e24(i);
                    e = func_ov015_0210a354(a->mUnk_bd58[i]);
                    for (j = 0;; j++) {
                        a->mUnk_6280[i][j] = e[j];
                        if (a->mUnk_6280[i][j] == 0) {
                            break;
                        }
                    }
                    a->mUnk_bd30[i] = a->mUnk_6280[i];
                }
                func_ov013_020fabac(a, a->mUnk_bd78, a->mUnk_bd30);
                a->mUnk_bd60 = 30;
                a->mUnk_bd6e = 1;
            } else {
                if (a->mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                a->func_ov013_02102ee8(data_ov013_02107ee0, 0x80, 0);
                a->mUnk_bd68 = 2;
                a->mUnk_bd60 = 30;
                a->mUnk_bd6e = 18;
            }
            break;
        case 1:
            if (--a->mUnk_bd60 == 0) {
                a->mUnk_bd6e = 4;
            }
            break;
        case 4:
            func_ov013_020fa848(a, b, c, a->mUnk_bd30);
            if (a->mUnk_bd5c != -1) {
                a->mUnk_bc60 = a->mUnk_bd7c + a->mUnk_bd5c;
                func_ov015_02108ec0(a->mUnk_bd58[a->mUnk_bc60]);
                func_0208df44(a->mUnk_b5e4[(a->mUnk_bd7c + a->mUnk_bd5c) % 5], 0, 2, 2, 0, 0);
                a->mUnk_bd6e = 5;
                OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x23);
            } else if (a->func_ov013_020ff9e4(b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, f, 0, 0);
                a->mUnk_bd69 = f;
                a->mUnk_bd6e = 10;
                OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
            }
            break;
        case 5:
            z = 0;
            MIi_CpuClear16(z, a->mUnk_bc58, 4);
            func_ov015_02108da0(a->mUnk_bc58);
            a->mUnk_bd6e = 8;
            break;
        case 8:
            if (a->mUnk_b5e4[(a->mUnk_bd7c + a->mUnk_bd5c) % 5]->mUnk_64 == 0) {
                n = 4;
                if (a->mUnk_bd78 < 5) {
                    n = a->mUnk_bd78;
                }
                z2 = 0;
                for (i = 0; i < n; i++) {
                    j = func_02029ef4(a->mUnk_b5e4[i]);
                    func_0208e468(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], j, i * 28 + 156, z2, 8);
                }
                func_0208e020(a->mUnk_b5e4[(a->mUnk_bd7c + 4) % 5], 1);
                OFFSET_PTR(Unk021033d4B, a, 0xb648)->func_v1(1);
                a->mUnk_bd6e = 9;
            }
            break;
        case 9:
            i = 0;
            k = a->mUnk_bd7c;
            for (; i < 4; i++) {
                o = a->mUnk_b5e4[(k + i) % 5];
                if (o->mUnk_7c != 0 || o->mUnk_7b != 0) {
                    f = 0;
                }
            }
            if (f == 1) {
                if (a->mUnk_bd69 == 0) {
                    func_ov013_02101adc(a);
                    if (a->mUnk_bd30 != 0) {
                        func_020b20b0(a->mUnk_bd30);
                        a->mUnk_bd30 = 0;
                    }
                    if (a->mUnk_bd58 != 0) {
                        func_020b20b0(a->mUnk_bd58);
                        a->mUnk_bd58 = 0;
                    }
                    func_ov013_021004f0(a, func_02097f74(data_020f474c, 0x11, 0xd50000));
                    a->func_ov013_020fafb4(14);
                }
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0) {
                if (a->mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                n = 4;
                if (a->mUnk_bd78 < 5) {
                    n = a->mUnk_bd78;
                }
                z2 = 0;
                for (i = 0; i < n; i++) {
                    j = func_02029ef4(a->mUnk_b5e4[i]);
                    func_0208e468(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], j, i * 28 + 156, z2, 8);
                }
                func_0208e020(a->mUnk_b5e4[(a->mUnk_bd7c + 4) % 5], 1);
                OFFSET_PTR(Unk021033d4B, a, 0xb648)->func_v1(1);
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
            k = 0;
            for (i = 0; i < 4; i++) {
                if (a->mUnk_b5e4 != 0) {
                    o = a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5];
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
                if (a->mUnk_bd69 == 0) {
                    func_ov013_02101adc(a);
                    if (a->mUnk_bd30 != 0) {
                        func_020b20b0(a->mUnk_bd30);
                        a->mUnk_bd30 = 0;
                    }
                    if (a->mUnk_bd58 != 0) {
                        func_020b20b0(a->mUnk_bd58);
                        a->mUnk_bd58 = 0;
                    }
                    func_ov013_021004f0(a, func_02097f74(data_020f474c, 0x11, 0xd50000));
                    func_ov013_020faeec(a);
                }
            }
            break;
        case 18:
            func_ov013_02100858(a, func_02097f74(data_020f474c, 0x11, 0xd5004a));
            a->mUnk_bd6e = 20;
            break;
        case 20:
            if (a->mUnk_bd68 == 0) {
                if (a->mUnk_bd60 != 0) {
                    a->mUnk_bd60--;
                } else if (a->func_ov013_020ff9e4(b, c)) {
                    func_0208df44(a->mUnk_b600, 0, 2, f, 0, 0);
                    OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                    a->mUnk_bd68 = f;
                    if (a->mUnk_bd66 != 0x100) {
                        a->mUnk_bd69 = f;
                    }
                    a->mUnk_bd6e = 11;
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                    OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                    a->mUnk_bd68 = f;
                    if (a->mUnk_bd66 != 0x100) {
                        a->mUnk_bd69 = f;
                    }
                    a->mUnk_bd6e = 11;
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

UnkStruct_0201e8d0B *func_ov013_020fbebc(ModeCommu *a, s32 b, s32 c) {
    s32 r;
    func_ov013_02101c38(a, 0x80, 0x6e);
    func_ov013_02101b54(a);
    switch (a->mUnk_bd6e) {
        case 0:
            if (func_ov015_02108cec()) {
                if (func_ov015_02108d40()) {
                    a->func_ov013_02102ee8(data_ov013_02107ef8, 0x80, 0);
                    a->mUnk_bd68 = 2;
                    a->func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd5003c));
                    func_ov013_02102964(a, 2);
                    func_ov013_020fff18(a, 13, 0);
                    a->mUnk_bd69 = 2;
                    reg_G2_WIN1H = 0x10f0;
                    reg_G2_WIN1V = 0x50c0;
                    func_ov013_020fbebc_inline(0x1d, TRUE);
                    func_ov013_020fbebc_inline2(0x1f, TRUE);
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                    func_ov013_02101ff8(a, 0xd5003b, 0x80, 0x6e - a->mUnk_bd64, 3);
                    a->mUnk_bd60 = 30;
                    a->mUnk_bd6e = 1;
                }
            } else {
                a->mUnk_bd6e = 18;
            }
            break;
        case 1:
            if (a->mUnk_bd60 == 30) {
                func_ov013_02100648(a, 0);
            }
            r = 0x50 - a->mUnk_bd64;
            if (r < 0) {
                r = 0;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (--a->mUnk_bd60 == 0) {
                a->mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov015_02108cec() == 0) {
                a->mUnk_bd68 = 1;
                a->mUnk_bd6e = 18;
            } else if (a->func_ov013_020ff9e4(b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd6e = 10;
                OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                if (func_0208fd3c(a->mUnk_b5f8, b, c)) {
                    func_0208df44(a->mUnk_b5f8, 0, 2, 1, 0, 0);
                    a->mUnk_bd6e = 5;
                    OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x1d);
                }
            }
            break;
        case 5:
            if (a->mUnk_b5f8->mUnk_64 == 0) {
                a->mUnk_bd6e = 8;
                a->func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd5003e));
                reg_G2_WIN0H = 0x18e8;
                reg_G2_WIN0V = 0x548f;
                reg_G2_WININ = (reg_G2_WININ & ~0x3f) | 0x12;
                func_ov013_020fbebc_inline2(0x1f, TRUE);
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, -8);
                func_0208ee58(&a->mUnk_b540, 0x1b, 0x80, 0x7d, 30, 0);
                if (a->mUnk_b540.mUnk_48[0] != 0) {
                    func_0208f600(a->mUnk_b540.mUnk_48[0], 90, 0x7d);
                }
                if (a->mUnk_b540.mUnk_48[1] != 0) {
                    func_0208f600(a->mUnk_b540.mUnk_48[1], 160, 0x7d);
                }
                func_ov013_02100cc0(a);
                a->mUnk_bd80 = -1;
            }
            break;
        case 18:
            r = 0x50 - a->mUnk_bd64;
            if (r < 0) {
                r += 0x200;
            }
            if (r > 192) {
                r = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (a->mUnk_bd68 == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                func_ov013_02101a98(a);
                a->func_ov013_02102ee8(data_ov013_02107ee0, 0x80, 0);
                a->mUnk_bd68 = 2;
                a->mUnk_bd60 = 30;
                if (a->mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                a->mUnk_bd6e = 19;
            }
            break;
        case 19:
            func_ov013_02100858(a, func_02097f74(data_020f474c, 0x11, 0xd5004a));
            a->mUnk_bd6e = 20;
            break;
        case 20:
            if (a->mUnk_bd68 == 0) {
                if (a->mUnk_bd60 != 0) {
                    a->mUnk_bd60--;
                } else if (a->func_ov013_020ff9e4(b, c)) {
                    func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                    OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                    a->mUnk_bd68 = 1;
                    if (a->mUnk_bd66 != 0x100) {
                        a->mUnk_bd69 = 1;
                    }
                    a->mUnk_bd6e = 21;
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                    OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                    a->mUnk_bd68 = 1;
                    if (a->mUnk_bd66 != 0x100) {
                        a->mUnk_bd69 = 1;
                    }
                    a->mUnk_bd6e = 21;
                }
            }
            break;
        case 8:
            if (a->mUnk_bd80 == -1) {
                if (func_ov015_02108cec() == 0) {
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                    func_0208e938(&a->mUnk_b540, 0, 6, 6, 2, 10, 5);
                    a->mUnk_bd68 = 1;
                    a->mUnk_bd6e = 18;
                } else {
                    a->func_ov013_020fac8c();
                }
            } else if (func_0208e8e8(&a->mUnk_b540) == 0) {
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                if (a->mUnk_bd80 == 0) {
                    a->mUnk_bd6e = 9;
                    a->mUnk_bd68 = 1;
                    a->mUnk_bd69 = 1;
                } else {
                    a->mUnk_bd6e = 10;
                }
            }
            break;
        case 9:
            r = 0x50 - a->mUnk_bd64;
            if (r < 0) {
                r += 0x200;
            }
            if (r > 192) {
                r = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (a->mUnk_bd68 == 0 && a->mUnk_bd69 == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                func_ov013_02101a98(a);
                a->func_ov013_020fafb4(15);
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0 && func_0208e8e8(&a->mUnk_b540) == 0) {
                if (a->mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                a->mUnk_bd68 = 1;
                a->mUnk_bd69 = 1;
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
        case 21:
            r = 0x50 - a->mUnk_bd64;
            if (r < 0) {
                r += 0x200;
            }
            if (r > 192) {
                r = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (a->mUnk_bd68 == 0 && a->mUnk_bd69 == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                func_ov013_02101a98(a);
                func_ov013_020faeec(a);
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

UnkStruct_0201e8d0B *func_ov013_020fb840(ModeCommu *a, s32 b, s32 c) {
    vu16 z;
    s32 i;
    u16 *p;
    Unk020194b0 *g;
    Unk020f18ac *q;
    u32 n;
    func_ov013_02101bc8(a);
    func_ov013_02101b94(a);
    func_ov013_02101b54(a);
    switch (a->mUnk_bd6e) {
        case 0:
            func_ov013_021055fc(&a->mUnk_bc18, 1);
            a->func_ov013_02102ee8(data_ov013_02107ec8, 0x80, 0);
            a->mUnk_bd68 = 2;
            a->func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50042));
            a->func_ov013_02102c84(4);
            func_ov013_020ffc40(a, 0);
            a->mUnk_bd69 = 2;
            func_ov013_02101c6c(a);
            func_ov013_02101d70(a);
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            func_ov013_020fb840_inline(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            a->mUnk_bd60 = 30;
            a->mUnk_bd6e = 1;
            break;
        case 1:
            if (a->mUnk_bd68 == 0) {
                if (--a->mUnk_bd60 == 0) {
                    OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v2(0x85);
                    z = 0;
                    MIi_CpuClear16(z, a->mUnk_bc5c, 4);
                    n = data_020f18ac->mUnk_0010;
                    g = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]];
                    p = &g->mUnk_002;
                    for (i = 0; p[i] != 0; i++) {
                        ((u16 *) a->mUnk_bc5c)[i] = p[i];
                    }
                    for (i = 0; i < 8; i++) {
                        ((u16 *) ((u8 *) a->mUnk_bc5c + 24))[7 - i] = n % 10 + 48;
                        n = n / 10;
                    }
                    func_ov015_02108df8(a->mUnk_bc5c, 4, 1);
                    a->mUnk_bd60 = 0xe10;
                    a->mUnk_bd6e = 4;
                }
            }
            break;
        case 4:
            if (func_ov015_02108d70()) {
                OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v4(0);
                func_ov013_021055fc(&a->mUnk_bc18, 7);
                a->func_ov013_02101878(0xd50015);
                func_02015294(data_020f18ac);
                a->mUnk_bd6e = 12;
            } else {
                if (--a->mUnk_bd60 == 0 || !func_ov015_02108cec()) {
                    if (a->mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v4(0);
                    a->mUnk_bd6e = 18;
                    a->mUnk_bd68 = 1;
                    func_ov013_021055fc(&a->mUnk_bc18, 8);
                }
            }
            break;
        case 12:
            a->mUnk_bd98 = (Unk020f18ac *) ::operator new(0x260c);
            func_0201579c(data_020f18ac, a->mUnk_bd98);
            i = func_02001dd8(data_020f187c, a->mUnk_bd98, 0x260c, 0, 1);
            switch (i) {
                case 3:
                case 4:
                case 5:
                    if (a->mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    a->func_ov013_020faf54();
                    break;
                default:
                    a->mUnk_bd6e = 14;
                    break;
            }
            break;
        case 14:
            switch (func_02001d0c(data_020f187c)) {
                case 0:
                    func_ov015_02108df8(a->mUnk_bc5c, 4, 2);
                    a->mUnk_bd6e = 15;
                    a->mUnk_bd60 = 0xe10;
                    break;
                case 3:
                case 4:
                case 5:
                    if (a->mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    a->func_ov013_020faf54();
                    break;
            }
            break;
        case 15:
            if (func_ov015_02108d70()) {
                if (a->mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                i = func_02001f54(data_020f187c, a->mUnk_bd98, 0);
                switch (i) {
                    case 3:
                    case 4:
                    case 5:
                        OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v4(0);
                        a->func_ov013_020faf54();
                        break;
                    default:
                        if (a->mUnk_bd98 != 0) {
                            ::operator delete(a->mUnk_bd98);
                            a->mUnk_bd98 = 0;
                        }
                        a->mUnk_bd60 = 30;
                        a->mUnk_bd6e = 10;
                        break;
                }
            } else {
                if (--a->mUnk_bd60 == 0) {
                    OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v4(0);
                    if (a->mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    q = (Unk020f18ac *) ::operator new(0x56e0);
                    if (func_02001f94(data_020f187c, q, 0x260c, 0) == 0) {
                        func_02015730(data_020f18ac, q);
                    }
                    ::operator delete(q);
                    a->mUnk_bd6e = 18;
                    a->mUnk_bd68 = 1;
                }
            }
            break;
        case 18:
            if (a->mUnk_bd68 == 0) {
                a->func_ov013_02101a1c();
                a->func_ov013_02102ee8(data_ov013_02107ee0, 0x80, 0);
                a->mUnk_bd68 = 2;
                a->mUnk_bd60 = 30;
                a->mUnk_bd6e = 19;
            }
            break;
        case 19:
            func_ov013_02100858(a, func_02097f74(data_020f474c, 0x11, 0xd50049));
            a->func_ov013_02100398((u16 *) data_ov013_02107060);
            a->mUnk_bd6e = 20;
            break;
        case 20:
            if (a->mUnk_bd68 == 0) {
                if (a->mUnk_bd60 != 0) {
                    if (--a->mUnk_bd60 == 0) {
                        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                        G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, 0);
                    }
                } else {
                    if (a->func_ov013_020ff9e4(b, c)) {
                        OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                        func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                        a->mUnk_bd68 = 1;
                        a->mUnk_bd69 = 1;
                        a->mUnk_bd6e = 11;
                    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                        OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                        a->mUnk_bd68 = 1;
                        a->mUnk_bd69 = 1;
                        a->mUnk_bd6e = 11;
                    }
                }
            }
            break;
        case 10:
            if (a->mUnk_bd68 == 0) {
                if (a->mUnk_bd60 != 0) {
                    if (a->mUnk_bd60 == 30) {
                        a->func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50043));
                    }
                    if (--a->mUnk_bd60 != 0) {
                        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                        G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, 0);
                    }
                } else {
                    if (a->func_ov013_020ff9e4(b, c)) {
                        OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                        func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                        func_02020214(a, 60);
                        func_020201f0(a, 60);
                        a->func_v85(60);
                        a->mUnk_bd6e = 21;
                    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                        OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                        func_02020214(a, 60);
                        func_020201f0(a, 60);
                        a->func_v85(60);
                        a->mUnk_bd6e = 21;
                    }
                }
            }
            break;
        case 11:
            if (a->mUnk_b600->mUnk_64 == 0 && a->mUnk_bd68 == 0 && a->mUnk_bd69 == 0) {
                a->func_ov013_02101a1c();
                func_ov013_021019e4(a);
                func_ov013_020faeec(a);
            }
            break;
        case 21:
            if (a->mUnk_b600->mUnk_64 == 0) {
                if (func_02020278(a)) {
                    if (func_0202025c(a)) {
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
UnkStruct_0201e8d0B *func_ov013_020faff0(ModeCommu *a, s32 b, s32 c) {
    s32 s;
    if (a->mUnk_bc34 != 0) {
        func_ov013_02104b70(a->mUnk_bc34, a->mUnk_bc38, a->mUnk_bd64, a->mUnk_bd66);
    }
    switch (a->mUnk_bd6e) {
        case 0:
            OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v4(0);
            OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x88);
            a->mUnk_b678.func_ov013_02106840(8);
            a->mUnk_b688.func_ov013_02105de4(0);
            OFFSET_PTR(UnkStruct_0210600c, a, 0xb688)->func_ov013_02105d88(1, 0);
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5000b));
            func_02015254(data_020f18ac);
            a->mUnk_bd60 = 120;
            a->mUnk_bd6e = 12;
            break;
        case 12:
            if (a->mUnk_bd60 != 0) {
                a->mUnk_bd60--;
            } else {
                data_020f4754->mUnk_30 = 0x20;
                a->mUnk_627c = func_0209accc(7);
                func_02099b40(a->mUnk_627c, 2);
                func_02099e20(a->mUnk_627c, 0x012e0016);
                a->mUnk_bd6e = 13;
                a->mUnk_bd9c = 0;
                a->mUnk_bda0 = 0;
            }
            break;
        case 13:
            if (a->mUnk_bda0 != 0) {
                s = func_02001d0c(data_020f187c);
                if (s == 0) {
                    a->mUnk_bda0 = 0;
                }
            }
            if (a->mUnk_bda0 == 0) {
                a->mUnk_bd98 = (Unk020f18ac *) ::operator new(0x260c);
                func_0201579c(data_020f18ac, a->mUnk_bd98);
                s = func_02001dd8(data_020f187c, a->mUnk_bd98, 0x260c, 0, 0);
                a->mUnk_bd6e = 14;
            }
            switch (s) {
                case 3:
                case 4:
                case 5:
                    a->func_ov013_020faf54();
                    break;
            }
            break;
        case 14:
            switch (func_02001d0c(data_020f187c)) {
                case 0:
                    a->mUnk_627c->mUnk_4d |= 7;
                    if (func_02098a3c(data_020f4754, a->mUnk_627c)) {
                        delete a->mUnk_627c;
                    }
                    if (a->mUnk_bd98 != 0) {
                        ::operator delete(a->mUnk_bd98);
                        a->mUnk_bd98 = 0;
                    }
                    a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                    data_020f474c->mUnk_20 = (u32) data_ov013_021074dc;
                    a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000d));
                    a->func_ov013_020fade4(0, 24, 49, 232, 134);
                    a->mUnk_bd6e = 10;
                    break;
                case 3:
                case 4:
                case 5:
                    a->func_ov013_020faf54();
                    break;
            }
            break;
        case 10:
            data_020f4754->mUnk_30 = 0x20;
            a->mUnk_627c = func_0209accc(7);
            func_02099b40(a->mUnk_627c, 2);
            func_02099e20(a->mUnk_627c, 0x012e001e);
            a->mUnk_bd6e = 21;
            break;
        case 21:
            break;
    }
    func_02098b48(&a->mUnk_6210);
    return 0;
}

static inline void func_ov013_020fb2ac_inline(s32 a, BOOL b) {
    u32 t = (reg_G2_WININ & ~0x3f) | a;
    if (b) {
        t |= 0x20;
    }
    reg_G2_WININ = t;
}

UnkStruct_0201e8d0B *func_ov013_020fb2ac(ModeCommu *a, s32 b, s32 c) {
    if (a->mUnk_bc34 != 0) {
        func_ov013_02104b70(a->mUnk_bc34, a->mUnk_bc38, a->mUnk_bd64, a->mUnk_bd66);
    }
    switch (a->mUnk_bd6e) {
        case 0:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0, 16, 16);
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            func_ov013_020fb2ac_inline(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            a->mUnk_b688.func_ov013_02105e08(0);
            a->mUnk_b678.func_ov013_02106840(7);
            a->mUnk_bd60 = 30;
            a->mUnk_bd6e = 1;
            break;
        case 1:
            if (a->mUnk_b678.mUnk_04[0]->mUnk_2e9 == 0 && a->mUnk_b678.mUnk_04[1]->mUnk_2e9 == 0) {
                if (--a->mUnk_bd60 == 0) {
                    a->mUnk_b688.func_ov013_02105de4(1);
                    a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50009));
                    OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v2(0x87);
                    a->mUnk_bd60 = 0;
                    a->mUnk_bd6e = 4;
                }
            }
            break;
        case 4:
            if (++a->mUnk_bd60 >= 15) {
                if (++a->mUnk_bd70 == 8) {
                    a->mUnk_bd6e = 9;
                } else {
                    a->mUnk_bd60 = 0;
                    OFFSET_PTR(UnkStruct_0210600c, a, 0xb688)->func_ov013_02105d88(0, a->mUnk_bd70);
                }
            }
            break;
        case 9:
            if (a->mUnk_bd68 == 0 && a->mUnk_bd69 == 0) {
                a->func_ov013_020fafb4(18);
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *func_ov013_020fb490(ModeCommu *a, s32 b, s32 c) {
    s32 e = 0;
    void *p;
    vu16 z;
    vu16 y;
    if (a->mUnk_bc34 != 0) {
        e = func_ov013_02104b70(a->mUnk_bc34, a->mUnk_bc38, a->mUnk_bd64, a->mUnk_bd66);
    }
    switch (a->mUnk_bd6e) {
        case 0:
            reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
            reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 2;
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 0x3f, 16, 16);
            a->func_ov013_02102ee8(data_ov013_02107eb0, 128, 0);
            a->mUnk_bd68 = 2;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            a->func_ov013_02102c84(5);
            a->mUnk_bd69 = 2;
            a->mUnk_bd60 = 30;
            a->mUnk_bd6e = 1;
            p = ::operator new(0x30);
            if (p != 0) {
                p = func_ov013_02104e70(p, 12);
            }
            a->mUnk_bc34 = p;
            a->mUnk_bc38 = (u16 *) func_020b20e8(26);
            z = 0;
            MIi_CpuClear16(z, a->mUnk_bc38, 26);
            func_ov013_02100b00(a, a->mUnk_bc38);
            break;
        case 1:
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5004f));
            func_ov013_020ffaec(a);
            a->mUnk_bd6e = 2;
            break;
        case 2:
            if (a->mUnk_bd68 == 0) {
                if (--a->mUnk_bd60 == 0) {
                    a->mUnk_bd6e = 4;
                    *OFFSET_PTR(u8, a->mUnk_bc34, 0x2a) = 1;
                }
            }
            break;
        case 4:
            if (a->func_ov013_020ff9e4(b, c)) {
                *OFFSET_PTR(u8, a->mUnk_bc34, 0x2a) = 0;
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd68 = 1;
                a->mUnk_bd69 = 1;
                a->mUnk_bd6e = 11;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
            } else {
                if (e != 0) {
                    *OFFSET_PTR(u8, a->mUnk_bc34, 0x2a) = 0;
                    if (func_ov013_02106fa0(a->mUnk_bc38, 12)) {
                        a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50050));
                        a->mUnk_bd6e = 6;
                        a->mUnk_bd60 = 10;
                    } else {
                        a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50052));
                        a->mUnk_bd6e = 5;
                    }
                }
                if (*OFFSET_PTR(u8, a->mUnk_bc34, 0x2b) != 0) {
                    func_ov013_02100b00(a, a->mUnk_bc38);
                }
            }
            break;
        case 5:
            if (a->func_ov013_020ff9e4(b, c)) {
                *OFFSET_PTR(u8, a->mUnk_bc34, 0x2a) = 0;
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd68 = 1;
                a->mUnk_bd69 = 1;
                a->mUnk_bd6e = 11;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                y = 0;
                MIi_CpuClear16(y, a->mUnk_bc38, 26);
                ((UnkStruct_021048b0 *) a->mUnk_bc34)->func_ov013_02104df8();
                *OFFSET_PTR(u8, a->mUnk_bc34, 0x2a) = 1;
                func_ov013_02100b00(a, a->mUnk_bc38);
                a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5004f));
                a->mUnk_bd6e = 4;
            }
            break;
        case 6:
            if (--a->mUnk_bd60 == 0) {
                a->mUnk_bd68 = 1;
                a->mUnk_bd6e = 9;
            }
            break;
        case 9:
            if (a->mUnk_bd68 == 0 && a->mUnk_bd69 == 0) {
                reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
                reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
                a->func_ov013_020fafb4(17);
            }
            break;
        case 11:
            if (a->mUnk_b600->mUnk_64 == 0 && a->mUnk_bd69 == 0) {
                p = a->mUnk_bc34;
                if (p != 0) {
                    func_ov013_02104e0c(p);
                    ::operator delete(p);
                }
                a->mUnk_bc34 = 0;
                func_020b20b0(a->mUnk_bc38);
                a->mUnk_b678.func_ov013_02106840(1);
                reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
                reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
                a->func_ov013_020fafb4(0);
            }
            break;
    }
    return 0;
}
#pragma thumb off
#pragma thumb on
