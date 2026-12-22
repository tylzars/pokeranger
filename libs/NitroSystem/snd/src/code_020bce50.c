#include "code_020bce50.h"
#include "code_020c8de4.h"
#include "code_020c931c.h"
#include "linked_list_init.h"
#include "linked_list_ops.h"
#include "sound_fader.h"
#include "sound_player_control.h"

extern NNSFndList data_020f5058;
extern NNSFndList sPrioList;
void NNS_FndAppendListObject(NNSFndList *list, void *object);
extern NNSSndSeqPlayer sSeqPlayer[16];
void ForceStopSeq(NNSSndSeqPlayer *seq);
void ShutdownPlayer(NNSSndSeqPlayer *seq);
s32 NNSi_SndFaderGet(NNSSndFader *fade);
extern const s16 gVolumeDecibelTable[128];
void NNS_SndHandleReleaseSeq(NNSSndSeqPlayer **handle);
NNSSndSeqPlayer *AllocSeqPlayer(int priority);
void InsertPlayerList(NNSSndPlayer *player, NNSSndSeqPlayer *seq);

// Marks the sequence of handle as a plain sequence number: NNSSndSeqPlayer.mSeqType 1 and NNSSndSeqPlayer.mSeqNo.
void NNS_SndPlayerSetSeqNo(NNSSndSeqPlayer **handle, int number) {
    NNSSndSeqPlayer *seq = *handle;

    if (seq != 0) {
        seq->mSeqType = 1;
        (*handle)->mSeqNo = number;
    }
}

// Marks the sequence of handle as a sequence archive entry: NNSSndSeqPlayer.mSeqType 2, NNSSndSeqPlayer.mSeqNo and
// NNSSndSeqPlayer.mSeqArcIndex.
void NNS_SndPlayerSetSeqArcNo(NNSSndSeqPlayer **handle, int archive, int index) {
    if (*handle == 0) {
        return;
    }
    (*handle)->mSeqType = SOUND_SEQ_TYPE_ARCHIVE;
    (*handle)->mSeqNo = archive;
    (*handle)->mSeqArcIndex = index;
}

// Sets up the lists of busy and free sequence players, and the player objects.
void NNSi_SndPlayerInit(void) {
    s32 index;
    NNSSndSeqPlayer *seq;
    NNSSndPlayer *playerSlot;

    NNS_FndInitList(&sPrioList, 0x14);
    NNS_FndInitList(&data_020f5058, 0x14);
    for (index = 0, seq = sSeqPlayer; index < 16; index++, seq++) {
        seq->mStatus = SEQ_PLAYER_FREE;
        seq->mPlayerNo = index;
        NNS_FndAppendListObject(&data_020f5058, seq);
    }
    for (index = 0, playerSlot = sPlayer; index < 32; index++, playerSlot++) {
        NNS_FndInitList(&playerSlot->mPlayerList, 0xc);
        NNS_FndInitList(&playerSlot->mHeapList, 0);
        playerSlot->mVolume = SOUND_PLAYER_VOLUME_MAX;
        playerSlot->mPlayableSeqCount = 1;
        playerSlot->mAllocChBitFlag = 0;
    }
}

// Updates every busy sequence player: marks the started ones, shuts down the finished ones, steps the fader and
// sets the player volume from the volume factors.
void NNSi_SndPlayerMain(void) {
    u32 status;
    NNSSndSeqPlayer *seq;
    NNSSndSeqPlayer *next;
    s32 extDecibel;
    s32 initDecibel;
    s32 playerDecibel;
    s32 volume;

    status = SND_GetPlayerStatus();
    for (seq = NNS_FndGetNextListObject(&sPrioList, 0); seq != 0; seq = next) {
        next = NNS_FndGetNextListObject(&sPrioList, seq);
        if (seq->mStartFlag == 0 && SND_IsFinishedCommandTag(seq->mCommandTag) != 0) {
            seq->mStartFlag = 1;
        }
        if (seq->mStartFlag != 0 && (status & (1 << seq->mPlayerNo)) == 0) {
            ShutdownPlayer(seq);
            continue;
        }
        NNSi_SndFaderUpdate(&seq->mFader);
        extDecibel = gVolumeDecibelTable[seq->mExtVolume];
        initDecibel = gVolumeDecibelTable[seq->mInitVolume];
        playerDecibel = gVolumeDecibelTable[seq->mPlayer->mVolume];
        volume = gVolumeDecibelTable[NNSi_SndFaderGet(&seq->mFader) >> 8];
        volume += playerDecibel + (initDecibel + extDecibel);
        if (volume < -723) {
            volume = -723;
        } else if (volume > 0) {
            volume = 0;
        }
        if (volume != seq->mVolume) {
            SND_SetPlayerVolume(seq->mPlayerNo, volume);
            seq->mVolume = volume;
        }
        if (seq->mStatus == SEQ_PLAYER_FADING_OUT && NNSi_SndFaderIsFinished(&seq->mFader) != 0) {
            ForceStopSeq(seq);
        }
        if (seq->mPrepareFlag != 0) {
            SND_StartPreparedSeq(seq->mPlayerNo);
            seq->mPrepareFlag = 0;
        }
    }
}

// Attaches a sequence player of player index to handle after letting go of the one it held. A full player or a
// full set of sequence players gives up its lowest priority sequence when priority is not lower than it. Returns 0
// when none could be taken.
NNSSndSeqPlayer *NNSi_SndPlayerAllocSeqPlayer(NNSSndSeqPlayer **handle, int index, int priority) {
    NNSSndSeqPlayer *seq = *handle;
    NNSSndPlayer *playerSlot = &sPlayer[index];

    if (seq != 0) {
        NNS_SndHandleReleaseSeq(handle);
    }
    if (playerSlot->mPlayerList.mCount >= playerSlot->mPlayableSeqCount) {
        seq = NNS_FndGetNextListObject(&playerSlot->mPlayerList, 0);
        if (seq == 0) {
            return 0;
        }
        if (priority < seq->mPrio) {
            return 0;
        }
        ForceStopSeq(seq);
    }
    seq = AllocSeqPlayer(priority);
    if (seq == 0) {
        return 0;
    }
    InsertPlayerList(playerSlot, seq);
    seq->mHandle = handle;
    *handle = seq;
    return seq;
}
