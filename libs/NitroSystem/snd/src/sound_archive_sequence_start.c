#include "sound_archive_data_loading.h"
#include "sound_archive_sequence_start.h"
#include "sound_sequence_archive_entry_lookup.h"
#include "sound_fader.h"
#include "sound_sequence_players.h"
#include "sound_archive_open_and_lookup.h"
#include "sound_channel_alarm_and_capture_locks.h"

// Sets each player's sequence count and channels and creates its heaps.
BOOL NNS_SndArcPlayerSetup(NNSSndHeap *heap) {
    s32 playerIndex;
    NNSSndArcPlayerInfo *playerEntry;
    s32 seqIndex;

    ArcGetCurrent();
    for (playerIndex = 0; playerIndex < 32; playerIndex++) {
        playerEntry = ArcGetPlayerInfo(playerIndex);
        if (playerEntry == 0) {
            continue;
        }
        NNS_SndPlayerSetPlayableSeqCount(playerIndex, playerEntry->mSeqMax);
        SetSoundPlayerChannelMask(playerIndex, playerEntry->mAllocChBitFlag);
        if (playerEntry->mHeapSize == 0 || heap == 0) {
            continue;
        }
        for (seqIndex = 0; seqIndex < playerEntry->mSeqMax; seqIndex++) {
            if (NNS_SndPlayerCreateHeap(playerIndex, heap, playerEntry->mHeapSize) == 0) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

BOOL NNS_SndArcPlayerStartSeq(NNSSndSeqPlayer **handle, s32 seqNo) {
    NNSSndArcSeqInfo *info;

    info = ArcGetSeqInfo(seqNo);
    if (info == 0) {
        return FALSE;
    }
    return StartSeq(handle, info->mParam.mPlayerNo, info->mParam.mBankNo, info->mParam.mPlayerPrio, info, seqNo);
}

BOOL NNS_SndArcPlayerStartSeqArc(NNSSndSeqPlayer **handle, u32 seqArcNo, u32 index) {
    NNSSndSeqArc *seqArcData;
    NNSSndSeqArcSeqInfo *seqEntry;
    NNSSndArcSeqArcInfo *info;

    info = ArcGetSeqArcInfo(seqArcNo);
    if (info == 0) {
        return FALSE;
    }
    seqArcData = ArcGetFileAddress(info->mFileId);
    if (seqArcData == 0) {
        return FALSE;
    }
    seqEntry = NNSi_SndSeqArcGetSeqInfo(seqArcData, index);
    if (seqEntry == 0) {
        return FALSE;
    }
    return StartSeqArc(handle, seqEntry->mParam.mPlayerNo, seqEntry->mParam.mBankNo, seqEntry->mParam.mPlayerPrio,
                       seqEntry, seqArcData, seqArcNo, index);
}

// A negative player, bank or priority takes the value from the entry.
BOOL NNS_SndArcPlayerStartSeqArcEx(NNSSndSeqPlayer **handle, s32 playerNo, s32 bankNo, s32 playerPrio, s32 seqArcNo,
                                   s32 index) {
    NNSSndSeqArc *seqArcData;
    NNSSndSeqArcSeqInfo *seqEntry;
    NNSSndArcSeqArcInfo *info;

    info = ArcGetSeqArcInfo(seqArcNo);
    if (info == 0) {
        return FALSE;
    }
    seqArcData = ArcGetFileAddress(info->mFileId);
    if (seqArcData == 0) {
        return FALSE;
    }
    seqEntry = NNSi_SndSeqArcGetSeqInfo(seqArcData, index);
    if (seqEntry == 0) {
        return FALSE;
    }
    if (playerPrio < 0) {
        playerPrio = seqEntry->mParam.mPlayerPrio;
    }
    if (bankNo < 0) {
        bankNo = seqEntry->mParam.mBankNo;
    }
    if (playerNo < 0) {
        playerNo = seqEntry->mParam.mPlayerNo;
    }
    return StartSeqArc(handle, playerNo, bankNo, playerPrio, seqEntry, seqArcData, seqArcNo, index);
}

BOOL StartSeq(NNSSndSeqPlayer **handle, s32 playerNo, s32 bankNo, s32 playerPrio, NNSSndArcSeqInfo *info, s32 seqNo) {
    NNSSndSeqPlayer *seqPlayer;
    NNSSndSeqData *seq;
    SNDBankData *bank;
    NNSSndHeap *heap;

    seqPlayer = NNSi_SndPlayerAllocSeqPlayer(handle, playerNo, playerPrio);
    if (seqPlayer == 0) {
        return FALSE;
    }
    heap = NNSi_SndPlayerAllocHeap(playerNo, seqPlayer);
    if (NNSi_SndArcLoadBank(bankNo, 6, heap, 0, &bank) != 0) {
        PlayerFreeSeqPlayer(seqPlayer);
        return FALSE;
    }
    if (NNSi_SndArcLoadSeq(seqNo, 1, heap, 0, &seq) != 0) {
        PlayerFreeSeqPlayer(seqPlayer);
        return FALSE;
    }
    NNSi_SndPlayerStartSeq(seqPlayer, (u8 *) seq + seq->mBaseOffset, 0, bank);
    NNS_SndPlayerSetInitialVolume(handle, info->mParam.mVolume);
    PlayerSetChannelPriority(handle, info->mParam.mChannelPrio);
    NNS_SndPlayerSetSeqNo(handle, seqNo);
    return TRUE;
}

BOOL StartSeqArc(NNSSndSeqPlayer **handle, s32 playerNo, s32 bankNo, s32 playerPrio, NNSSndSeqArcSeqInfo *sound,
                 NNSSndSeqArc *seqArc, u32 seqArcNo, u32 index) {
    void *seqPlayer;
    SNDBankData *bank;
    NNSSndHeap *heap;

    seqPlayer = NNSi_SndPlayerAllocSeqPlayer(handle, playerNo, playerPrio);
    if (seqPlayer == 0) {
        return FALSE;
    }
    heap = NNSi_SndPlayerAllocHeap(playerNo, seqPlayer);
    if (NNSi_SndArcLoadBank(bankNo, 6, heap, 0, &bank) != 0) {
        PlayerFreeSeqPlayer(seqPlayer);
        return FALSE;
    }
    NNSi_SndPlayerStartSeq(seqPlayer, (u8 *) seqArc + seqArc->mBaseOffset, sound->mOffset, bank);
    NNS_SndPlayerSetInitialVolume(handle, sound->mParam.mVolume);
    PlayerSetChannelPriority(handle, sound->mParam.mChannelPrio);
    NNS_SndPlayerSetSeqArcNo(handle, seqArcNo, index);
    return TRUE;
}
