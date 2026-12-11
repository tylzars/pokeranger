#include "code_020bd20c.h"

void NNSi_SndFaderSet(NNSSndFader *fade, s32 target, s32 steps);

// Detaches handle from its sequence player.
void NNS_SndHandleReleaseSeq(NNSSndSeqPlayer **handle) {
    NNSSndSeqPlayer *seq = *handle;

    if (seq != 0) {
        seq->mHandle = 0;
        *handle = 0;
    }
}

// Sets NNSSndSeqPlayer.mExtVolume.
NNSSndSeqPlayer *NNS_SndPlayerSetVolume(NNSSndSeqPlayer **handle, int volume) {
    NNSSndSeqPlayer *seq = *handle;

    if (seq != 0) {
        seq->mExtVolume = volume;
    }
    return seq;
}

// Sets NNSSndSeqPlayer.mInitVolume.
void NNS_SndPlayerSetInitialVolume(NNSSndSeqPlayer **handle, int volume) {
    if (*handle != 0) {
        (*handle)->mInitVolume = volume;
    }
}

// Fades the volume of handle to target over a number of steps, unless the sequence is already fading out.
void NNS_SndPlayerMoveVolume(NNSSndSeqPlayer **handle, int target, int steps) {
    NNSSndSeqPlayer *seq = *handle;

    if (seq == 0) {
        return;
    }
    if (seq->mStatus == SEQ_PLAYER_FADING_OUT) {
        return;
    }
    NNSi_SndFaderSet(&seq->mFader, target << 8, steps);
}
