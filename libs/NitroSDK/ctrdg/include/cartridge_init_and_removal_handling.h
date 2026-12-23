#pragma once

#include "types.h"

typedef union CartridgeHeaderBuffer {
    struct {
        /* 00 */ u8 mUnk_00[4];
        /* 04 */ u8 mUnk_04[0x9c];
    };
    struct {
        /* 00 */ u8 mUnk_00_b[0x80];
        /* 80 */ u8 mUnk_80[0x2c];
        /* ac */ u32 mIdWord;
        /* b0 */ u16 mMakerCode;
        /* b2 */ u8 mUnk_b2[3];
        /* b5 */ u8 mExLsiId[3];
        /* b8 */ u8 mUnk_b8[6];
        /* be */ u16 mIdHalfword;
    };
} CartridgeHeaderBuffer;

#ifdef __cplusplus
extern "C" {
#endif

void CTRDGi_InitCommon(void);
void CTRDG_TerminateForPulledOut(void);
void PulledOutCallback(u32 tag, u32 data);
void CTRDGi_CallbackForInitModuleInfo(u32 tag, u32 data);
void InitModuleInfo(void);
void InitCartridge(void);
extern s32 (*gCartridgePulledOutCallback)(void);

#ifdef __cplusplus
}
#endif

extern u16 CTRDGi_Work[2];
