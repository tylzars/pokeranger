#pragma once

#include "types.h"

struct Obj;
class ObjMgrBase;

ObjMgrBase *GetObjMgr(Obj *obj);
void FreeBit(u32 *usedMask, s32 bit);
s32 AllocBit(u32 *usedMask);

class ObjSubMgr;

extern u32 gStagingWordCount;
extern ObjSubMgr *gObjSubMgr;
extern u32 gStagingWords[0x800];

void ClearBitMask(u32 *usedMask);
u32 *TakeStagingWords(u32 count);

#include "Yakumono/yakumono_csv.h"
#include "Sprite/obj_matrix.h"
#include "Graphics/obj_chars_vram_mgr.h"
#include "Graphics/obj_palette_vram_mgr.h"
#include "Graphics/call_queue.h"
#include "vram_bank_assign_reset_and_disable.h"
#include "registers.h"

class ObjPlttVramSubMgr;
class ObjPlttVramMainMgr;
class ObjMainMgr;
class ObjSubMgr;

extern ObjMainMgr *gObjMainMgr;

class ObjPlttVramMainMgr : public ObjPlttVramMgrBase {
public:
    ObjPlttVramMainMgr() {
        gObjPlttVramMainMgr = this;
    }
    ~ObjPlttVramMainMgr() {
        gObjPlttVramMainMgr = NULL;
    }
    virtual BOOL HasExtPaletteBank() {
        return GetObjExtPlttBank() != 0;
    }
};

class ObjPlttVramSubMgr : public ObjPlttVramMgrBase {
public:
    ObjPlttVramSubMgr() {
        gObjPlttVramSubMgr = this;
    }
    ~ObjPlttVramSubMgr() {
        gObjPlttVramSubMgr = NULL;
    }
    virtual BOOL HasExtPaletteBank() {
        return GetSubObjExtPlttBank() != 0;
    }
};

class ObjMgrBase {
public:
    ObjMgrBase(s32 vramSize)
        : mEntryCount(-1), mObjHead(0), mParkedObjHead(0), mObjTail(0), mParkedObjTail(0), mCharsVramMgr(vramSize) {
        ClearBitMask(&mUsedMatrixMask);
    }
    virtual ~ObjMgrBase() {}
    virtual void SetMosaic(s32 lowNibble, s32 highNibble) = 0;
    virtual void QueueOamLoad(const ObjMatrix *oamBuffer, s32 size) = 0;

    /* 0004 */ u32 mEntryCount;
    /* 0008 */ ObjMatrix mOamBuffer[32];
    /* 0408 */ Obj *mObjHead;
    /* 040c */ Obj *mParkedObjHead;
    /* 0410 */ Obj *mObjTail;
    /* 0414 */ Obj *mParkedObjTail;
    /* 0418 */ ObjCharsVramMgr mCharsVramMgr;
    /* 3c38 */ u32 mUsedMatrixMask;
};

class ObjMainMgr : public ObjMgrBase {
public:
    ObjMainMgr(s32 vramSize);
    virtual ~ObjMainMgr() {
        gObjMainMgr = NULL;
    }
    virtual void SetMosaic(s32 lowNibble, s32 highNibble) {
        ((u8 *) &reg_G2_MOSAIC)[1] = lowNibble | (highNibble << 4);
    }
    virtual void QueueOamLoad(const ObjMatrix *oamBuffer, s32 size) {
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_OAM, oamBuffer, 0, size);
    }

    /* 3c3c */ ObjPlttVramMainMgr mPlttVramMgr;
};

class ObjSubMgr : public ObjMgrBase {
public:
    ObjSubMgr(s32 vramSize);
    virtual ~ObjSubMgr() {
        gObjSubMgr = NULL;
    }
    virtual void SetMosaic(s32 lowNibble, s32 highNibble) {
        ((u8 *) &reg_G2S_DB_MOSAIC)[1] = lowNibble | (highNibble << 4);
    }
    virtual void QueueOamLoad(const ObjMatrix *oamBuffer, s32 size) {
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_OAM, oamBuffer, 0, size);
    }

    /* 3c3c */ ObjPlttVramSubMgr mPlttVramMgr;
};

void ReadObjMatrix(ObjMatrix *matrix, s32 *values);
