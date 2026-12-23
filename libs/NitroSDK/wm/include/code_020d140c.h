#pragma once

#include "types.h"
#include "wireless_system_commands.h"
#include "code_020c6950.h"

#ifdef __cplusplus
extern "C" {
#endif

u16 GetLinkLevel(void);
u16 WM_GetAllowedChannel(void);

#ifdef __cplusplus
}
#endif
