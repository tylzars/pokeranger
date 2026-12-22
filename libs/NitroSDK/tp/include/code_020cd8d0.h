#pragma once

#include "types.h"
#include "touch_panel_sampling.h"

typedef union Unk020cd8d0 {
    struct {
        /* 00 */ u16 mUnk_00;
        /* 02 */ u16 mUnk_02;
    };
    struct {
        /* 00 */ u32 mUnk_00_0 : 12;
        /* 00 */ u32 mUnk_00_12 : 12;
        /* 00 */ u32 mUnk_00_24 : 1;
        /* 00 */ u32 mUnk_00_25 : 2;
        /* 00 */ u32 mUnk_00_27 : 5;
    };
} Unk020cd8d0;

#ifdef __cplusplus
extern "C" {
#endif

void TP_Init(void);
void TPi_TpCallback(u32 tag, u32 data, u32 err);

#ifdef __cplusplus
}
#endif

extern TouchPanelSamplingState gTouchPanelState;
