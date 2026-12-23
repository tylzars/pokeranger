#pragma once

#include "types.h"
#include "power_management_commands.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 ReadRegister(u16 registerAddr, u16 *buffer);

#ifdef __cplusplus
}
#endif
