#include "main/code_020d5614.h"
#include "sound_archive_load.h"
#include "code_020c615c.h"
#include "code_020c6258.h"
#include "code_020d2b04.h"

#pragma thumb off
#pragma optimize_for_size off

static Unk020fa370 data_020fa370[7];

s32 func_020d5614(s32 a) {
    Unk020fa370 b;

    if (a < 1 || a > 7) {
        return -1;
    }
    if (func_020c6d70(data_020fa040) == 0) {
        data_020f9f50.mUnk_1c = data_020f699c.mUnk_04B->mId;
        data_020f9f74.mUnk_1c = 1;
    } else if (data_020f9f50.mUnk_1c == data_020f699c.mUnk_04B->mId) {
        data_020f9f74.mUnk_1c++;
    } else {
        func_020c6ea4(data_020fa040);
        data_020f9f50.mUnk_1c = data_020f699c.mUnk_04B->mId;
        data_020f9f74.mUnk_1c = 1;
    }
    b = data_020fa370[a - 1];
    if (b != (Unk020fa370) 1) {
        data_020fa370[a - 1] = 0;
    }
    if (--data_020f9f74.mUnk_1c == 0) {
        func_020c6e34(data_020fa040);
    }
    if (b == (Unk020fa370) 1 || (b == 0 && a == 1)) {
        return 0;
    }
    if (b == 0) {
        func_020d2c34(0);
    }
    b(a);
    return 0;
}
