#pragma once

#include "types.h"
#include "linked_list_add_remove_and_walk.h"
#include "sound_sequence_archive_entry_lookup.h"

// A fader: it fades a value from mOrigin to mTarget over mFrame steps.
typedef struct NNSSndFader {
    /* 00 */ s32 mOrigin;
    /* 04 */ s32 mTarget;
    /* 08 */ s32 mCounter;
    /* 0c */ s32 mFrame;
} NNSSndFader;

#ifdef __cplusplus
extern "C" {
#endif

void NNSi_SndFaderUpdate(NNSSndFader *fade);
u32 NNSi_SndFaderIsFinished(NNSSndFader *fade);
s32 NNSi_SndFaderGet(NNSSndFader *fade);
void NNSi_SndFaderSet(NNSSndFader *fade, s32 target, s32 steps);
void NNSi_SndFaderInit(NNSSndFader *fader);

#ifdef __cplusplus
}
#endif
