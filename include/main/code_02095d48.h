#pragma once

#include "types.h"
#include "main/code_020b51f8.h"

class ObjPlttVramMainMgr;
class ObjPlttVramSubMgr;

extern ObjPlttVramMainMgr *gObjPlttVramMainMgr;
extern ObjPlttVramSubMgr *gObjPlttVramSubMgr;

class ObjPlttVramMgrBase;

// blocks, entries and records of one palette VRAM manager
#define PLTT_VRAM_ENTRY_COUNT 128
#define PLTT_VRAM_SIZE 512
#define EXT_PLTT_VRAM_SIZE 0x2000
typedef struct PaletteVramEntry {
    /* 00 */ HeapBlock *mBlock;
    /* 04 */ u8 mIsExtended;
    // 256 is stored as 0
    /* 05 */ u8 mColorCount;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ s32 mSize;
    /* 0c */ u32 mRefCount;
    /* 10 */ signed char *mData;
    /* 14 */ ObjPlttVramMgrBase *mMgr;
    /* 18 */ struct PaletteVramEntry *mPrev;
    /* 1c */ struct PaletteVramEntry *mNext;
} PaletteVramEntry;

void UnlinkExtPaletteVramEntry(ObjPlttVramMgrBase *mgr, PaletteVramEntry *entry);
void LinkExtPaletteVramEntry(ObjPlttVramMgrBase *mgr, PaletteVramEntry *entry);
void UnlinkPaletteVramEntry(ObjPlttVramMgrBase *mgr, PaletteVramEntry *entry);
void LinkPaletteVramEntry(ObjPlttVramMgrBase *mgr, PaletteVramEntry *entry);

struct PaletteVramRef {
    /* 0x00 */ ObjPlttVramMgrBase *mMgr;
    /* 0x04 */ PaletteVramEntry *mEntry;
};

PaletteVramRef *FindFreePaletteVramRef(ObjPlttVramMgrBase *mgr);
PaletteVramEntry *FindFreePaletteVramEntry(ObjPlttVramMgrBase *mgr);

void FreePaletteVramEntry(ObjPlttVramMgrBase *mgr, PaletteVramEntry *entry);
PaletteVramRef *AllocPaletteVram(ObjPlttVramMgrBase *mgr, signed char *data, s32 colorCount, u32 size);

class ObjPlttVramMgrBase {
public:
    ObjPlttVramMgrBase();
    ~ObjPlttVramMgrBase() {}
    virtual BOOL HasExtPaletteBank() = 0;

    /* 0004 */ PaletteVramEntry *mFirstEntry;
    /* 0008 */ PaletteVramEntry *mFirstExtEntry;
    /* 000c */ BlockHeap mVramHeap;
    /* 001c */ BlockHeap mExtVramHeap;
    /* 002c */ BlockHeap mNodeHeap;
    /* 003c */ HeapBlock mNodes[PLTT_VRAM_ENTRY_COUNT];
    /* 0a3c */ PaletteVramEntry mEntries[PLTT_VRAM_ENTRY_COUNT];
    /* 1a3c */ PaletteVramRef mRefs[PLTT_VRAM_ENTRY_COUNT];
};

PaletteVramRef *FreePaletteVramRef(PaletteVramRef *ref);

PaletteVramEntry *ClearPaletteVramEntry(PaletteVramEntry *entry);
