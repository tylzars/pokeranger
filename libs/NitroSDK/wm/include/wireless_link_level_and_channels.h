#pragma once

#include "types.h"
#include "wireless_library_init_and_messaging.h"
#include "console_type_detection.h"

#ifdef __cplusplus
extern "C" {
#endif

u16 GetLinkLevel(void);
u16 WM_GetAllowedChannel(void);

#ifdef __cplusplus
}
#endif
