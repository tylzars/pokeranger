#include "main/code_02006dbc.h"

#pragma thumb off

void func_02006dbc(u32 *usedBits, Unk02006dbc *billboard) {
    s32 slot;
    s32 word;

    if (billboard == NULL) {
        return;
    }
    slot = ((s32) billboard - ((s32) usedBits + 8)) / 688;
    word = slot >> 5;
    usedBits[word] &= ~(1 << (slot % 32));
    billboard->vfunc_00();
}
