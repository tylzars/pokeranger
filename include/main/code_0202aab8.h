#pragma once

#include "types.h"
#include "main/code_02090c28.h"
#include "main/code_02029640.h"
#include "main/code_02095b14.h"
#include "main/code_02095d48.h"
#include "main/code_0202ac88.h"
#include "main/code_020b6508.h"
#include "code_020c22f0.h"
#include "registers.h"

class ObjPlttVramSubMgr;
class ObjPlttVramMainMgr;
class ObjMainMgr;
class ObjSubMgr;

extern ObjMainMgr *gObjMainMgr;

class ObjPlttVramMainMgr : public ObjPlttVramMgrBase {
public:
    ObjPlttVramMainMgr() {
        data_020f473c = this;
    }
    ~ObjPlttVramMainMgr() {
        data_020f473c = NULL;
    }
    virtual s32 HasExtPaletteBank() {
        return GetObjExtPlttBank() != 0;
    }
};

class ObjPlttVramSubMgr : public ObjPlttVramMgrBase {
public:
    ObjPlttVramSubMgr() {
        data_020f4740 = this;
    }
    ~ObjPlttVramSubMgr() {
        data_020f4740 = NULL;
    }
    virtual s32 HasExtPaletteBank() {
        return GetSubObjExtPlttBank() != 0;
    }
};

class ObjMgrBase {
public:
    ObjMgrBase(s32 b) {
        mUnk_0004 = -1;
        mUnk_0408 = 0;
        mUnk_040c = 0;
        mUnk_0410 = 0;
        mUnk_0414 = 0;
        InitObjCharsVramMgr(&mUnk_0418, b);
        ClearBitMask(&mUnk_3c38);
    }
    virtual ~ObjMgrBase() {}
    virtual void func_v2(s32 a, s32 b) = 0;
    virtual void func_v3(s32 a, s32 b) = 0;

    /* 0004 */ u32 mUnk_0004;
    /* 0008 */ ObjMatrix mUnk_0008[32];
    /* 0408 */ Obj *mUnk_0408;
    /* 040c */ Obj *mUnk_040c;
    /* 0410 */ Obj *mUnk_0410;
    /* 0414 */ Obj *mUnk_0414;
    /* 0418 */ ObjCharsVramMgr mUnk_0418;
    /* 3c38 */ u32 mUnk_3c38;
};

class ObjMainMgr : public ObjMgrBase {
public:
    ObjMainMgr(s32 b);
    virtual ~ObjMainMgr() {
        gObjMainMgr = NULL;
    }
    virtual void func_v2(s32 a, s32 b) {
        ((u8 *) &reg_G2_MOSAIC)[1] = a | (b << 4);
    }
    virtual void func_v3(s32 a, s32 b) {
        QueueCallThreeArgs(gCallQueue, 53, a, 0, b);
    }

    /* 3c3c */ ObjPlttVramMainMgr mUnk_3c3c;
};

class ObjSubMgr : public ObjMgrBase {
public:
    ObjSubMgr(s32 b);
    virtual ~ObjSubMgr() {
        gObjSubMgr = NULL;
    }
    virtual void func_v2(s32 a, s32 b) {
        ((u8 *) &reg_G2S_DB_MOSAIC)[1] = a | (b << 4);
    }
    virtual void func_v3(s32 a, s32 b) {
        QueueCallThreeArgs(gCallQueue, 102, a, 0, b);
    }

    /* 3c3c */ ObjPlttVramSubMgr mUnk_3c3c;
};
