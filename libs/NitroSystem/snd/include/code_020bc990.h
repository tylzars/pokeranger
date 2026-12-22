#pragma once

#include "types.h"
#include "code_020c931c.h"
#include "linked_list_ops.h"
#include "sound_fader.h"
#include "sound_player_control.h"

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

#ifdef __cplusplus
extern "C" {
#endif

void NNS_SndUnlockChannel(u32 channels);
BOOL NNS_SndLockChannel(u32 channels);
void SetPlayerPriority(NNSSndSeqPlayer *seq, int priority);
void PlayerHeapDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
void ShutdownPlayer(NNSSndSeqPlayer *seq);
NNSSndSeqPlayer *AllocSeqPlayer(int priority);
void ForceStopSeq(NNSSndSeqPlayer *seq);
void InsertPrioList(NNSSndSeqPlayer *seq);
void InsertPlayerList(NNSSndPlayer *player, NNSSndSeqPlayer *seq);
void InitPlayer(NNSSndSeqPlayer *seq);
NNSSndHeap *NNSi_SndPlayerAllocHeap(int index, NNSSndSeqPlayer *seq);
void NNSi_SndPlayerStopSeq(NNSSndSeqPlayer *seq, int fadeSteps);
void NNSi_SndPlayerStartSeq(NNSSndSeqPlayer *seq, void *data, u32 offset, SNDBankData *bank);

#ifdef __cplusplus
}
#endif

extern NNSFndList sFreeSeqPlayerList;
extern NNSFndList sPrioList;
extern NNSSndSeqPlayer sSeqPlayer[16];
