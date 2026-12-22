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

void ArcInit(Unk020f5a6c *arc, const u8 *filePath, NNSSndHeap *heap, BOOL symbolLoadFlag) {
    arc->mUnk_88 = NULL;
    arc->mUnk_80 = NULL;
    arc->mUnk_84 = NULL;
    if (ConvertPathToFileID(&arc->mUnk_78, filePath) == 0) {
        return;
    }
    InitFile((FSFile *) arc->mUnk_34);
    if (OpenFileFast((FSFile *) arc->mUnk_34, arc->mUnk_78) == 0) {
        return;
    }
    arc->mUnk_30 = 1;
    if (ArcSetup(arc, heap, symbolLoadFlag) != 0) {
        sCurrent = arc;
    }
}

BOOL ArcSetup(Unk020f5a6c *arc, NNSSndHeap *heap, BOOL symbolLoadFlag) {
    s32 bytesRead;

    if (SeekFile((FSFile *) arc->mUnk_34, 0, 0) == 0) {
        return FALSE;
    }
    if (ReadFile((FSFile *) arc->mUnk_34, arc, 0x30) != 0x30) {
        return FALSE;
    }
    if (heap != NULL) {
        arc->mUnk_88 = NNS_SndHeapAlloc(heap, arc->mUnk_00.mInfoSize, SymbolDisposeCallback, arc, 0);
        if (arc->mUnk_88 == NULL) {
            return FALSE;
        }
        if (SeekFile((FSFile *) arc->mUnk_34, arc->mUnk_00.mInfoOffset, 0) == 0) {
            return FALSE;
        }
        bytesRead = ReadFile((FSFile *) arc->mUnk_34, arc->mUnk_88, arc->mUnk_00.mInfoSize);
        if (bytesRead != arc->mUnk_00.mInfoSize) {
            return FALSE;
        }
        arc->mUnk_80 = NNS_SndHeapAlloc(heap, arc->mUnk_00.mFatSize, func_020bdd10, arc, 0);
        if (arc->mUnk_80 == NULL) {
            return FALSE;
        }
        if (SeekFile((FSFile *) arc->mUnk_34, arc->mUnk_00.mFatOffset, 0) == 0) {
            return FALSE;
        }
        bytesRead = ReadFile((FSFile *) arc->mUnk_34, arc->mUnk_80, arc->mUnk_00.mFatSize);
        if (bytesRead != arc->mUnk_00.mFatSize) {
            return FALSE;
        }
        if (symbolLoadFlag != 0 && arc->mUnk_00.mSymbolDataSize != 0) {
            arc->mUnk_84 = NNS_SndHeapAlloc(heap, arc->mUnk_00.mSymbolDataSize, FatDisposeCallback, arc, 0);
            if (arc->mUnk_84 == NULL) {
                return FALSE;
            }
            if (SeekFile((FSFile *) arc->mUnk_34, arc->mUnk_00.mSymbolDataOffset, 0) == 0) {
                return FALSE;
            }
            bytesRead = ReadFile((FSFile *) arc->mUnk_34, arc->mUnk_84, arc->mUnk_00.mSymbolDataSize);
            if (bytesRead != arc->mUnk_00.mSymbolDataSize) {
                return FALSE;
            }
        }
    }
    return TRUE;
}
