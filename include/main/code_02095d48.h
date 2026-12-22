#pragma once

#include "types.h"
#include "main/code_020b51f8.h"

struct Unk02095d48;

typedef struct PaletteVramEntry {
    /* 00 */ Unk020b5214B *mBlock;
    /* 04 */ u8 mIsExtended;
// 256 is stored as 0
    /* 05 */ u8 mColorCount;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ s32 mSize;
    /* 0c */ u32 mRefCount;
    /* 10 */ signed char *mData;
    /* 14 */ struct Unk02095d48 *mMgr;
    /* 18 */ struct PaletteVramEntry *mPrev;
    /* 1c */ struct PaletteVramEntry *mNext;
} PaletteVramEntry;

typedef struct Unk02095d48 {
    /* 00 */ u8 pad_00[4];
    /* 04 */ PaletteVramEntry *mUnk_04;
    /* 08 */ PaletteVramEntry *mUnk_08;
} Unk02095d48;

void UnlinkExtPaletteVramEntry(Unk02095d48 *mgr, PaletteVramEntry *entry);
void LinkExtPaletteVramEntry(Unk02095d48 *mgr, PaletteVramEntry *entry);
void UnlinkPaletteVramEntry(Unk02095d48 *mgr, PaletteVramEntry *entry);
void LinkPaletteVramEntry(Unk02095d48 *mgr, PaletteVramEntry *entry);

typedef struct Unk02095ff4B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
} Unk02095ff4B;

typedef struct Unk02095ff4C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0x1c];
} Unk02095ff4C;

typedef struct Unk02095ff4 {
    /* 0000 */ u8 pad_0000[0xa3c];
    /* 0a3c */ Unk02095ff4C mUnk_0a3c[128];
    /* 1a3c */ Unk02095ff4B mUnk_1a3c[128];
} Unk02095ff4;

Unk02095ff4B *FindFreePaletteVramRef(Unk02095ff4 *mgr);
Unk02095ff4C *FindFreePaletteVramEntry(Unk02095ff4 *mgr);

class Unk02095df8 {
public:
    virtual s32 func_v0();

    /* 0x04 */ PaletteVramEntry *mUnk_04;
    /* 0x08 */ PaletteVramEntry *mUnk_08;
    /* 0x0c */ BlockHeap mUnk_0c;
    /* 0x1c */ BlockHeap mUnk_1c;
    /* 0x2c */ BlockHeap mUnk_2c;
};

void FreePaletteVramEntry(Unk02095df8 *mgr, PaletteVramEntry *entry);
Unk02095ff4B *func_02095e3c(Unk02095df8 *mgr, signed char *data, s32 colorCount, u32 size);

class ObjPlttVramMgrBase;

struct Unk02096064B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 pad_04[8];
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u8 pad_10[4];
    /* 14 */ ObjPlttVramMgrBase *mUnk_14;
    /* 18 */ u8 pad_18[8];
};

struct Unk02096064C {
    /* 00 */ ObjPlttVramMgrBase *mUnk_00;
    /* 04 */ u32 mUnk_04;
};

class ObjPlttVramMgrBase {
public:
    ObjPlttVramMgrBase();
    ~ObjPlttVramMgrBase() {}
    virtual s32 func_v0() = 0;

    /* 0004 */ s32 mFirstEntry;
    /* 0008 */ s32 mFirstExtEntry;
    /* 000c */ BlockHeap mVramHeap;
    /* 001c */ BlockHeap mExtVramHeap;
    /* 002c */ BlockHeap mNodeHeap;
    /* 003c */ Unk020b5214B mNodes[128];
    /* 0a3c */ Unk02096064B mEntries[128];
    /* 1a3c */ Unk02096064C mRefs[128];
};

struct Unk020961bc {
    /* 0x00 */ Unk02095df8 *mUnk_00;
    /* 0x04 */ PaletteVramEntry *mUnk_04;
};

Unk020961bc *func_020961bc(Unk020961bc *ref);

PaletteVramEntry *ClearPaletteVramEntry(PaletteVramEntry *entry);
