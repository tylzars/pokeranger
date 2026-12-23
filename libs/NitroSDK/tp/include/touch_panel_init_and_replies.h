#pragma once

#include "types.h"
#include "touch_panel_calibration_and_sampling.h"

typedef union SPITpData {
    u16 halfs[2];
    struct {
        /* 00 */ u32 mX : 12;
        /* 00 */ u32 mY : 12;
        /* 00 */ u32 mTouch : 1;
        /* 00 */ u32 mValidity : 2;
        /* 00 */ u32 : 5;
    } e;
} SPITpData;

#ifdef __cplusplus
extern "C" {
#endif

void TP_Init(void);
void TPi_TpCallback(u32 tag, u32 data, BOOL err);

#ifdef __cplusplus
}
#endif

extern TouchPanelSamplingState gTouchPanelState;
