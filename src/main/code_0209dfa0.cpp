#include "main/code_0209dfa0.h"
#include "main/code_0209cfd4.h"
#include "main/code_02003260.h"
#include "main/code_0201950c.h"
#include "main/code_020346f0.h"
#include "main/code_020893d8.h"

#pragma thumb on

s32 func_0209dfa0(UnkStruct_020a2fb4 *a, s32 b) {
    switch (a->mUnk_34[a->mUnk_28--]) {
        case 0: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 y = a->mUnk_34[a->mUnk_28--];
            Unk0209cfd4B *d = (Unk0209cfd4B *) data_020f18b8;
            d->mUnk_18 = x;
            d->mUnk_1c = y;
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 1: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            ((Unk0209cfd4B *) data_020f18b8)->mUnk_20 = x;
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 2: {
            u8 *r = &data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0;
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 v = x > 0x1000 ? (*(r + (x - 0x1000) * 8 + 0x7cc) == 0 ? 1 : 0) : 0;
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
        case 3: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            u8 *r = &data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0;
            if (x > 0x1000) {
                *(r + (x - 0x1000) * 8 + 0x7cc) = 0;
                func_0201950c(r);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 4: {
            u8 *r = &data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0;
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 v = x > 0x1000 ? (*(r + (x - 0x1000) * 8 + 0x7cc) == 1 ? 1 : 0) : 0;
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
        case 5: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            u8 *r = &data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0;
            if (x > 0x1000) {
                *(r + (x - 0x1000) * 8 + 0x7cc) = 1;
                func_0201950c(r);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 6: {
            u8 *r = &data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0;
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 v = x > 0x1000 ? (*(r + (x - 0x1000) * 8 + 0x7cc) == 2 ? 1 : 0) : 0;
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
        case 7: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            u8 *r = &data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0;
            if (x > 0x1000) {
                *(r + (x - 0x1000) * 8 + 0x7cc) = 2;
                func_0201950c(r);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 8: {
            u8 *r = &data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0;
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 v = x > 0x1000 ? (*(r + (x - 0x1000) * 8 + 0x7cc) == 3 ? 1 : 0) : 0;
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
        case 9: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            u8 *r = &data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0;
            if (x > 0x1000) {
                *(r + (x - 0x1000) * 8 + 0x7cc) = 3;
                func_0201950c(r);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 10: {
            u8 *r = &data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0;
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 v = x > 0x1000 ? (*(r + (x - 0x1000) * 8 + 0x7cc) == 4 ? 1 : 0) : 0;
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
        case 11: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            u8 *r = &data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0;
            if (x > 0x1000) {
                *(r + (x - 0x1000) * 8 + 0x7cc) = 4;
                func_0201950c(r);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 12: {
            u8 *r = &data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0;
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 v = x > 0x1000 ? (*(r + (x - 0x1000) * 8 + 0x7cc) == 5 ? 1 : 0) : 0;
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
        case 13: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            u8 *r = &data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0;
            if (x > 0x1000) {
                *(r + (x - 0x1000) * 8 + 0x7cc) = 5;
                if (x > 0x1000) {
                    *(r + (x - 0x1000) * 8 + 0x7cd) = 1;
                    func_0201950c(r);
                }
                func_0201950c(r);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 14: {
            u8 *r = &data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0;
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 v = x > 0x1000 ? (*(r + (x - 0x1000) * 8 + 0x7cd) != 0 ? 1 : 0) : 0;
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
        case 15: {
            u8 *r = &data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0;
            a->mUnk_34[++a->mUnk_28] = func_02018fcc(r) != 0x1000 ? 1 : 0;
            break;
        }
        case 16:
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 17:
            data_020f18c8->vfunc_3();
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 18: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            data_020f18c8->vfunc_4(a->mUnk_34[a->mUnk_28--], x);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 19: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            data_020f18c8->vfunc_5(a->mUnk_34[a->mUnk_28--], x);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 20: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            if (b == 0) {
                data_020f18c8->vfunc_58(a->mUnk_160, x);
                return 1;
            }
            if (data_020f18c8->vfunc_59(a->mUnk_160) == 0) {
                return 1;
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 21: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 j = a->mUnk_28--;
            Unk0209cfd4B *d = (Unk0209cfd4B *) data_020f18b8;
            d->mUnk_24 = a->mUnk_34[j];
            d->mUnk_28 = x;
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 22:
            data_020f18c8->vfunc_6();
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        default:
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
    }
    return 3;
}

#pragma thumb off
