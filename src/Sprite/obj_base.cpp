#include "Sprite/obj_base.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Sprite/obj_mgr_bits.h"
#include "File/cached_data_file_ref_release.h"
#include "File/data_file_cache.h"
#include "File/cached_data_file_ref_ctor.h"
#include "File/data_file_cache_instance.h"
#include "File/cached_data_file.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "Message/text_printer.h"
#include "Mode/mode_mgr_classes.h"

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
        mDataFile = new CachedDataFileRef(size, DATA_FILE_RELOAD_IN_PLACE);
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
    mDataFile = new CachedDataFileRef(path);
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
    mgr->QueueOamLoad(mgr->mOamBuffer, 0x400);
}

ObjEntry *TakeOamEntry(ObjMgrBase *mgr) {
    ObjEntry *entry = &mgr->mOamBuffer[0].mEntries[mgr->mEntryCount];
    mgr->mEntryCount = mgr->mEntryCount + 1;
    return entry;
}
