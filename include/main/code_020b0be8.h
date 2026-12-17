#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020b6714.h"
#include "main/code_020b20b0.h"
#include "main/code_020b1064.h"
#include "main/code_02000f90.h"
#include "main/code_02000b88.h"
#include "registers.h"
#include "code_020c7d94.h"
#include "code_020c20d8.h"
#include "code_020c273c.h"
#include "cpu_copy_fill.h"
#include "vram_bank_display_setup.h"
#include "arena_cache_init_2.h"
#include "code_020c7350.h"
#include "code_020c7530.h"

extern "C" {
void func_020c7040();
void func_020c1ed8();
void func_020c1edc(s32 a);
void func_020c2388();
u32 OS_GetLockID();
void RTC_Init();
void func_020cbec0(s32 a);
void func_020c7874(s32 a, s32 b, s32 c);
void *func_020c78e8(s32 a, s32 b, u32 c);
void func_020c7838(s32 a, s32 b);
s32 func_020c76dc(s32 a, void *b, void *c);
void *func_020c777c(s32 a, void *b, void *c, s32 d);
}

extern Unk020b6714 *data_020f5008;

// callees without a header yet
void func_020b4988(void *a);
void func_020b494c(void *a);
void func_020b2e10(void *a);
void func_020b2e34(void *a);
void func_020b5a14(void *a);
void *func_020b5a58(void *a);
void *func_020b28d8(void *a);
void *func_020b4734(void *a, s32 b);
void *func_020b4878(void *a);
void func_020b46fc(void *a);

void func_020b0dc0();
void func_020b0e14();
void *func_020b0e4c(s32 a, s32 b, ...);
void func_020b0e6c(Unk020b0e6cB *a, s32 b, s32 c, ...);
void *func_020b0e98(Unk020b0e6cB *a, s32 b, s32 c, ...);
u32 *func_020b0ef0(Unk020b0e6cB *a, u32 b, ...);
u32 *func_020b0f08(Unk020b0e6cB *a, u32 b, OSArenaId c, ...);
s32 func_020b0f78(void *a, OSArenaId b, u32 c, ...);
void func_020b0fa4(Unk020b0e6cB *a, u32 b, ...);
void func_020b1018(void *a, Unk020b0e6cB *b, OSArenaId c, u32 d, ...);
void func_020b104c(void *a);
