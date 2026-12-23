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
        if ((file->mFlags & 1) != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

Unk020f1984B *func_020295e4(Obj *obj) {
    return TakeOamEntry(func_0202ac08(obj));
}

ObjBase::ObjBase(u16 flags, const void *path) : Obj(flags) {
    mDataFile = NULL;
    if (path != NULL) {
        CachedDataFileRef *file = (CachedDataFileRef *) ::operator new(4);
        if (file != NULL) {
            file = CreateEmptyDataFileRef(file, path, 1);
        }
        mDataFile = file;
    }
}

ObjBase::~ObjBase() {
    CachedDataFileRef *p = mDataFile;
    if (p != NULL) {
        if (p != NULL) {
            ReleaseDataFileRef(p);
            ::operator delete(p);
        }
    }
}

void ObjBase::func_02029390(const char *path) {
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

u8 *ObjBase::func_02029380(u8 *name) {
    return FindDataFileRefEntry((Unk02064420 *) mDataFile, (const char *) name);
}

void func_02029354(ObjMgrBase *mgr) {
    Obj *obj = mgr->mUnk_0408;
    while (obj != NULL) {
        obj->vfunc_08();
        obj = obj->mNext;
    }
}

void func_02029328(ObjMgrBase *mgr) {
    Obj *obj = mgr->mUnk_0408;
    while (obj != NULL) {
        obj->vfunc_0c();
        obj = obj->mNext;
    }
}

// Draws every listed sprite, pushes the unused entries off screen and loads the table.
void func_020292a0(ObjMgrBase *mgr) {
    Obj *obj = mgr->mUnk_0408;
    u32 prevCount = mgr->mUnk_0004;
    mgr->mUnk_0004 = 0;
    while (obj != NULL) {
        obj->vfunc_10();
        obj = obj->mNext;
    }
    u32 i = mgr->mUnk_0004;
    if (prevCount != i) {
        for (; i < 128; i++) {
            mgr->mUnk_0008[0].mUnk_00[i].mUnk_00 = 0xc0;
        }
    }
    DC_FlushRange(&mgr->mUnk_0008, 0x400);
    mgr->func_v3((s32) mgr->mUnk_0008, 0x400);
}

Unk020f1984B *TakeOamEntry(ObjMgrBase *mgr) {
    Unk020f1984B *entry = &mgr->mUnk_0008[0].mUnk_00[mgr->mUnk_0004];
    mgr->mUnk_0004 = mgr->mUnk_0004 + 1;
    return entry;
}
