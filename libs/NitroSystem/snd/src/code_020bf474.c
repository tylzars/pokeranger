#include "code_020bf474.h"
#include "sound_fader.h"
#include "sound_player_control.h"

NNSSndArc *func_020be180(void);
BOOL NNS_SndPlayerCreateHeap(int index, NNSSndHeap *heap, u32 size);
NNSSndArcPlayerInfo *func_020bdf28(s32 playerNo);
void func_020bd38c(u32 index, u32 channels);
NNSSndArcSeqInfo *func_020be11c(s32 seqNo);
NNSSndArcSeqArcInfo *func_020be0b8(s32 seqArcNo);
void *func_020bdd44(u32 fileId);
void NNS_SndPlayerSetSeqNo(NNSSndSeqPlayer **handle, int number);
void NNSi_SndPlayerStartSeq(NNSSndSeqPlayer *seq, void *data, u32 offset, SNDBankData *bank);
void func_020bce44(NNSSndSeqPlayer *seq);
NNSSndArcLoadResult NNSi_SndArcLoadSeq(s32 seqNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr,
                                       NNSSndSeqData **pData);
void NNS_SndPlayerSetInitialVolume(NNSSndSeqPlayer **handle, int volume);
NNSSndSeqPlayer *NNSi_SndPlayerAllocSeqPlayer(NNSSndSeqPlayer **handle, int index, int priority);
NNSSndHeap *NNSi_SndPlayerAllocHeap(int index, NNSSndSeqPlayer *seq);
void func_020bd1dc(NNSSndSeqPlayer **handle, int priority);
NNSSndArcLoadResult NNSi_SndArcLoadBank(s32 bankNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr,
                                        SNDBankData **pData);
void NNS_SndPlayerSetSeqArcNo(NNSSndSeqPlayer **handle, int archive, int index);
NNSSndArcLoadResult NNSi_SndArcLoadGroup(s32 groupNo, NNSSndHeap *heap);

// Sets each player's sequence count and channels and creates its heaps.
BOOL NNS_SndArcPlayerSetup(NNSSndHeap *heap) {
    s32 playerIndex;
    NNSSndArcPlayerInfo *playerEntry;
    s32 seqIndex;

    func_020be180();
    for (playerIndex = 0; playerIndex < 32; playerIndex++) {
        playerEntry = func_020bdf28(playerIndex);
        if (playerEntry == 0) {
            continue;
        }
        NNS_SndPlayerSetPlayableSeqCount(playerIndex, playerEntry->mSeqMax);
        func_020bd38c(playerIndex, playerEntry->mAllocChBitFlag);
        if (playerEntry->mHeapSize == 0 || heap == 0) {
            continue;
        }
        for (seqIndex = 0; seqIndex < playerEntry->mSeqMax; seqIndex++) {
            if (NNS_SndPlayerCreateHeap(playerIndex, heap, playerEntry->mHeapSize) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

BOOL NNS_SndArcPlayerStartSeq(NNSSndSeqPlayer **handle, s32 seqNo) {
    NNSSndArcSeqInfo *info;

    info = func_020be11c(seqNo);
    if (info == 0) {
        return 0;
    }
    return StartSeq(handle, info->mParam.mPlayerNo, info->mParam.mBankNo, info->mParam.mPlayerPrio, info, seqNo);
}

BOOL NNS_SndArcPlayerStartSeqArc(NNSSndSeqPlayer **handle, u32 seqArcNo, u32 index) {
    NNSSndSeqArc *seqArcData;
    NNSSndSeqArcSeqInfo *seqEntry;
    NNSSndArcSeqArcInfo *info;

    info = func_020be0b8(seqArcNo);
    if (info == 0) {
        return 0;
    }
    seqArcData = func_020bdd44(info->mFileId);
    if (seqArcData == 0) {
        return 0;
    }
    seqEntry = NNSi_SndSeqArcGetSeqInfo(seqArcData, index);
    if (seqEntry == 0) {
        return 0;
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

    info = func_020be0b8(seqArcNo);
    if (info == 0) {
        return 0;
    }
    seqArcData = func_020bdd44(info->mFileId);
    if (seqArcData == 0) {
        return 0;
    }
    seqEntry = NNSi_SndSeqArcGetSeqInfo(seqArcData, index);
    if (seqEntry == 0) {
        return 0;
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
        return 0;
    }
    heap = NNSi_SndPlayerAllocHeap(playerNo, seqPlayer);
    if (NNSi_SndArcLoadBank(bankNo, 6, heap, 0, &bank) != 0) {
        func_020bce44(seqPlayer);
        return 0;
    }
    if (NNSi_SndArcLoadSeq(seqNo, 1, heap, 0, &seq) != 0) {
        func_020bce44(seqPlayer);
        return 0;
    }
    NNSi_SndPlayerStartSeq(seqPlayer, (u8 *) seq + seq->mBaseOffset, 0, bank);
    NNS_SndPlayerSetInitialVolume(handle, info->mParam.mVolume);
    func_020bd1dc(handle, info->mParam.mChannelPrio);
    NNS_SndPlayerSetSeqNo(handle, seqNo);
    return 1;
}

BOOL StartSeqArc(NNSSndSeqPlayer **handle, s32 playerNo, s32 bankNo, s32 playerPrio, NNSSndSeqArcSeqInfo *sound,
                 NNSSndSeqArc *seqArc, u32 seqArcNo, u32 index) {
    void *seqPlayer;
    SNDBankData *bank;
    NNSSndHeap *heap;

    seqPlayer = NNSi_SndPlayerAllocSeqPlayer(handle, playerNo, playerPrio);
    if (seqPlayer == 0) {
        return 0;
    }
    heap = NNSi_SndPlayerAllocHeap(playerNo, seqPlayer);
    if (NNSi_SndArcLoadBank(bankNo, 6, heap, 0, &bank) != 0) {
        func_020bce44(seqPlayer);
        return 0;
    }
    NNSi_SndPlayerStartSeq(seqPlayer, (u8 *) seqArc + seqArc->mBaseOffset, sound->mOffset, bank);
    NNS_SndPlayerSetInitialVolume(handle, sound->mParam.mVolume);
    func_020bd1dc(handle, sound->mParam.mChannelPrio);
    NNS_SndPlayerSetSeqArcNo(handle, seqArcNo, index);
    return 1;
}

BOOL NNS_SndArcLoadGroup(s32 groupNo, NNSSndHeap *heap) {
    return NNSi_SndArcLoadGroup(groupNo, heap) == 0;
}
