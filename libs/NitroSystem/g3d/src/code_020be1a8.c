#include "code_020be1a8.h"
#include "code_020bdd10.h"
#include "code_020bdd1c.h"
#include "code_020be510.h"
#include "code_020cb8fc.h"
#include "code_020cb968.h"
#include "code_020cbb2c.h"
#include "code_020cbc00.h"
#include "code_020cbe2c.h"
#include "code_020bdd28.h"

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
