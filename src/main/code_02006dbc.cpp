#include "main/code_02006dbc.h"

#pragma thumb off

void FreeBillboard(BillboardPool *pool, Billboard *billboard) {
    s32 slot;
    s32 word;

    if (billboard == NULL) {
        return;
    }
    slot = ((s32) billboard - ((s32) pool + 8)) / 688;
    word = slot >> 5;
    pool->mUsedMask[word] &= ~(1 << (slot % 32));
    billboard->~Billboard();
}
