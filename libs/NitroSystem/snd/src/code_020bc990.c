#include "code_020bc990.h"
#include "code_020c8de4.h"
#include "code_020c931c.h"
#include "linked_list_ops.h"
#include "sound_fader_init.h"
#include "sound_main_init_and_channel_locks.h"
#include "sound_player_control.h"

void NNSi_SndFaderSet(NNSSndFader *fade, s32 target, s32 steps);
void NNS_FndRemoveListObject(NNSFndList *list, void *object);
void NNS_SndHeapClear(NNSSndHeap *heap);
void NNS_FndInsertListObject(NNSFndList *list, void *target, void *object);
void NNS_FndAppendListObject(NNSFndList *list, void *object);
void NNS_SndHeapDestroy(NNSSndHeap *heap);

NNSFndList sFreeSeqPlayerList;
NNSFndList sPrioList;
NNSSndSeqPlayer sSeqPlayer[16];
NNSSndPlayer sPlayer[32];

// Prepares the sequence at offset of data on the sequence player, restricts its tracks to the channels
// of the player when it has any, and marks it as playing.
void NNSi_SndPlayerStartSeq(NNSSndSeqPlayer *seq, void *data, u32 offset, SNDBankData *bank) {
    NNSSndPlayer *playerSlot = seq->mPlayer;

    SND_PrepareSeq(seq->mPlayerNo, data, offset, bank);
    if (playerSlot->mAllocChBitFlag != 0) {
        SND_SetTrackAllocatableChannel(seq->mPlayerNo, 0xffff, playerSlot->mAllocChBitFlag);
    }
    InitPlayer(seq);
    seq->mCommandTag = SND_GetCurrentCommandTag();
    seq->mPrepareFlag = 1;
    seq->mStatus = SEQ_PLAYER_ACTIVE;
}

// Stops a playing sequence player at once for a fade of 0; otherwise starts the fade out and lowers its priority.
void NNSi_SndPlayerStopSeq(NNSSndSeqPlayer *seq, int fadeSteps) {
    if (seq == 0) {
        return;
    }
    if (seq->mStatus == SEQ_PLAYER_FREE) {
        return;
    }
    if (fadeSteps == 0) {
        ForceStopSeq(seq);
        return;
    }
    NNSi_SndFaderSet(&seq->mFader, 0, fadeSteps);
    SetPlayerPriority(seq, 0);
    seq->mStatus = SEQ_PLAYER_FADING_OUT;
}

// Takes a free player heap of index for seq, empties it and returns its heap.
NNSSndHeap *NNSi_SndPlayerAllocHeap(int index, NNSSndSeqPlayer *seq) {
    NNSSndPlayer *playerSlot = &sPlayer[index];
    NNSSndPlayerHeap *heap;

    heap = NNS_FndGetNextListObject(&playerSlot->mHeapList, 0);
    if (heap == 0) {
        return 0;
    }
    NNS_FndRemoveListObject(&playerSlot->mHeapList, heap);
    heap->mPlayer = seq;
    seq->mHeap = heap;
    NNS_SndHeapClear(heap->mHandle);
    return heap->mHandle;
}

// Resets the state of seq for a new sequence and starts its fader at full volume.
void InitPlayer(NNSSndSeqPlayer *seq) {
    seq->mPauseFlag = 0;
    seq->mStartFlag = 0;
    seq->mPrepareFlag = 0;
    seq->mSeqType = SOUND_SEQ_TYPE_NONE;
    seq->mVolume = 0;
    seq->mInitVolume = SOUND_PLAYER_VOLUME_MAX;
    seq->mExtVolume = SOUND_PLAYER_VOLUME_MAX;
    NNSi_SndFaderInit(&seq->mFader);
    NNSi_SndFaderSet(&seq->mFader, 0x7f00, 1);
}

// Inserts seq into the sequence player list of player, ordered by priority.
void InsertPlayerList(NNSSndPlayer *player, NNSSndSeqPlayer *seq) {
    NNSSndSeqPlayer *next;

    for (next = NNS_FndGetNextListObject(&player->mPlayerList, 0); next != 0;
         next = NNS_FndGetNextListObject(&player->mPlayerList, next)) {
        if (seq->mPrio < next->mPrio) {
            break;
        }
    }
    NNS_FndInsertListObject(&player->mPlayerList, next, seq);
    seq->mPlayer = player;
}

// Inserts seq into the list of all busy sequence players, ordered by priority.
void InsertPrioList(NNSSndSeqPlayer *seq) {
    NNSSndSeqPlayer *next;

    for (next = NNS_FndGetNextListObject(&sPrioList, 0); next != 0; next = NNS_FndGetNextListObject(&sPrioList, next)) {
        if (seq->mPrio < next->mPrio) {
            break;
        }
    }
    NNS_FndInsertListObject(&sPrioList, next, seq);
}

// Stops the sequence of seq at once and shuts the player down.
void ForceStopSeq(NNSSndSeqPlayer *seq) {
    if (seq->mStatus == SEQ_PLAYER_FADING_OUT) {
        SND_SetPlayerVolume(seq->mPlayerNo, -723);
    }
    SND_StopSeq(seq->mPlayerNo);
    ShutdownPlayer(seq);
}

// Takes the first free sequence player, or stops the lowest priority busy one when priority is not lower than its
// priority, and puts it into the busy list with priority priority. Returns 0 when none could be taken.
NNSSndSeqPlayer *AllocSeqPlayer(int priority) {
    NNSSndSeqPlayer *seq = NNS_FndGetNextListObject(&sFreeSeqPlayerList, 0);

    if (seq == 0) {
        seq = NNS_FndGetNextListObject(&sPrioList, 0);
        if (priority < seq->mPrio) {
            return 0;
        }
        ForceStopSeq(seq);
    }
    NNS_FndRemoveListObject(&sFreeSeqPlayerList, seq);
    seq->mPrio = priority;
    InsertPrioList(seq);
    return seq;
}

// Detaches seq from its handle, player and player heap, and moves it from the busy list to the free list.
void ShutdownPlayer(NNSSndSeqPlayer *seq) {
    NNSSndPlayer *playerSlot;

    if (seq->mHandle != 0) {
        *seq->mHandle = 0;
        seq->mHandle = 0;
    }
    playerSlot = seq->mPlayer;
    NNS_FndRemoveListObject(&playerSlot->mPlayerList, seq);
    seq->mPlayer = 0;
    if (seq->mHeap != 0) {
        NNS_FndAppendListObject(&playerSlot->mHeapList, seq->mHeap);
        seq->mHeap->mPlayer = 0;
        seq->mHeap = 0;
    }
    NNS_FndRemoveListObject(&sPrioList, seq);
    NNS_FndAppendListObject(&sFreeSeqPlayerList, seq);
    seq->mStatus = SEQ_PLAYER_FREE;
}

// Frees the heap of a player heap, and unlinks the player heap from the sequence player or from the heap list.
void PlayerHeapDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    NNSSndPlayerHeap *heap = mem;

    if (heap->mHandle == 0) {
        return;
    }
    NNS_SndHeapDestroy(heap->mHandle);
    if (heap->mPlayer != 0) {
        heap->mPlayer->mHeap = 0;
        return;
    }
    NNS_FndRemoveListObject(&sPlayer[heap->mPlayerNo].mHeapList, heap);
}

// Moves seq to the place of priority in its player list and in the busy list.
void SetPlayerPriority(NNSSndSeqPlayer *seq, int priority) {
    NNSSndPlayer *playerSlot = seq->mPlayer;

    if (playerSlot != 0) {
        NNS_FndRemoveListObject(&playerSlot->mPlayerList, seq);
        seq->mPlayer = 0;
    }
    NNS_FndRemoveListObject(&sPrioList, seq);
    seq->mPrio = priority;
    if (playerSlot != 0) {
        InsertPlayerList(playerSlot, seq);
    }
    InsertPrioList(seq);
}

// Locks the channels in channels unless one of them is already locked.
BOOL NNS_SndLockChannel(u32 channels) {
    if (channels == 0) {
        return TRUE;
    }
    if (channels & sChannelLock) {
        return FALSE;
    }
    SND_LockChannel(channels, 0);
    sChannelLock |= channels;
    return TRUE;
}

// Unlocks the channels in channels.
void NNS_SndUnlockChannel(u32 channels) {
    if (channels == 0) {
        return;
    }
    SND_UnlockChannel(channels, 0);
    sChannelLock &= ~channels;
}
