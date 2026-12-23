#pragma once

#include "types.h"
#include "code_020c5dd4.h"
#include "code_020c6950.h"
#include "touch_panel_sampling.h"

#define TOUCH_VALIDITY_INVALID 3
#define TOUCH_FLAG_AUTO_ON (1 << TP_REQUEST_COMMAND_AUTO_ON)
#define TOUCH_FLAG_AUTO_OFF (1 << TP_REQUEST_COMMAND_AUTO_OFF)
#define TOUCH_SCREEN_MAX_X 0xff
#define TOUCH_SCREEN_MAX_Y 0xbf

#ifdef __cplusplus
extern "C" {
#endif

BOOL TP_GetUserInfo(TPCalibrateParam *calibrate);

#ifdef __cplusplus
}
#endif
