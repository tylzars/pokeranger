#include "main/code_020b6508.h"
#include "code_020c1f28.h"
#include "vram_bank_display_setup.h"
#include "code_020c2540.h"
#include "code_020c2678.h"
#include "code_020c26b0.h"
#include "code_020c273c.h"
#include "code_020c2910.h"
#include "code_020c2b08.h"
#include "code_020c39b8.h"
#include "code_020c44b4.h"
#include "vram_load_2d_graphics.h"
#include "code_020c46fc.h"
#include "code_020c4fd4.h"
#include "code_020c5034.h"
#include "code_020c5094.h"
#include "code_020c5344.h"
#include "code_020c54f0.h"
#include "vram_load_3d_graphics.h"
#include "code_020c5678.h"
#include "main/code_02078df0.h"
#include "main/code_020c2000.h"
#include "main/code_020c4000.h"
#include "main/code_020c5000.h"
#include "registers.h"
#include "main/code_020b0be8.h"
#include "main/code_02000b88.h"

#pragma optimize_for_size off
#pragma thumb off

enum Unk020b6780A { Unk020b6780A_0 };

void func_020b6780(void *a, Unk020b6780 *b) {
    switch (b->mUnk_00) {
        case 1:
            GX_SetBankForBG(b->mUnk_04);
            return;
        case 2:
            GX_SetBankForOBJ(b->mUnk_04);
            return;
        case 3:
            GX_SetBankForBGExtPltt(b->mUnk_04);
            return;
        case 4:
            GX_SetBankForOBJExtPltt(b->mUnk_04);
            return;
        case 5:
            GX_SetBankForTex(b->mUnk_04);
            return;
        case 6:
            GX_SetBankForTexPltt(b->mUnk_04);
            return;
        case 7:
            GX_SetBankForClearImage(b->mUnk_04);
            return;
        case 8:
            GX_SetBankForSubBG(b->mUnk_04);
            return;
        case 9:
            GX_SetBankForSubOBJ(b->mUnk_04);
            return;
        case 10:
            GX_SetBankForSubBGExtPltt(b->mUnk_04);
            return;
        case 11:
            GX_SetBankForSubOBJExtPltt(b->mUnk_04);
            return;
        case 12:
            GX_SetBankForARM7(b->mUnk_04);
            return;
        case 13:
            GX_SetBankForLCDC(b->mUnk_04);
            return;
        case 14:
            GX_ResetBankForBG();
            return;
        case 15:
            GX_ResetBankForOBJ();
            return;
        case 16:
            GX_ResetBankForBGExtPltt();
            return;
        case 17:
            GX_ResetBankForOBJExtPltt();
            return;
        case 18:
            GX_ResetBankForTex();
            return;
        case 19:
            GX_ResetBankForTexPltt();
            return;
        case 20:
            GX_ResetBankForClearImage();
            return;
        case 21:
            GX_ResetBankForSubBG();
            return;
        case 22:
            GX_ResetBankForSubOBJ();
            return;
        case 23:
            GX_ResetBankForSubBGExtPltt();
            return;
        case 24:
            GX_ResetBankForSubOBJExtPltt();
            return;
        case 25:
            func_020c25b8();
            return;
        case 26:
            func_020c2448();
            return;
        case 27:
            func_020c2434();
            return;
        case 28:
            func_020c2410();
            return;
        case 29:
            func_020c23ec();
            return;
        case 30:
            func_020c23d8();
            return;
        case 31:
            func_020c23c4();
            return;
        case 32:
            func_020c23b0();
            return;
        case 33:
            func_020c2374();
            return;
        case 34:
            func_020c2360();
            return;
        case 35:
            func_020c2338();
            return;
        case 36:
            func_020c2310();
            return;
        case 37:
            func_020c239c();
            return;
        case 38:
            func_020c2388();
            return;
        case 39:
            GX_SetGraphicsMode(b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 43:
            GX_DispOff();
            return;
        case 42:
            GX_DispOn();
            return;
        case 40:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | (b->mUnk_04 << 8);
            return;
        case 41:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | (b->mUnk_04 << 13);
            return;
        case 47:
            reg_GXS_DB_DISPCNT &= ~0x10000;
            return;
        case 46:
            reg_GXS_DB_DISPCNT |= 0x10000;
            return;
        case 44:
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | (b->mUnk_04 << 8);
            return;
        case 45:
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0xe000) | (b->mUnk_04 << 13);
            return;
        case 48:
            reg_GX_DISPCNT = (b->mUnk_04 << 27) | (reg_GX_DISPCNT & ~0x38000000);
            return;
        case 49:
            reg_GX_DISPCNT = (b->mUnk_04 << 24) | (reg_GX_DISPCNT & ~0x7000000);
            return;
        case 50: {
            Unk020b6780A v = (Unk020b6780A) b->mUnk_04;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | v;
        }
            return;
        case 51: {
            Unk020b6780A v = (Unk020b6780A) b->mUnk_04;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffbfff9f) | v;
        }
            return;
        case 54:
            GX_LoadBGPltt((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 55:
            GX_LoadOBJPltt((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 53:
            GX_LoadOAM((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 52:
            GX_LoadOBJ((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 56:
            func_020c4f6c((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 57:
            func_020c4e9c((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 58:
            func_020c4dcc((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 59:
            func_020c4cfc((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 60:
            func_020c4dcc((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 61:
            func_020c4cfc((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 62:
            func_020c4c2c((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 63:
            func_020c4b5c((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 64:
            func_020c4a8c((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 65:
            func_020c49bc((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 66:
            GX_BeginLoadBGExtPltt();
            return;
        case 67:
            GX_LoadBGExtPltt((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 68:
            GX_EndLoadBGExtPltt();
            return;
        case 69:
            GX_BeginLoadOBJExtPltt();
            return;
        case 70:
            func_020c4688((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 71:
            func_020c4630();
            return;
        case 72:
            reg_G2_BG0CNT = (b->mUnk_04 << 14) | (reg_G2_BG0CNT & 0x43) | (b->mUnk_08 << 7) | (b->mUnk_0c << 8) |
                            (b->mUnk_10 << 2) | (b->mUnk_14 << 13);
            return;
        case 73:
            reg_G2_BG1CNT = (b->mUnk_04 << 14) | (reg_G2_BG1CNT & 0x43) | (b->mUnk_08 << 7) | (b->mUnk_0c << 8) |
                            (b->mUnk_10 << 2) | (b->mUnk_14 << 13);
            return;
        case 74:
            reg_G2_BG2CNT =
                (b->mUnk_04 << 14) | (reg_G2_BG2CNT & 0x43) | (b->mUnk_08 << 7) | (b->mUnk_0c << 8) | (b->mUnk_10 << 2);
            return;
        case 75:
            reg_G2_BG2CNT = (b->mUnk_04 << 14) | (reg_G2_BG2CNT & 0x43) | (b->mUnk_0c << 8) | (b->mUnk_10 << 2) |
                            (b->mUnk_08 << 13);
            return;
        case 76: {
            Unk020b6780A q = (Unk020b6780A) b->mUnk_10;
            reg_G2_BG2CNT =
                (b->mUnk_04 << 14) | (reg_G2_BG2CNT & 0x43) | (q << 2) | (b->mUnk_0c << 8) | (b->mUnk_08 << 13);
        }
            return;
        case 77: {
            Unk020b6780A p = (Unk020b6780A) b->mUnk_0c;
            reg_G2_BG2CNT = (b->mUnk_04 << 14) | (reg_G2_BG2CNT & 0x43) | 128 | (p << 8) | (b->mUnk_08 << 13);
        }
            return;
        case 78: {
            Unk020b6780A p = (Unk020b6780A) b->mUnk_0c;
            reg_G2_BG2CNT = (b->mUnk_04 << 14) | (reg_G2_BG2CNT & 0x43) | 132 | (p << 8) | (b->mUnk_08 << 13);
        }
            return;
        case 79:
            reg_G2_BG2CNT = (b->mUnk_04 << 14) | (reg_G2_BG2CNT & 0x43) | (b->mUnk_08 << 13);
            return;
        case 80:
            reg_G2_BG3CNT =
                (b->mUnk_04 << 14) | (reg_G2_BG3CNT & 0x43) | (b->mUnk_08 << 7) | (b->mUnk_0c << 8) | (b->mUnk_10 << 2);
            return;
        case 81:
            reg_G2_BG3CNT = (b->mUnk_04 << 14) | (reg_G2_BG3CNT & 0x43) | (b->mUnk_0c << 8) | (b->mUnk_10 << 2) |
                            (b->mUnk_08 << 13);
            return;
        case 82: {
            Unk020b6780A q = (Unk020b6780A) b->mUnk_10;
            reg_G2_BG3CNT =
                (b->mUnk_04 << 14) | (reg_G2_BG3CNT & 0x43) | (q << 2) | (b->mUnk_0c << 8) | (b->mUnk_08 << 13);
        }
            return;
        case 83: {
            Unk020b6780A p = (Unk020b6780A) b->mUnk_0c;
            reg_G2_BG3CNT = (b->mUnk_04 << 14) | (reg_G2_BG3CNT & 0x43) | 128 | (p << 8) | (b->mUnk_08 << 13);
        }
            return;
        case 84: {
            Unk020b6780A p = (Unk020b6780A) b->mUnk_0c;
            reg_G2_BG3CNT = (b->mUnk_04 << 14) | (reg_G2_BG3CNT & 0x43) | 132 | (p << 8) | (b->mUnk_08 << 13);
        }
            return;
        case 85:
            reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | b->mUnk_04;
            return;
        case 86:
            reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | b->mUnk_04;
            return;
        case 87:
            reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | b->mUnk_04;
            return;
        case 88:
            reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | b->mUnk_04;
            return;
        case 89:
            if (b->mUnk_04) {
                reg_G2_BG0CNT |= 0x40;
            } else {
                reg_G2_BG0CNT &= ~0x40;
            }
            return;
        case 90:
            if (b->mUnk_04) {
                reg_G2_BG1CNT |= 0x40;
            } else {
                reg_G2_BG1CNT &= ~0x40;
            }
            return;
        case 91:
            if (b->mUnk_04) {
                reg_G2_BG2CNT |= 0x40;
            } else {
                reg_G2_BG2CNT &= ~0x40;
            }
            return;
        case 92:
            if (b->mUnk_04) {
                reg_G2_BG3CNT |= 0x40;
            } else {
                reg_G2_BG3CNT &= ~0x40;
            }
            return;
        case 93:
            ((vu8 *) &reg_G2_MOSAIC)[0] = b->mUnk_04 | (b->mUnk_08 << 4);
            return;
        case 94:
            ((vu8 *) &reg_G2_MOSAIC)[1] = b->mUnk_04 | (b->mUnk_08 << 4);
            return;
        case 95:
            reg_G2_BG0OFS = (b->mUnk_04 & 0x1ff) | ((b->mUnk_08 << 16) & 0x01ff0000);
            return;
        case 96:
            reg_G2_BG1OFS = (b->mUnk_04 & 0x1ff) | ((b->mUnk_08 << 16) & 0x01ff0000);
            return;
        case 97:
            reg_G2_BG2OFS = (b->mUnk_04 & 0x1ff) | ((b->mUnk_08 << 16) & 0x01ff0000);
            return;
        case 98:
            reg_G2_BG3OFS = (b->mUnk_04 & 0x1ff) | ((b->mUnk_08 << 16) & 0x01ff0000);
            return;
        case 99:
            G2x_SetBGyAffine_(&reg_G2_BG2PA, (const s32 *) b->mUnk_04, b->mUnk_08, b->mUnk_0c, b->mUnk_10, b->mUnk_14);
            return;
        case 100:
            G2x_SetBGyAffine_(&reg_G2_BG3PA, (const s32 *) b->mUnk_04, b->mUnk_08, b->mUnk_0c, b->mUnk_10, b->mUnk_14);
            return;
        case 103:
            GXS_LoadBGPltt((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 104:
            GXS_LoadOBJPltt((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 102:
            GXS_LoadOAM((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 101:
            GXS_LoadOBJ((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 105:
            func_020c4f04((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 106:
            func_020c4e34((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 107:
            func_020c4d64((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 108:
            func_020c4c94((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 109:
            func_020c4d64((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 110:
            func_020c4c94((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 111:
            func_020c4bc4((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 112:
            func_020c4af4((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 113:
            func_020c4a24((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 114:
            func_020c4954((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 115:
            func_020c460c();
            return;
        case 116:
            GXS_LoadBGExtPltt((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 117:
            func_020c454c();
            return;
        case 118:
            func_020c4528();
            return;
        case 119:
            GXS_LoadOBJExtPltt((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 120:
            func_020c4468();
            return;
        case 121:
            if (b->mUnk_04) {
                reg_G2S_DB_BG0CNT |= 0x40;
            } else {
                reg_G2S_DB_BG0CNT &= ~0x40;
            }
            return;
        case 122:
            if (b->mUnk_04) {
                reg_G2S_DB_BG1CNT |= 0x40;
            } else {
                reg_G2S_DB_BG1CNT &= ~0x40;
            }
            return;
        case 123:
            if (b->mUnk_04) {
                reg_G2S_DB_BG2CNT |= 0x40;
            } else {
                reg_G2S_DB_BG2CNT &= ~0x40;
            }
            return;
        case 124:
            if (b->mUnk_04) {
                reg_G2S_DB_BG3CNT |= 0x40;
            } else {
                reg_G2S_DB_BG3CNT &= ~0x40;
            }
            return;
        case 125:
            ((vu8 *) &reg_G2S_DB_MOSAIC)[0] = b->mUnk_04 | (b->mUnk_08 << 4);
            return;
        case 126:
            ((vu8 *) &reg_G2S_DB_MOSAIC)[1] = b->mUnk_04 | (b->mUnk_08 << 4);
            return;
        case 127:
            reg_G2S_DB_BG0OFS = (b->mUnk_04 & 0x1ff) | ((b->mUnk_08 << 16) & 0x01ff0000);
            return;
        case 128:
            reg_G2S_DB_BG1OFS = (b->mUnk_04 & 0x1ff) | ((b->mUnk_08 << 16) & 0x01ff0000);
            return;
        case 129:
            reg_G2S_DB_BG2OFS = (b->mUnk_04 & 0x1ff) | ((b->mUnk_08 << 16) & 0x01ff0000);
            return;
        case 130:
            reg_G2S_DB_BG3OFS = (b->mUnk_04 & 0x1ff) | ((b->mUnk_08 << 16) & 0x01ff0000);
            return;
        case 132:
            GX_BeginLoadTex();
            return;
        case 133:
            GX_LoadTex((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 134:
            GX_EndLoadTex();
            return;
        case 135:
            func_020c58cc(b->mUnk_04, (const void *) b->mUnk_08, b->mUnk_0c, b->mUnk_10);
            return;
        case 136:
            GX_BeginLoadTexPltt();
            return;
        case 137:
            func_020c5548((const void *) b->mUnk_04, b->mUnk_08, b->mUnk_0c);
            return;
        case 138:
            func_020c54f0();
            return;
        case 139:
            func_020c5604(b->mUnk_04, (const void *) b->mUnk_08, b->mUnk_0c, b->mUnk_10);
            return;
        case 140:
            GX_BeginLoadClearImage();
            return;
        case 141:
            GX_LoadClearImageColor((const void *) b->mUnk_04, b->mUnk_08);
            return;
        case 142:
            GX_LoadClearImageDepth((const void *) b->mUnk_04, b->mUnk_08);
            return;
        case 143:
            func_020c52ec();
            return;
        case 145:
            GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, b->mUnk_04);
            return;
        case 146:
            GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, b->mUnk_04);
            return;
        case 147:
            ((void (*)(void)) b->mUnk_04)();
            return;
        case 148:
            ((void (*)(s32)) b->mUnk_04)(b->mUnk_08);
            return;
        case 149:
            ((void (*)(s32, s32)) b->mUnk_04)(b->mUnk_08, b->mUnk_0c);
            return;
        case 150:
            ((void (*)(s32, s32, s32)) b->mUnk_04)(b->mUnk_08, b->mUnk_0c, b->mUnk_10);
            return;
        case 151:
            ((void (*)(s32, s32, s32, s32)) b->mUnk_04)(b->mUnk_08, b->mUnk_0c, b->mUnk_10, b->mUnk_14);
            return;
    }
}
#pragma thumb on

#pragma thumb off

void func_020b6750(Unk020b6714 *a, s32 b) {
    a->mUnk_0c[a->mUnk_04].mUnk_00 = b;
    a->mUnk_04++;
    if (a->mUnk_04 >= 0x200) {
        a->mUnk_04 = 0;
    }
}

void func_020b6714(Unk020b6714 *a, s32 b, s32 c) {
    Unk020b6780 *e = &a->mUnk_0c[a->mUnk_04];

    e->mUnk_00 = b;
    e->mUnk_04 = c;
    a->mUnk_04++;
    if (a->mUnk_04 >= 0x200) {
        a->mUnk_04 = 0;
    }
}
#pragma thumb on

#pragma thumb off

void func_020b66c8(Unk020b6714 *a, s32 b, s32 c, s32 d) {
    Unk020b6780 *p = &a->mUnk_0c[a->mUnk_04];
    p->mUnk_00 = b;
    p->mUnk_04 = c;
    p->mUnk_08 = d;
    a->mUnk_04 = a->mUnk_04 + 1;
    if (a->mUnk_04 >= 512) {
        a->mUnk_04 = 0;
    }
}

void func_020b6674(Unk020b6714 *a, s32 b, s32 c, s32 d, s32 e) {
    Unk020b6780 *p = &a->mUnk_0c[a->mUnk_04];
    p->mUnk_00 = b;
    p->mUnk_04 = c;
    p->mUnk_08 = d;
    p->mUnk_0c = e;
    a->mUnk_04 = a->mUnk_04 + 1;
    if (a->mUnk_04 >= 512) {
        a->mUnk_04 = 0;
    }
}

void func_020b6618(Unk020b6714 *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    Unk020b6780 *p = &a->mUnk_0c[a->mUnk_04];
    p->mUnk_00 = b;
    p->mUnk_04 = c;
    p->mUnk_08 = d;
    p->mUnk_0c = e;
    p->mUnk_10 = f;
    a->mUnk_04 = a->mUnk_04 + 1;
    if (a->mUnk_04 >= 512) {
        a->mUnk_04 = 0;
    }
}
#pragma thumb on

#pragma thumb off
#pragma optimize_for_size off

void func_020b65b4(Unk020b6714 *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    Unk020b6780 *p = &a->mUnk_0c[a->mUnk_04];
    p->mUnk_00 = b;
    p->mUnk_04 = c;
    p->mUnk_08 = d;
    p->mUnk_0c = e;
    p->mUnk_10 = f;
    p->mUnk_14 = g;
    a->mUnk_04 = a->mUnk_04 + 1;
    if (a->mUnk_04 >= 512) {
        a->mUnk_04 = 0;
    }
}

void func_020b6550(Unk020b6714 *a) {
    while (a->mUnk_08 != a->mUnk_04 && (a->mUnk_08 != 0 || a->mUnk_04 != 512)) {
        func_020b6780(a, &a->mUnk_0c[a->mUnk_08]);
        a->mUnk_08 = a->mUnk_08 + 1;
        if (a->mUnk_08 >= 512) {
            a->mUnk_08 = 0;
        }
    }
}

void func_020b6524(Unk020b6714 *a) {
    if (a->mUnk_00 != 0) {
        a->mUnk_01 = 1;
        return;
    }
    func_020b6550(a);
}

void *func_020b6508(u32 a, s32 b) {
    return func_020b0e98(data_020f1870, b, a);
}
#pragma thumb on
