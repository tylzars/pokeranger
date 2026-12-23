#pragma once

#include "types.h"
#include "registers.h"

typedef struct VramBankMasks {
    /* 00 */ u16 mLcdc;
    /* 02 */ u16 mBg;
    /* 04 */ u16 mObj;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mTex;
    /* 0a */ u16 mTexPltt;
    /* 0c */ u16 mClearImage;
    /* 0e */ u16 mBgExtPltt;
    /* 10 */ u16 mObjExtPltt;
    /* 12 */ u16 mSubBg;
    /* 14 */ u16 mSubObj;
    /* 16 */ u16 mSubBgExtPltt;
    /* 18 */ u16 mSubObjExtPltt;
} VramBankMasks;

enum {
    VRAM_BANK_NONE = 0,
    VRAM_BANK_A = 0x1,
    VRAM_BANK_B = 0x2,
    VRAM_BANK_C = 0x4,
    VRAM_BANK_D = 0x8,
    VRAM_BANK_E = 0x10,
    VRAM_BANK_F = 0x20,
    VRAM_BANK_G = 0x40,
    VRAM_BANK_H = 0x80,
    VRAM_BANK_I = 0x100
};

typedef enum { BGMODE_ID_0, BGMODE_ID_1, BGMODE_ID_2, BGMODE_ID_3, BGMODE_ID_4, BGMODE_ID_5, BGMODE_ID_6 } GXBGMode;

enum {
    VRAM_BANK_BIT_NONE = 0,
    VRAM_BANK_BIT_A = 0x1,
    VRAM_BANK_BIT_B = 0x2,
    VRAM_BANK_BIT_C = 0x4,
    VRAM_BANK_BIT_D = 0x8,
    VRAM_BANK_BIT_E = 0x10,
    VRAM_BANK_BIT_F = 0x20,
    VRAM_BANK_BIT_G = 0x40,
    VRAM_BANK_BIT_H = 0x80,
    VRAM_BANK_BIT_I = 0x100
};

#ifdef __cplusplus
extern "C" {
#endif

u32 disableBankForX_(u16 *group);
u32 GX_ResetBankForBG(void);
u32 GX_ResetBankForOBJ(void);
u32 GX_ResetBankForBGExtPltt(void);
u32 GX_ResetBankForOBJExtPltt(void);
u32 GX_ResetBankForTex(void);
u32 GX_ResetBankForTexPltt(void);
u32 GX_ResetBankForClearImage(void);
u32 SetArm7VramBanksToLcdc(void);
u32 GX_ResetBankForSubBG(void);
u32 GX_ResetBankForSubOBJ(void);
u32 GX_ResetBankForSubBGExtPltt(void);
u32 GX_ResetBankForSubOBJExtPltt(void);
u32 resetBankForX_(u16 *group);
u16 GetSubObjExtPlttBank(void);
u16 GetObjExtPlttBank(void);
u32 DisableBankForSubOBJExtPltt(void);
u32 DisableBankForSubBGExtPltt(void);
u32 DisableBankForSubOBJ(void);
u32 DisableBankForSubBG(void);
u32 DisableBankForLCDC(void);
u32 DisableArm7VramBanks(void);
u32 DisableBankForClearImage(void);
u32 DisableBankForTexPltt(void);
u32 DisableBankForTex(void);
u32 DisableBankForOBJExtPltt(void);
u32 DisableBankForBGExtPltt(void);
u32 DisableBankForOBJ(void);
u32 DisableBankForBG(void);
void GX_SetBankForSubOBJExtPltt(u32 subObjExtPltt);
void GX_SetBankForSubBGExtPltt(s32 subBgExtPltt);
void GX_SetBankForSubOBJ(s32 subObj);
void GX_SetBankForSubBG(s32 subBg);
void GX_SetBankForLCDC(u32 lcdc);
void GX_SetBankForARM7(s32 arm7);
void GX_SetBankForClearImage(u32 clrImg);
void GX_SetBankForTexPltt(s32 texPltt);
void GX_SetBankForTex(s32 tex);
void GX_SetBankForOBJExtPltt(s32 objExtPltt);
void GX_SetBankForBGExtPltt(s32 bgExtPltt);
void GX_SetBankForOBJ(s32 obj);
void GX_SetBankForBG(s32 bg);
void GX_VRAMCNT_SetLCDC_(u32 lcdc);

#ifdef __cplusplus
}
#endif

extern VramBankMasks gVramBankMasks;
