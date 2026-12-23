#include "sound_archive_open_and_lookup.h"
#include "sound_heap_allocation_and_levels.h"
#include "sound_archive_data_loading.h"
#include "file_open_read_and_seek.h"
#include "linked_list_add_remove_and_walk.h"

void ArcInit(NNSSndArc *arc, const u8 *filePath, NNSSndHeap *heap, BOOL symbolLoadFlag) {
    arc->mInfo = NULL;
    arc->mFat = NULL;
    arc->mSymbol = NULL;
    if (ConvertPathToFileID(&arc->mFileId, filePath) == 0) {
        return;
    }
    InitFile(&arc->mFile);
    if (OpenFileFast(&arc->mFile, arc->mFileId) == 0) {
        return;
    }
    arc->mFileOpen = 1;
    if (ArcSetup(arc, heap, symbolLoadFlag) != 0) {
        sCurrent = arc;
    }
}

BOOL ArcSetup(NNSSndArc *arc, NNSSndHeap *heap, BOOL symbolLoadFlag) {
    s32 bytesRead;

    if (SeekFile(&arc->mFile, 0, 0) == 0) {
        return FALSE;
    }
    if (ReadFile(&arc->mFile, arc, 0x30) != 0x30) {
        return FALSE;
    }
    if (heap != NULL) {
        arc->mInfo = NNS_SndHeapAlloc(heap, arc->mHeader.mInfoSize, InfoDisposeCallback, arc, 0);
        if (arc->mInfo == NULL) {
            return FALSE;
        }
        if (SeekFile(&arc->mFile, arc->mHeader.mInfoOffset, 0) == 0) {
            return FALSE;
        }
        bytesRead = ReadFile(&arc->mFile, arc->mInfo, arc->mHeader.mInfoSize);
        if (bytesRead != arc->mHeader.mInfoSize) {
            return FALSE;
        }
        arc->mFat = NNS_SndHeapAlloc(heap, arc->mHeader.mFatSize, FatDisposeCallback, arc, 0);
        if (arc->mFat == NULL) {
            return FALSE;
        }
        if (SeekFile(&arc->mFile, arc->mHeader.mFatOffset, 0) == 0) {
            return FALSE;
        }
        bytesRead = ReadFile(&arc->mFile, arc->mFat, arc->mHeader.mFatSize);
        if (bytesRead != arc->mHeader.mFatSize) {
            return FALSE;
        }
        if (symbolLoadFlag != 0 && arc->mHeader.mSymbolDataSize != 0) {
            arc->mSymbol = NNS_SndHeapAlloc(heap, arc->mHeader.mSymbolDataSize, SymbolDisposeCallback, arc, 0);
            if (arc->mSymbol == NULL) {
                return FALSE;
            }
            if (SeekFile(&arc->mFile, arc->mHeader.mSymbolDataOffset, 0) == 0) {
                return FALSE;
            }
            bytesRead = ReadFile(&arc->mFile, arc->mSymbol, arc->mHeader.mSymbolDataSize);
            if (bytesRead != arc->mHeader.mSymbolDataSize) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

NNSSndArc *NNS_SndArcSetCurrent(NNSSndArc *arc) {
    NNSSndArc *previousArc = sCurrent;

    sCurrent = arc;
    return previousArc;
}

extern NNSSndArc *sCurrent;

NNSSndArc *ArcGetCurrent(void) {
    return sCurrent;
}

NNSSndArcSeqInfo *ArcGetSeqInfo(s32 seqNo) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcInfo *info = arc->mInfo;
    NNSSndArcInfo *infoBase;
    u32 offset = info->mSeqOffset;
    ArcOffsetTable *table = offset == 0 ? NULL : PTR_AT(ArcOffsetTable, info, offset);

    if (table == NULL) {
        return NULL;
    }
    if (seqNo < 0) {
        return NULL;
    }
    if (seqNo >= table->mCount) {
        return NULL;
    }
    offset = table->mOffset[seqNo];
    infoBase = arc->mInfo;
    return offset == 0 ? NULL : PTR_AT(NNSSndArcSeqInfo, infoBase, offset);
}

NNSSndArcSeqArcInfo *ArcGetSeqArcInfo(s32 seqArcNo) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcInfo *info = arc->mInfo;
    NNSSndArcInfo *infoBase;
    u32 offset = info->mSeqArcOffset;
    ArcOffsetTable *table = offset == 0 ? NULL : PTR_AT(ArcOffsetTable, info, offset);

    if (table == NULL) {
        return NULL;
    }
    if (seqArcNo < 0) {
        return NULL;
    }
    if (seqArcNo >= table->mCount) {
        return NULL;
    }
    offset = table->mOffset[seqArcNo];
    infoBase = arc->mInfo;
    return offset == 0 ? NULL : PTR_AT(NNSSndArcSeqArcInfo, infoBase, offset);
}

NNSSndArcBankInfo *ArcGetBankInfo(s32 bankNo) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcInfo *info = arc->mInfo;
    NNSSndArcInfo *infoBase;
    u32 offset = info->mBankOffset;
    ArcOffsetTable *table = offset == 0 ? NULL : PTR_AT(ArcOffsetTable, info, offset);

    if (table == NULL) {
        return NULL;
    }
    if (bankNo < 0) {
        return NULL;
    }
    if (bankNo >= table->mCount) {
        return NULL;
    }
    offset = table->mOffset[bankNo];
    infoBase = arc->mInfo;
    return offset == 0 ? NULL : PTR_AT(NNSSndArcBankInfo, infoBase, offset);
}

NNSSndArcWaveArcInfo *ArcGetWaveArcInfo(s32 waveArcNo) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcInfo *info = arc->mInfo;
    NNSSndArcInfo *infoBase;
    u32 offset = info->mWaveArcOffset;
    ArcOffsetTable *table = offset == 0 ? NULL : PTR_AT(ArcOffsetTable, info, offset);

    if (table == NULL) {
        return NULL;
    }
    if (waveArcNo < 0) {
        return NULL;
    }
    if (waveArcNo >= table->mCount) {
        return NULL;
    }
    offset = table->mOffset[waveArcNo];
    infoBase = arc->mInfo;
    return offset == 0 ? NULL : PTR_AT(NNSSndArcWaveArcInfo, infoBase, offset);
}

StrmInfo *GetStrmInfo(s32 strmNo) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcInfo *info = arc->mInfo;
    NNSSndArcInfo *infoBase;
    u32 offset = info->mUnk_24;
    ArcOffsetTable *table = offset == 0 ? 0 : PTR_AT(ArcOffsetTable, info, offset);

    if (table == 0) {
        return 0;
    }
    if (strmNo < 0) {
        return 0;
    }
    if (strmNo >= table->mCount) {
        return 0;
    }
    offset = table->mOffset[strmNo];
    infoBase = arc->mInfo;
    return offset == 0 ? 0 : PTR_AT(StrmInfo, infoBase, offset);
}

NNSSndArcPlayerInfo *ArcGetPlayerInfo(s32 playerNo) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcInfo *info = arc->mInfo;
    NNSSndArcInfo *infoBase;
    u32 offset = info->mPlayerInfoOffset;
    ArcOffsetTable *table = offset == 0 ? 0 : PTR_AT(ArcOffsetTable, info, offset);

    if (table == 0) {
        return 0;
    }
    if (playerNo < 0) {
        return 0;
    }
    if (playerNo >= table->mCount) {
        return 0;
    }
    offset = table->mOffset[playerNo];
    infoBase = arc->mInfo;
    return offset == 0 ? 0 : PTR_AT(NNSSndArcPlayerInfo, infoBase, offset);
}

void *GetStrmPlayerInfo(s32 playerNo) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcInfo *info = arc->mInfo;
    NNSSndArcInfo *infoBase;
    u32 offset = info->mUnk_20;
    ArcOffsetTable *table = offset == 0 ? 0 : PTR_AT(ArcOffsetTable, info, offset);

    if (table == 0) {
        return 0;
    }
    if (playerNo < 0) {
        return 0;
    }
    if (playerNo >= table->mCount) {
        return 0;
    }
    offset = table->mOffset[playerNo];
    infoBase = arc->mInfo;
    return offset == 0 ? 0 : PTR_AT(void, infoBase, offset);
}

NNSSndArcGroupInfo *ArcGetGroupInfo(s32 groupNo) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcInfo *info = arc->mInfo;
    NNSSndArcInfo *infoBase;
    u32 offset = info->mGroupInfoOffset;
    ArcOffsetTable *table = offset == 0 ? 0 : PTR_AT(ArcOffsetTable, info, offset);

    if (table == 0) {
        return 0;
    }
    if (groupNo < 0) {
        return 0;
    }
    if (groupNo >= table->mCount) {
        return 0;
    }
    offset = table->mOffset[groupNo];
    infoBase = arc->mInfo;
    return offset == 0 ? 0 : PTR_AT(NNSSndArcGroupInfo, infoBase, offset);
}

u32 GetArcFileOffset(u32 fileId) {
    NNSSndArcFat *fat = sCurrent->mFat;

    if (fileId >= fat->mCount) {
        return 0;
    }
    return fat->mFiles[fileId].mOffset;
}

u32 ArcGetFileSize(u32 fileId) {
    NNSSndArcFat *fat = sCurrent->mFat;

    if (fileId >= fat->mCount) {
        return 0;
    }
    return fat->mFiles[fileId].mSize;
}

s32 ArcReadFile(u32 fileId, void *buffer, u32 size, u32 offset) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcFat *fat = arc->mFat;
    NNSSndArcFileInfo *entry;
    u32 restSize;

    if (fileId >= fat->mCount) {
        return -1;
    }
    entry = &fat->mFiles[fileId];
    restSize = entry->mSize - offset;
    if (size > restSize) {
        size = restSize;
    }
    if (SeekFile(&arc->mFile, entry->mOffset + offset, 0) == 0) {
        return -1;
    }
    return ReadFile(&arc->mFile, buffer, size);
}

void GetArcFileId(FSFileID *fileIdOut) {
    *fileIdOut = sCurrent->mFileId;
}

void *ArcGetFileAddress(u32 fileId) {
    NNSSndArcFat *fat = sCurrent->mFat;

    if (fileId >= fat->mCount) {
        return 0;
    }
    return fat->mFiles[fileId].mMem;
}

NNSSndArc *sCurrent;

void ArcSetFileAddress(u32 fileId, void *address) {
    sCurrent->mFat->mFiles[fileId].mMem = address;
}

void InfoDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    NNSSndArc *arc = data1;

    arc->mInfo = 0;
}

void FatDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    NNSSndArc *arc = data1;

    arc->mFat = 0;
}

void SymbolDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    NNSSndArc *arc = data1;

    arc->mSymbol = 0;
}
