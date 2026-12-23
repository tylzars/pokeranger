#pragma once

#include "types.h"
#include "sound_command_alarm_and_bank_data.h"
#include "linked_list_add_remove_and_walk.h"
#include "sound_sequence_archive_entry_lookup.h"
#include "sound_fader.h"
#include "sound_channel_alarm_and_capture_locks.h"

typedef struct NNSSndPlayerHeap NNSSndPlayerHeap;

// Sound heap: a frame heap and a list of sections.
typedef struct NNSSndHeap {
    /* 00 */ void *mHandle;
    /* 04 */ NNSFndList mSectionList;
} NNSSndHeap;

// Values of mSeqType: no sequence yet (0), a plain sequence number (1, still written as the literal 1) or one from the
// sequence archive (2).
#define SOUND_SEQ_TYPE_NONE 0

// Maximum volume of a player or sequence.
#define SOUND_PLAYER_VOLUME_MAX 0x7f

// mStatus values: unused, set up and started, fading out before the stop.
typedef enum NNSSndSeqPlayerStatus {
    SEQ_PLAYER_FREE = 0,
    SEQ_PLAYER_ACTIVE = 1,
    SEQ_PLAYER_FADING_OUT = 2,
} NNSSndSeqPlayerStatus;

typedef struct NNSSndPlayer {
    /* 00 */ NNSFndList mPlayerList;
    /* 0c */ NNSFndList mHeapList;
    /* 18 */ u32 mPlayableSeqCount;
    /* 1c */ s32 mAllocChBitFlag;
    /* 20 */ u8 mVolume;
    /* 21 */ u8 mUnk_21[3];
} NNSSndPlayer;

// A sequence player: its handle, player, heap, links, fader and status; most functions take a pointer to its handle.
typedef struct NNSSndSeqPlayer {
    /* 00 */ struct NNSSndSeqPlayer **mHandle;
    /* 04 */ struct NNSSndPlayer *mPlayer;
    /* 08 */ struct NNSSndPlayerHeap *mHeap;
    /* 0c */ u8 mPlayerLink[8];
    /* 14 */ u8 mPrioLink[8];
    /* 1c */ NNSSndFader mFader;
    /* 2c */ u8 mStatus;
    /* 2d */ u8 mStartFlag;
    /* 2e */ u8 mPauseFlag;
    /* 2f */ u8 mPrepareFlag;
    /* 30 */ u32 mCommandTag;
    /* 34 */ u16 mSeqType;
    /* 36 */ u8 mPad2[2];
    /* 38 */ u16 mSeqNo;
    /* 3a */ u16 mSeqArcIndex;
    /* 3c */ u8 mPlayerNo;
    /* 3d */ u8 mPrio;
    /* 3e */ s16 mVolume;
    /* 40 */ u8 mInitVolume;
    /* 41 */ u8 mExtVolume;
    /* 42 */ u8 mPad3[2];
} NNSSndSeqPlayer;

struct NNSSndPlayerHeap {
    /* 00 */ u8 mLink[8];
    /* 08 */ NNSSndHeap *mHandle;
    /* 0c */ NNSSndSeqPlayer *mPlayer;
    /* 10 */ u32 mPlayerNo;
    /* 14 */ u8 mHeapStorage[1];
};

#define SOUND_SEQ_TYPE_ARCHIVE 2

// Called with the memory of a block, its size and the two values given to NNS_SndHeapAlloc when the heap frees it.
typedef void (*NNSSndHeapDisposeCallback)(void *mem, u32 size, void *data1, u32 data2);

#ifdef __cplusplus
extern "C" {
#endif

void NNSi_SndPlayerStartSeq(NNSSndSeqPlayer *seq, const void *data, u32 offset, SNDBankData *bank);
void NNSi_SndPlayerStopSeq(NNSSndSeqPlayer *seq, int fadeSteps);
NNSSndHeap *NNSi_SndPlayerAllocHeap(int index, NNSSndSeqPlayer *seq);
void InitPlayer(NNSSndSeqPlayer *seq);
void InsertPlayerList(NNSSndPlayer *player, NNSSndSeqPlayer *seq);
void InsertPrioList(NNSSndSeqPlayer *seq);
void ForceStopSeq(NNSSndSeqPlayer *seq);
NNSSndSeqPlayer *AllocSeqPlayer(int priority);
void ShutdownPlayer(NNSSndSeqPlayer *seq);
void PlayerHeapDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
void SetPlayerPriority(NNSSndSeqPlayer *seq, int priority);
void PlayerFreeSeqPlayer(NNSSndSeqPlayer *seq);
NNSSndSeqPlayer *NNSi_SndPlayerAllocSeqPlayer(NNSSndSeqPlayer **handle, int index, int priority);
void NNSi_SndPlayerMain(void);
void NNSi_SndPlayerInit(void);
void NNS_SndPlayerSetSeqArcNo(NNSSndSeqPlayer **handle, int archive, int index);
void NNS_SndPlayerSetSeqNo(NNSSndSeqPlayer **handle, int number);
void PlayerSetTrackPan(NNSSndSeqPlayer **handle, u32 trackBitMask, int pan);
void PlayerSetTrackPitch(NNSSndSeqPlayer **handle, u32 trackBitMask, int pitch);
void PlayerSetChannelPriority(NNSSndSeqPlayer **handle, int priority);
void NNS_SndPlayerMoveVolume(NNSSndSeqPlayer **handle, int target, int steps);
void NNS_SndPlayerSetInitialVolume(NNSSndSeqPlayer **handle, int volume);
NNSSndSeqPlayer *NNS_SndPlayerSetVolume(NNSSndSeqPlayer **handle, int volume);
void NNS_SndHandleReleaseSeq(NNSSndSeqPlayer **handle);
void HandleInit(NNSSndSeqPlayer **handle);
void NNS_SndPlayerStopSeqAll(u32 fadeSteps);
u32 NNS_SndPlayerStopSeq(NNSSndSeqPlayer **handle, u32 fadeSteps);
BOOL NNS_SndPlayerCreateHeap(int index, NNSSndHeap *heap, u32 size);
void SetSoundPlayerChannelMask(u32 playerNo, u32 chBitFlag);
void NNS_SndPlayerSetPlayableSeqCount(s32 index, s32 seqCount);

#ifdef __cplusplus
}
#endif

extern NNSFndList sFreeSeqPlayerList;
extern NNSFndList sPrioList;
extern NNSSndSeqPlayer sSeqPlayer[16];
extern NNSSndPlayer sPlayer[32];
