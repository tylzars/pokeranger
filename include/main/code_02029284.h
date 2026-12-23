#pragma once

#include "types.h"
#include "main/code_020295fc.h"

struct CachedDataFileRef;
class ObjMgrBase;

typedef struct ObjEntry {
    union {
        /* 0x0 */ u8 mY;
        /* 0x0 */ u32 mUnk_00_w;
        struct {
            /* 0x0 */ u16 mAttr0;
            /* 0x2 */ u16 mAttr1;
        };
    };
    /* 0x4 */ u16 mAttr2;
    /* 0x6 */ s16 mMatrixElement;
} ObjEntry;

ObjEntry *TakeOamEntry(ObjMgrBase *mgr);
void DrawAllObjs(ObjMgrBase *mgr);
void AnimateAllObjs(ObjMgrBase *mgr);
void UpdateAllObjs(ObjMgrBase *mgr);
ObjEntry *TakeObjOamEntry(Obj *obj);

class ObjBase : public Obj {
public:
    ObjBase(u16 a, const void *b);
    virtual ~ObjBase();
    u8 *FindDesc(const char *a);
    void LoadDataFile(const char *a);

    /* 4c */ CachedDataFileRef *mDataFile;
};
