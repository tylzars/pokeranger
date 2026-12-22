#include "main/code_0201c21c.h"
#include "main/code_020194b0.h"
#include "main/code_020147d4.h"
#include "main/code_0201a654.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"

enum Unk0201c324A { Unk0201c324A_0 };

void func_0201c324(void *a, u32 variableId, u32 value) {
    u32 scope = variableId & 0xffff0000;
    u32 index = variableId & 0xffff;
    if (scope == 0) {
        return;
    }
    if (scope == 0x01000000) {
        return;
    }
    if (scope == 0x00010000) {
        data_020f18b4->mUnk_004[index & 0xffff] = value;
    } else if (scope == 0x00020000) {
        data_020f18b4->mUnk_084[0][index & 0xffff] = value;
    } else if (scope == 0x00040000) {
        data_020f18b4->mUnk_084[0][index & 0xffff] = value;
    } else if (scope == 0x00080000) {
        Unk0201c324A k = (Unk0201c324A) ((index & 0xffff) * 4);
        *(u32 *) ((s32) k + (u32) data_020f18b4 + 0x84) = value;
    } else if (scope == 0x00100000) {
        data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[data_020f18ac->mUnk_56e4]].mUnk_024[index & 0xffff] = value;
    } else if (scope == 0x00200000) {
        (data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[data_020f18ac->mUnk_56e4])
            ->SetItemFlag(variableId, value);
    }
}

s32 func_0201c21c(void *a, u32 variableId) {
    u32 scope = variableId & 0xffff0000;
    u32 index = variableId & 0xffff;
    if (scope == 0) {
        return 0;
    }
    if (scope == 0x01000000) {
        return 0;
    }
    if (scope == 0x00010000) {
        return data_020f18b4->mUnk_004[index & 0xffff];
    }
    if (scope == 0x00020000) {
        return data_020f18b4->mUnk_084[data_020f18ac->mUnk_56e4][index & 0xffff];
    }
    if (scope == 0x00040000) {
        return data_020f18b4->mUnk_084[0][index & 0xffff];
    }
    if (scope == 0x00080000) {
        return 0;
    }
    if (scope == 0x00100000) {
        return data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[data_020f18ac->mUnk_56e4]].mUnk_024[index & 0xffff];
    }
    if (scope == 0x00200000) {
        return (data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[data_020f18ac->mUnk_56e4])
            ->GetItemFlag(variableId);
    }
    return 0;
}
