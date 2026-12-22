#pragma once

#include "types.h"
#include "card_backup_identify_and_requests.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 func_020cf694(void);
void func_020cf6a4(void);
void func_020cf79c(u32 a, u32 b);
void func_020cf840(u32 a, u32 b);
void func_020cf8dc(void (*a)(void *a));
void func_020cf924(s32 a);
void func_020cfaf4(void);
u32 func_020cfb00(u32 a);
u32 func_020cfc48(void *a);

#ifdef __cplusplus
}
#endif

extern s32 data_020f8a24;
extern s32 data_020f9080;
extern CARDiCommon gAccessState;
extern u64 data_020f8c80[0x80];
