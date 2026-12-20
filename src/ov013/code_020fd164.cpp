#include "ov013/code_020fd164.h"
#include "ov013/code_020fa000.h"
#include "ov013/code_020faeec.h"
#include "ov013/code_02102000.h"
#include "main/code_02097f74.h"
#include "main/code_0208de18.h"
#include "main/code_02001af4.h"
#include "main/code_02098ad4.h"
#include "main/code_02098a3c.h"
#include "main/code_02099b40.h"
#include "main/code_02099cc0.h"
#include "main/code_0209abc0.h"
#include "main/code_020202dc.h"
#include "main/code_020b20b0.h"
#include "main/code_02074ad4.h"
#include "registers.h"
#include "code_020c39b8.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_020faff0.h"
#include "ov013/code_020fb840.h"
#include "ov013/code_020ffa38.h"
#include "ov013/code_02101b54.h"
#include "main/code_0209a708.h"
#include "main/code_02085d20.h"
#include "ov013/code_02102e28.h"
#include "ov013/code_020fa3a0_ov013.h"

#pragma thumb on
UnkStruct_0201e8d0B *func_ov013_020fd164(UnkStruct_021033d4 *a, s32 b, s32 c) {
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

UnkStruct_0201e8d0B *func_ov013_020fd3dc(UnkStruct_021033d4 *a, s32 b, s32 c) {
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
