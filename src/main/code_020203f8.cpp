#include "main/code_020203f8.h"
#include "main/code_02003260.h"
#include "main/code_0202004c.h"
#include "main/code_020346f0.h"
#include "main/code_0201f8d4.h"

#pragma thumb on

s32 func_02020450() {
    if (((Unk0202004c *) &data_020f194c)[0].mUnk_04 == 2 && ((Unk0202004c *) &data_020f194c)[0].mUnk_0c == 0x1000) {
        return 1;
    }
    return 0;
}

s32 func_02020430(void *a) {
    if (((Unk0202004c *) &data_020f194c)[1].mUnk_04 == 2 && ((Unk0202004c *) &data_020f194c)[1].mUnk_0c == 0x1000) {
        return 1;
    }
    return 0;
}

s32 func_02020414(UnkStruct_020f18c8 *a) {
    if (((Unk0202004c *) &data_020f194c)[0].mUnk_04 == 1 && ((Unk0202004c *) &data_020f194c)[0].mUnk_0c == 0) {
        return 1;
    }
    return 0;
}

s32 func_020203f8() {
    if (((Unk0202004c *) &data_020f194c)[1].mUnk_04 == 1 && ((Unk0202004c *) &data_020f194c)[1].mUnk_0c == 0) {
        return 1;
    }
    return 0;
}
