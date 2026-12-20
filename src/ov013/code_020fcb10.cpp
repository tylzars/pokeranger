#include "ov013/code_020fcb10.h"
#include "ov013/code_020fa000.h"
#include "ov013/code_020ff000.h"
#include "ov013/code_02100000.h"
#include "ov013/code_02101000.h"
#include "ov013/code_02102000.h"
#include "ov013/code_02106000.h"
#include "ov013/unk_02107000.h"
#include "ov015/code_02108400.h"
#include "main/code_02074ad4.h"
#include "main/code_02097f74.h"
#include "main/code_0208de18.h"
#include "main/code_0208fcd0.h"
#include "main/code_02001af4.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"
#include "code_020c833c.h"
#include "ov013/code_020fa440.h"
#include "main/code_0201dba4.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "ov013/code_020faff0.h"
#include "ov013/code_020ffa38.h"
#include "ov013/code_021004f0.h"
#include "ov013/code_02102570.h"

#pragma thumb on
// non-matching: regs: at +0x23c the store through the pointer at mUnk_b618 keeps the constant in r2 and the pointer in
// r1 where r1 and r2 are the other way round; at +0x4c8 the store of 0 to mUnk_bc60 uses r1 for the value and r0 for
// the offset where r0 and r1 are the other way round
UnkStruct_0201e8d0B *func_ov013_020fcb10(UnkStruct_021033d4 *a, s32 b, s32 c) {
    func_ov013_02101c04(a);
    func_ov013_02101b54(a);
    switch (a->mUnk_bd6e) {
        case 0:
            func_ov013_02102ee8(a, data_ov013_02107ee0, 0x80, 0);
            a->mUnk_bd68 = 2;
            func_ov013_02101878(a, 0x00d50016);
            a->mUnk_bd69 = 2;
            func_ov013_02102964(a, 1);
            func_ov013_020fff18(a, 9, 0);
            if (a->mUnk_bd6d == 14) {
                func_ov013_02100398(a, func_02097f74(data_020f474c, 17, 0x00d50030));
                a->mUnk_bd6e = 1;
            } else {
                func_ov013_02100398(a, func_02097f74(data_020f474c, 17, 0x00d5002c));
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
                if (func_ov013_020ff9e4(a, b, c)) {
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
                func_ov013_02100398(a, func_02097f74(data_020f474c, 17, 0x00d50030));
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
                func_ov013_02106eb8(a->mUnk_b618);
                a->mUnk_bc64 = 1;
            }
            break;
        case 7:
            if (func_ov013_020ff9e4(a, b, c)) {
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
                                func_ov013_02100398(a, func_02097f74(data_020f474c, 17, 0x00d50028));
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
                            func_ov013_02100398(a, func_02097f74(data_020f474c, 17, 0x00d50028));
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
                            func_ov013_02100398(a, func_02097f74(data_020f474c, 17, 0x00d50028));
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
