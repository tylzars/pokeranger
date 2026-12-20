#include "ov013/code_020fe7e4.h"
#include "ov013/code_020fa000.h"
#include "ov013/code_02106000.h"
#include "main/code_0208de18.h"
#include "main/code_02074ad4.h"
#include "main/code_02097f74.h"
#include "main/code_0208e8bc.h"
#include "main/code_020201f0.h"
#include "main/code_02029ee4.h"
#include "ov015/code_02108400.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_020fa598.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_02106be8.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "ov013/code_020faff0.h"

#pragma thumb on
UnkStruct_0201e8d0B *func_ov013_020fe7e4(UnkStruct_021033d4 *a, s32 b, s32 c) {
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
