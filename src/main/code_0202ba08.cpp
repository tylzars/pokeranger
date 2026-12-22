#include "main/code_0202ba08.h"
#include "main/code_0206fd84.h"
#include "main/code_020b6508.h"

#pragma thumb off

void func_0202ba08(Unk0202ba08 *a, u32 b, void *c, u32 d, s32 e) {
    s32 f;

    DC_FlushRange(c, d);
    if (a->mUnk_14 & 2) {
        b += 4;
    }
    switch (b) {
        case 0:
            f = e + func_0201cf50(a->mUnk_08);
            func_020b6674(data_020f5008, 62, (s32) c, f, d);
            break;
        case 1:
            f = e + func_0201cf50(a->mUnk_08);
            func_020b6674(data_020f5008, 63, (s32) c, f, d);
            break;
        case 2:
            f = e + func_0201cf50(a->mUnk_08);
            func_020b6674(data_020f5008, 64, (s32) c, f, d);
            break;
        case 3:
            f = e + func_0201cf50(a->mUnk_08);
            func_020b6674(data_020f5008, 65, (s32) c, f, d);
            break;
        case 4:
            f = e + func_0201cf50(a->mUnk_08);
            func_020b6674(data_020f5008, 111, (s32) c, f, d);
            break;
        case 5:
            f = e + func_0201cf50(a->mUnk_08);
            func_020b6674(data_020f5008, 112, (s32) c, f, d);
            break;
        case 6:
            f = e + func_0201cf50(a->mUnk_08);
            func_020b6674(data_020f5008, 113, (s32) c, f, d);
            break;
        case 7:
            f = e + func_0201cf50(a->mUnk_08);
            func_020b6674(data_020f5008, 114, (s32) c, f, d);
            break;
    }
}
