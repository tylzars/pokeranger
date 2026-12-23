#pragma once

#include "types.h"
#include "sound_archive_load.h"
#include "code_020beeb4.h"
#include "code_020bd20c.h"
#include "code_020bc990.h"
#include "code_020bdd10.h"

// plays the sounds of the waza sound archive files on two players in turn
struct WazaSound {
    /* 000 */ s32 mLastSerial;
    /* 004 */ s32 mNextPlayerIndex;
    /* 008 */ u8 *mBankNos;
    /* 00c */ void *mHeapBuffers[2];
    /* 014 */ NNSSndHeap *mSoundHeaps[2];
    /* 01c */ NNSSndArc mSoundArcs[2];
    /* 134 */ NNSSndSeqPlayer *mSeqPlayers[2];
    /* 13c */ s32 mHeapStates[2];
    /* 144 */ s32 mPlayingSerials[2];
    /* 14c */ s32 mVolume;
    /* 150 */ u8 mUseFullVolume;
};

s32 HasFreeWazaPlayer(WazaSound *waza);

void StopAllWazaSounds(WazaSound *waza, s32 fadeFrames);

void StopWazaSound(WazaSound *waza, s32 serial);

s32 PlayWazaSound(WazaSound *waza, s32 soundId);

s32 PlayWazaSoundEx(WazaSound *waza, u32 soundId, s32 volume);

struct WazaSound;

extern WazaSound *gWazaSound;

void InitWazaSoundPlayers(WazaSound *sounds);
WazaSound *ReleaseWazaSound(WazaSound *waza);
WazaSound *InitWazaSound(WazaSound *waza);

typedef struct StreamSound {
    /* 00 */ struct NNSSndStrmPlayer *mStrmPlayer;
    /* 04 */ struct NNSSndHeap *mSoundHeap;
    /* 08 */ void *mHeapBuffer;
    /* 0c */ s32 mSetupStatus;
    /* 10 */ s32 mNextPlayerIndex;
    /* 14 */ s32 mVolume;
} StreamSound;

void SetStreamVolume(StreamSound *stream, s32 volume);
void StopStream(StreamSound *stream, s32 fadeFrames);
BOOL IsStreamPlaying(StreamSound *stream);
void PlayStream(StreamSound *stream, s32 number, s32 isStreamNo);

BOOL IsSpeciesTableLoaded();
