#pragma once

#include "types.h"

#include "main/code_0201f150.h"

extern u8 data_ov013_021083c0[][20];

void func_ov013_02106f20(u32 a);
s32 func_ov013_02106fa0(u16 *a, u32 b);

class ModeCommuInit : public Mode {
public:
    ModeCommuInit();
    virtual ~ModeCommuInit();
};
