#include "code_020bd17c.h"
#include "code_020c8de4.h"

void PlayerSetChannelPriority(NNSSndSeqPlayer **handle, int priority) {
    NNSSndSeqPlayer *seq = *handle;

    if (seq == NULL) {
        return;
    }
    SND_SetPlayerChannelPriority(seq->mPlayerNo, priority);
}

void PlayerSetTrackPitch(NNSSndSeqPlayer **handle, u32 trackBitMask, int pitch) {
    NNSSndSeqPlayer *seq = *handle;

    if (seq == NULL) {
        return;
    }
    SND_SetTrackPitch(seq->mPlayerNo, trackBitMask, pitch);
}

void PlayerSetTrackPan(NNSSndSeqPlayer **handle, u32 trackBitMask, int pan) {
    NNSSndSeqPlayer *seq = *handle;

    if (seq == NULL) {
        return;
    }
    SND_SetTrackPan(seq->mPlayerNo, trackBitMask, pan);
}
