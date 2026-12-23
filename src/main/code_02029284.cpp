#include "main/code_02029284.h"
#include "main/code_02001afc.h"
#include "main/code_0202ac08.h"
#include "main/code_02064440.h"
#include "main/code_02064420.h"
#include "main/code_0206445c.h"
#include "main/code_02064494.h"
#include "main/code_020646b4.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_02096248.h"
#include "main/code_0201dba4.h"

#pragma thumb off

static inline BOOL CanReuseDataFile(CachedDataFile *file) {
    if (file != NULL) {
        if ((file->mFlags & DATA_FILE_RELOAD_IN_PLACE) != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

ObjEntry *TakeObjOamEntry(Obj *obj) {
    return TakeOamEntry(GetObjMgr(obj));
}

ObjBase::ObjBase(u16 flags, u32 size) : Obj(flags) {
    mDataFile = NULL;
    if (size != 0) {
        CachedDataFileRef *file = (CachedDataFileRef *) ::operator new(4);
        if (file != NULL) {
            file = CreateEmptyDataFileRef(file, size, DATA_FILE_RELOAD_IN_PLACE);
        }
        mDataFile = file;
    }
}

ObjBase::~ObjBase() {
    CachedDataFileRef *dataFileRef = mDataFile;
    if (dataFileRef != NULL) {
        if (dataFileRef != NULL) {
            ReleaseDataFileRef(dataFileRef);
            ::operator delete(dataFileRef);
        }
    }
}

void ObjBase::LoadDataFile(const char *path) {
    CachedDataFileRef *file = mDataFile;
    if (file != NULL) {
        CachedDataFile *opened = file->mFile;
        GetDataFileCache();
        if (CanReuseDataFile(opened)) {
            CachedDataFile *current = mDataFile->mFile;
            GetDataFileCache();
            if (current != NULL) {
                ReloadDataFile(current, path);
            }
            return;
        }
        CachedDataFileRef *stale = mDataFile;
        if (stale != NULL) {
            ReleaseDataFileRef(stale);
            ::operator delete(stale);
        }
    }
    CachedDataFileRef *created = (CachedDataFileRef *) ::operator new(4);
    if (created != NULL) {
        created = LoadDataFileRef(created, path);
    }
    mDataFile = created;
}

u8 *ObjBase::FindDesc(const char *name) {
    return FindDataFileRefEntry(mDataFile, name);
}

void UpdateAllObjs(ObjMgrBase *mgr) {
    Obj *obj = mgr->mObjHead;
    while (obj != NULL) {
        obj->UpdateObj();
        obj = obj->mNext;
    }
}

void AnimateAllObjs(ObjMgrBase *mgr) {
    Obj *obj = mgr->mObjHead;
    while (obj != NULL) {
        obj->AnimateObj();
        obj = obj->mNext;
    }
}

// Draws every listed sprite, pushes the unused entries off screen and loads the table.
void DrawAllObjs(ObjMgrBase *mgr) {
    Obj *obj = mgr->mObjHead;
    u32 prevCount = mgr->mEntryCount;
    mgr->mEntryCount = 0;
    while (obj != NULL) {
        obj->DrawObj();
        obj = obj->mNext;
    }
    u32 i = mgr->mEntryCount;
    if (prevCount != i) {
        for (; i < 128; i++) {
            mgr->mOamBuffer[0].mEntries[i].mY = 0xc0;
        }
    }
    DC_FlushRange(&mgr->mOamBuffer, 0x400);
    mgr->QueueOamLoad((s32) mgr->mOamBuffer, 0x400);
}

ObjEntry *TakeOamEntry(ObjMgrBase *mgr) {
    ObjEntry *entry = &mgr->mOamBuffer[0].mEntries[mgr->mEntryCount];
    mgr->mEntryCount = mgr->mEntryCount + 1;
    return entry;
}
