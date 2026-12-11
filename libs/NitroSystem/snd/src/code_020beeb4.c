#include "code_020beeb4.h"
#include "code_020c931c.h"

NNSSndArcGroupInfo *func_020bde60(s32 groupNo);
NNSSndArcSeqInfo *func_020be11c(s32 seqNo);
NNSSndSeqData *func_020bee38(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
void *func_020bdd44(u32 fileId);
NNSSndArcSeqArcInfo *func_020be0b8(s32 seqArcNo);
NNSSndSeqArc *func_020bedbc(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
SNDBankData *func_020bed40(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
NNSSndArcBankInfo *func_020be054(s32 bankNo);
NNSSndArcWaveArcInfo *func_020bdff0(s32 waveArcNo);
BOOL LoadSingleWaves(SNDWaveArc *waveArc, SNDBankData *bank, s32 waveArcNo, u32 fileId, NNSSndHeap *heap);
SNDWaveArc *LoadWaveArcTable(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
SNDWaveArc *func_020becc4(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
s32 func_020bdd8c(u32 fileId, void *buffer, u32 size, u32 offset);
void DC_StoreRange(const void *startAddr, u32 nBytes);
u32 func_020bde10(u32 fileId);
void *NNS_SndHeapAlloc(NNSSndHeap *heap, u32 size, NNSSndHeapDisposeCallback callback, void *data1, u32 data2);

NNSSndArcLoadResult NNSi_SndArcLoadGroup(s32 groupNo, NNSSndHeap *heap) {
    NNSSndArcGroupInfo *info;
    u32 itemIndex;
    NNSSndArcGroupItem *item;
    NNSSndArcLoadResult result;

    info = func_020bde60(groupNo);
    if (info == 0) {
        return NNS_SND_ARC_LOAD_ERROR_INVALID_GROUP_NO;
    }
    for (itemIndex = 0; itemIndex < info->mCount; itemIndex++) {
        item = &info->mItem[itemIndex];
        switch (item->mType) {
            case GROUP_ITEM_SEQUENCE:
                result = NNSi_SndArcLoadSeq(item->mIndex, item->mLoadFlag, heap, 1, 0);
                if (result != NNS_SND_ARC_LOAD_SUCESS) {
                    return result;
                }
                break;
            case GROUP_ITEM_SEQUENCE_SET:
                result = NNSi_SndArcLoadSeqArc(item->mIndex, item->mLoadFlag, heap, 1, 0);
                if (result != NNS_SND_ARC_LOAD_SUCESS) {
                    return result;
                }
                break;
            case GROUP_ITEM_SOUND_BANK:
                result = NNSi_SndArcLoadBank(item->mIndex, item->mLoadFlag, heap, 1, 0);
                if (result != NNS_SND_ARC_LOAD_SUCESS) {
                    return result;
                }
                break;
            case GROUP_ITEM_WAVE_SET:
                result = NNSi_SndArcLoadWaveArc(item->mIndex, item->mLoadFlag, heap, 1, 0);
                if (result != NNS_SND_ARC_LOAD_SUCESS) {
                    return result;
                }
                break;
        }
    }
    return NNS_SND_ARC_LOAD_SUCESS;
}

NNSSndArcLoadResult NNSi_SndArcLoadSeq(s32 seqNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr,
                                       NNSSndSeqData **pData) {
    NNSSndArcSeqInfo *seqEntry;
    NNSSndSeqData *loadedSeq;
    NNSSndArcLoadResult result;

    seqEntry = func_020be11c(seqNo);
    if (seqEntry == 0) {
        return NNS_SND_ARC_LOAD_ERROR_INVALID_SEQ_NO;
    }
    result = NNSi_SndArcLoadBank(seqEntry->mParam.mBankNo, loadFlag, heap, bSetAddr, 0);
    if (result != NNS_SND_ARC_LOAD_SUCESS) {
        return result;
    }
    if (loadFlag & 1) {
        loadedSeq = func_020bee38(seqEntry->mFileId, heap, bSetAddr);
        if (loadedSeq == 0) {
            return NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_SEQ;
        }
    } else {
        loadedSeq = func_020bdd44(seqEntry->mFileId);
    }
    if (pData != 0) {
        *pData = loadedSeq;
    }
    return NNS_SND_ARC_LOAD_SUCESS;
}

NNSSndArcLoadResult NNSi_SndArcLoadSeqArc(s32 seqArcNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr,
                                          NNSSndSeqArc **pData) {
    NNSSndArcSeqArcInfo *arcEntry;
    NNSSndSeqArc *loadedArc;

    arcEntry = func_020be0b8(seqArcNo);
    if (arcEntry == 0) {
        return NNS_SND_ARC_LOAD_ERROR_INVALID_SEQARC_NO;
    }
    if (loadFlag & 8) {
        loadedArc = func_020bedbc(arcEntry->mFileId, heap, bSetAddr);
        if (loadedArc == 0) {
            return NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_SEQARC;
        }
    } else {
        loadedArc = func_020bdd44(arcEntry->mFileId);
    }
    if (pData != 0) {
        *pData = loadedArc;
    }
    return NNS_SND_ARC_LOAD_SUCESS;
}

// Loads the bank and its wave archives, and assigns them to the bank.
NNSSndArcLoadResult NNSi_SndArcLoadBank(s32 bankNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr,
                                        SNDBankData **pData) {
    NNSSndArcBankInfo *bankEntry;
    NNSSndArcWaveArcInfo *waveEntry;
    SNDWaveArc *loadedWaveArc;
    SNDBankData *bank;
    s32 waveArcIndex;
    u32 loadWave;
    NNSSndArcLoadResult result;

    bankEntry = func_020be054(bankNo);
    if (bankEntry == 0) {
        return NNS_SND_ARC_LOAD_ERROR_INVALID_BANK_NO;
    }
    if (loadFlag & 2) {
        bank = func_020bed40(bankEntry->mFileId, heap, bSetAddr);
        if (bank == 0) {
            return NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_BANK;
        }
    } else {
        bank = func_020bdd44(bankEntry->mFileId);
    }
    loadWave = loadFlag & 4;
    for (waveArcIndex = 0; waveArcIndex < 4; waveArcIndex++) {
        if (bankEntry->mWaveArcNo[waveArcIndex] != 0xffff) {
            waveEntry = func_020bdff0(bankEntry->mWaveArcNo[waveArcIndex]);
            if (waveEntry == 0) {
                return NNS_SND_ARC_LOAD_ERROR_INVALID_WAVEARC_NO;
            }
            result =
                NNSi_SndArcLoadWaveArc(bankEntry->mWaveArcNo[waveArcIndex], loadFlag, heap, bSetAddr, &loadedWaveArc);
            if (result != NNS_SND_ARC_LOAD_SUCESS) {
                return result;
            }
            if ((waveEntry->mFlags & 1) && loadWave) {
                if (LoadSingleWaves(loadedWaveArc, bank, waveArcIndex, waveEntry->mFileId, heap) == 0) {
                    return NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_WAVE;
                }
            }
            if (bank != 0 && loadedWaveArc != 0) {
                SND_AssignWaveArc(bank, waveArcIndex, loadedWaveArc);
            }
        }
    }
    if (pData != 0) {
        *pData = bank;
    }
    return NNS_SND_ARC_LOAD_SUCESS;
}

NNSSndArcLoadResult NNSi_SndArcLoadWaveArc(s32 waveArcNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr,
                                           SNDWaveArc **pData) {
    NNSSndArcWaveArcInfo *waveEntry;
    SNDWaveArc *loadedWaveArc;

    waveEntry = func_020bdff0(waveArcNo);
    if (waveEntry == 0) {
        return NNS_SND_ARC_LOAD_ERROR_INVALID_WAVEARC_NO;
    }
    if (loadFlag & 4) {
        if (waveEntry->mFlags & 1) {
            loadedWaveArc = LoadWaveArcTable(waveEntry->mFileId, heap, bSetAddr);
        } else {
            loadedWaveArc = func_020becc4(waveEntry->mFileId, heap, bSetAddr);
        }
        if (loadedWaveArc == 0) {
            return NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_WAVE;
        }
    } else {
        loadedWaveArc = func_020bdd44(waveEntry->mFileId);
    }
    if (pData != 0) {
        *pData = loadedWaveArc;
    }
    return NNS_SND_ARC_LOAD_SUCESS;
}

void *NNSi_SndArcLoadFile(u32 fileId, NNSSndHeapDisposeCallback callback, void *data1, u32 data2, NNSSndHeap *heap) {
    u32 size;
    u8 *buffer;

    size = func_020bde10(fileId);
    if (size == 0) {
        return 0;
    }
    if (heap == 0) {
        return 0;
    }
    buffer = NNS_SndHeapAlloc(heap, size + 0x20, callback, data1, data2);
    if (buffer == 0) {
        return 0;
    }
    if (func_020bdd8c(fileId, buffer, size, 0) != size) {
        return 0;
    }
    DC_StoreRange(buffer, size);
    return buffer;
}
