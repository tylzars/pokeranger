#pragma once

#include "types.h"
#include "power_management_commands.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 WriteRegister(u16 registerAddr, u16 data);

#ifdef __cplusplus
}
#endif
