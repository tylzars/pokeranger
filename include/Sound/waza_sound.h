#pragma once

#include "types.h"
#include "sound_archive_open_and_lookup.h"
#include "sound_archive_data_loading.h"
#include "sound_sequence_players.h"
#include "sound_channel_alarm_and_capture_locks.h"

// plays the sounds of the waza sound archive files on two players in turn
struct WazaSound {
    WazaSound();
    ~WazaSound();
    /* 000 */ s32 mLastSerial;
    /* 004 */ s32 mNextPlayerIndex;
    /* 008 */ u8 *mBankNos;
    /* 00c */ void *mHeapBuffers[2];
    /* 014 */ NNSSndHeap *mSoundHeaps[2];
    /* 01c */ NNSSndArc mSoundArcs[2];
    /* 134 */ NNSSndSeqPlayer *mSeqHandles[2];
    /* 13c */ s32 mHeapStates[2];
    /* 144 */ s32 mPlayingSerials[2];
    /* 14c */ s32 mVolume;
    /* 150 */ u8 mUseFullVolume;
};

BOOL HasFreeWazaPlayer(WazaSound *waza);

void StopAllWazaSounds(WazaSound *waza, s32 fadeFrames);

void StopWazaSound(WazaSound *waza, s32 serial);

s32 PlayWazaSound(WazaSound *waza, s32 soundId);

s32 PlayWazaSoundEx(WazaSound *waza, u32 soundId, s32 volume);

struct WazaSound;

extern WazaSound *gWazaSound;

void InitWazaSoundPlayers(WazaSound *sounds);

typedef struct StreamSound {
    StreamSound();

    /* 00 */ struct NNSSndStrmPlayer *mStreamHandle;
    /* 04 */ struct NNSSndHeap *mSoundHeap;
    /* 08 */ void *mHeapBuffer;
    /* 0c */ s32 mSetupStatus;
    /* 10 */ s32 mNextPlayerIndex;
    /* 14 */ s32 mVolume;
} StreamSound;

void SetStreamVolume(StreamSound *stream, s32 volume);
void StopStream(StreamSound *stream, s32 fadeFrames);
BOOL IsStreamPlaying(StreamSound *stream);
void PlayStream(StreamSound *stream, s32 number, BOOL isStreamNo);

BOOL IsSpeciesTableLoaded();
