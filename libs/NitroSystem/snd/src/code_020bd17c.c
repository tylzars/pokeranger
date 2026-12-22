#include "code_020bd17c.h"
#include "code_020c8de4.h"

void func_020bd1dc(NNSSndSeqPlayer **handle, int prio) {
    NNSSndSeqPlayer *seq = *handle;

    if (seq == 0) {
        return;
    }
    SND_SetPlayerChannelPriority(seq->mPlayerNo, prio);
}

void func_020bd1ac(NNSSndSeqPlayer **handle, u32 trackBitMask, int pitch) {
    NNSSndSeqPlayer *seq = *handle;

    if (seq == 0) {
        return;
    }
    SND_SetTrackPitch(seq->mPlayerNo, trackBitMask, pitch);
}

void func_020bd17c(NNSSndSeqPlayer **handle, u32 trackBitMask, int pan) {
    NNSSndSeqPlayer *seq = *handle;

    if (seq == 0) {
        return;
    }
    SND_SetTrackPan(seq->mPlayerNo, trackBitMask, pan);
}
