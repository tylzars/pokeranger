#include "main/code_0201c21c.h"
#include "main/code_020194b0.h"
#include "main/code_020147d4.h"
#include "main/code_0201a654.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"

// non-matching: order: in the branch before the data_020f18ac one, the and and lsls come before the load of
// data_020f18b4; 2 words
void func_0201c324(void *a, u32 b, u32 c) {
    u32 v1 = b & 0xffff0000;
    u32 v2 = b & 0xffff;
    if (v1 == 0) {
        return;
    }
    if (v1 == 0x01000000) {
        return;
    }
    if (v1 == 0x00010000) {
        data_020f18b4->mUnk_004[v2 & 0xffff] = c;
    } else if (v1 == 0x00020000) {
        data_020f18b4->mUnk_084[0][v2 & 0xffff] = c;
    } else if (v1 == 0x00040000) {
        data_020f18b4->mUnk_084[0][v2 & 0xffff] = c;
    } else if (v1 == 0x00080000) {
        data_020f18b4->mUnk_084[0][v2 & 0xffff] = c;
    } else if (v1 == 0x00100000) {
        u8 *q = (u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[data_020f18ac->mUnk_56e4] * 0x9f0;
        q += (v2 & 0xffff) * 4;
        *(u32 *) (q + 0x5710) = c;
    } else if (v1 == 0x00200000) {
        func_020194d4(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[data_020f18ac->mUnk_56e4], b, c);
    }
}

s32 func_0201c21c(void *a, u32 b) {
    u32 v1 = b & 0xffff0000;
    u32 v2 = b & 0xffff;
    if (v1 == 0) {
        return 0;
    }
    if (v1 == 0x01000000) {
        return 0;
    }
    if (v1 == 0x00010000) {
        return data_020f18b4->mUnk_004[v2 & 0xffff];
    }
    if (v1 == 0x00020000) {
        return data_020f18b4->mUnk_084[data_020f18ac->mUnk_56e4][v2 & 0xffff];
    }
    if (v1 == 0x00040000) {
        return data_020f18b4->mUnk_084[0][v2 & 0xffff];
    }
    if (v1 == 0x00080000) {
        return 0;
    }
    if (v1 == 0x00100000) {
        u8 *q = (u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[data_020f18ac->mUnk_56e4] * 0x9f0;
        q += (v2 & 0xffff) * 4;
        return *(u32 *) (q + 0x5710);
    }
    if (v1 == 0x00200000) {
        return func_020194b0(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[data_020f18ac->mUnk_56e4], b);
    }
    return 0;
}
