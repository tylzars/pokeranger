#pragma once

#include "types.h"
#include "code_020c2678.h"

#ifdef __cplusplus
extern "C" {
#endif

u16 GetSubObjExtPlttBank(void);
u16 GetObjExtPlttBank(void);
u32 DisableBankForSubOBJExtPltt(void);
u32 DisableBankForSubBGExtPltt(void);
u32 DisableBankForSubOBJ(void);
u32 DisableBankForSubBG(void);
u32 DisableBankForLCDC(void);
u32 DisableArm7VramBanks(void);
u32 DisableBankForClearImage(void);
u32 DisableBankForTexPltt(void);
u32 DisableBankForTex(void);
u32 DisableBankForOBJExtPltt(void);
u32 DisableBankForBGExtPltt(void);
u32 DisableBankForOBJ(void);
u32 DisableBankForBG(void);

#ifdef __cplusplus
}
#endif

extern VramBankMasks gVramBankMasks;
