#include "code_020bd298.h"
#include "sound_player_control.h"
#include "code_020bc990.h"
#include "code_020bc154.h"
#include "code_020be510.h"

BOOL NNS_SndPlayerCreateHeap(int index, NNSSndHeap *heap, u32 size) {
    NNSSndPlayerHeap *block;
    NNSSndHeap *inner;

    block = NNS_SndHeapAlloc(heap, size + 0x14, PlayerHeapDisposeCallback, 0, 0);
    if (block == 0) {
        return FALSE;
    }
    block->mPlayer = 0;
    block->mPlayerNo = index;
    block->mHandle = 0;
    inner = NNS_SndHeapCreate(block->mHeapStorage, size);
    if (inner == 0) {
        return FALSE;
    }
    block->mHandle = inner;
    NNS_FndAppendListObject(&sPlayer[index].mHeapList, block);
    return TRUE;
}

// Stops the sequence of handle, with a fade of fadeSteps steps.
u32 NNS_SndPlayerStopSeq(NNSSndSeqPlayer **handle, u32 fadeSteps) {
    NNSi_SndPlayerStopSeq(*handle, fadeSteps);
}

// Stops every sequence player that is in use.
void NNS_SndPlayerStopSeqAll(u32 fadeSteps) {
    s32 playerNo;
    NNSSndSeqPlayer *seq;

    for (playerNo = 0, seq = sSeqPlayer; playerNo < 16; playerNo++) {
        if (seq->mStatus != SEQ_PLAYER_FREE) {
            NNSi_SndPlayerStopSeq(seq, fadeSteps);
        }
        seq++;
    }
}
