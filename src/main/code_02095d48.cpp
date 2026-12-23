#include "main/code_02095d48.h"
#include "main/code_020b51f8.h"

ObjPlttVramMainMgr *data_020f473c;
ObjPlttVramSubMgr *data_020f4740;

#pragma thumb off

PaletteVramEntry *ClearPaletteVramEntry(PaletteVramEntry *entry) {
    if (entry->mIsExtended) {
        UnlinkExtPaletteVramEntry(entry->mMgr, entry);
    } else {
        UnlinkPaletteVramEntry(entry->mMgr, entry);
    }
    entry->mBlock = NULL;
    return entry;
}
#pragma thumb on

#pragma thumb off

PaletteVramRef *FreePaletteVramRef(PaletteVramRef *ref) {
    PaletteVramEntry *entry = ref->mEntry;
    if (entry != NULL) {
        if (entry->mRefCount != 0) {
            entry->mRefCount--;
        }
        if (entry->mRefCount == 0) {
            FreePaletteVramEntry(ref->mMgr, ref->mEntry);
        }
    }
    ref->mEntry = NULL;
    return ref;
}
#pragma thumb on

#pragma thumb off

ObjPlttVramMgrBase::ObjPlttVramMgrBase() {
    mVramHeap.mStart = 0;
    mVramHeap.mEnd = 0;
    mVramHeap.mHead = NULL;
    mVramHeap.mTail = NULL;
    mExtVramHeap.mStart = 0;
    mExtVramHeap.mEnd = 0;
    mExtVramHeap.mHead = NULL;
    mExtVramHeap.mTail = NULL;
    mNodeHeap.mStart = 0;
    mNodeHeap.mEnd = 0;
    mNodeHeap.mHead = NULL;
    mNodeHeap.mTail = NULL;
    if (mVramHeap.mHead != NULL) {
        NopBlockHeap(&mVramHeap);
    }
    mVramHeap.mStart = 0;
    mVramHeap.mEnd = 512;
    if (mExtVramHeap.mHead != NULL) {
        NopBlockHeap(&mExtVramHeap);
    }
    mExtVramHeap.mStart = 0;
    mExtVramHeap.mEnd = 0x2000;
    mFirstEntry = NULL;
    mFirstExtEntry = NULL;
    if (mNodeHeap.mHead != NULL) {
        NopBlockHeap(&mNodeHeap);
    }
    mNodeHeap.mStart = 0;
    mNodeHeap.mEnd = 128;
    HeapBlock *q = mNodes;
    for (s32 i = 0; i < 128; i++, q++) {
        AllocHeapBlockFromStart(&mNodeHeap, q, 1, 1);
    }
    PaletteVramEntry *p = mEntries;
    for (s32 i = 0; i < 128; i++, p++) {
        if (p != NULL) {
            p->mBlock = NULL;
            p->mRefCount = 0;
            p->mMgr = this;
        }
    }
    PaletteVramRef *r = mRefs;
    for (s32 i = 0; i < 128; i++, r++) {
        if (r != NULL) {
            r->mMgr = this;
            r->mEntry = NULL;
        }
    }
}
#pragma thumb on

#pragma thumb off

PaletteVramEntry *FindFreePaletteVramEntry(ObjPlttVramMgrBase *mgr) {
    s32 i;
    PaletteVramEntry *entry = mgr->mEntries;
    for (i = 0; i < 128; entry++, i++) {
        if (entry->mBlock == NULL) {
            return entry;
        }
    }
    return NULL;
}

PaletteVramRef *FindFreePaletteVramRef(ObjPlttVramMgrBase *mgr) {
    s32 i;
    PaletteVramRef *ref = mgr->mRefs;
    for (i = 0; i < 128; ref++, i++) {
        if (ref->mEntry == 0) {
            return ref;
        }
    }
    return NULL;
}
#pragma thumb on

#pragma thumb off

PaletteVramRef *AllocPaletteVram(ObjPlttVramMgrBase *mgr, signed char *data, s32 colorCount, u32 size) {
    PaletteVramEntry *entry;
    s32 isExt = 0;
    HeapBlock *node;
    HeapBlock *block;
    signed char *other;
    signed char *wanted;
    u32 i;
    if (colorCount == 0x100) {
        if (mgr->HasExtPaletteBank() != 0) {
            isExt = 1;
        }
    }
    entry = NULL;
    if (data != NULL) {
        entry = (isExt != 0) ? (mgr->mFirstExtEntry) : (mgr->mFirstEntry);
        for (; entry != NULL; entry = entry->mNext) {
            other = entry->mData;
            if (other == data) {
                break;
            }
            if (other != NULL && entry->mSize == size) {
                wanted = data;
                for (i = 0; i < size; i++) {
                    if (*(other++) != *(wanted++)) {
                        break;
                    }
                }

                if (i == size) {
                    break;
                }
            }
        }
    }
    if (entry == NULL) {
        entry = FindFreePaletteVramEntry(mgr);
        if (entry == NULL) {
            return NULL;
        }
        node = mgr->mNodeHeap.mHead;
        if (node == NULL) {
            return NULL;
        }
        RemoveHeapBlock(node);
        if (isExt != 0) {
            block = AllocHeapBlockFromStart(&mgr->mExtVramHeap, node, size, colorCount * 2);
            if (block == NULL) {
                AllocHeapBlockFromStart(&mgr->mNodeHeap, node, 1, 1);
                return NULL;
            }
            LinkExtPaletteVramEntry(mgr, entry);
        } else {
            block = AllocHeapBlockFromStart(&mgr->mVramHeap, node, size, colorCount * 2);
            if (block == NULL) {
                AllocHeapBlockFromStart(&mgr->mNodeHeap, node, 1, 1);
                return NULL;
            }
            LinkPaletteVramEntry(mgr, entry);
        }
        entry->mIsExtended = isExt;
        entry->mBlock = block;
        entry->mColorCount = colorCount;
        entry->mData = data;
        entry->mSize = size;
    }
    if (entry->mRefCount < 0xffffffff) {
        entry->mRefCount = entry->mRefCount + 1;
    }
    {
        PaletteVramRef *ref = FindFreePaletteVramRef(mgr);
        ref->mEntry = entry;
        return ref;
    }
}

void FreePaletteVramEntry(ObjPlttVramMgrBase *mgr, PaletteVramEntry *entry) {
    if (entry->mBlock != NULL) {
        RemoveHeapBlock(entry->mBlock);
        AllocHeapBlockFromStart(&mgr->mNodeHeap, entry->mBlock, 1, 1);
    }
    ClearPaletteVramEntry(entry);
}
#pragma thumb on

#pragma thumb off

void LinkPaletteVramEntry(ObjPlttVramMgrBase *mgr, PaletteVramEntry *entry) {
    entry->mNext = mgr->mFirstEntry;
    entry->mPrev = NULL;
    if (entry->mNext != NULL) {
        entry->mNext->mPrev = entry;
    }
    mgr->mFirstEntry = entry;
}

void UnlinkPaletteVramEntry(ObjPlttVramMgrBase *mgr, PaletteVramEntry *entry) {
    if (entry->mNext != NULL) {
        entry->mNext->mPrev = entry->mPrev;
    }
    if (entry->mPrev != NULL) {
        entry->mPrev->mNext = entry->mNext;
    }
    if (mgr->mFirstEntry == entry) {
        mgr->mFirstEntry = entry->mNext;
    }
}

void LinkExtPaletteVramEntry(ObjPlttVramMgrBase *mgr, PaletteVramEntry *entry) {
    entry->mNext = mgr->mFirstExtEntry;
    entry->mPrev = NULL;
    if (entry->mNext != NULL) {
        entry->mNext->mPrev = entry;
    }
    mgr->mFirstExtEntry = entry;
}

void UnlinkExtPaletteVramEntry(ObjPlttVramMgrBase *mgr, PaletteVramEntry *entry) {
    if (entry->mNext != NULL) {
        entry->mNext->mPrev = entry->mPrev;
    }
    if (entry->mPrev != NULL) {
        entry->mPrev->mNext = entry->mNext;
    }
    if (mgr->mFirstExtEntry == entry) {
        mgr->mFirstExtEntry = entry->mNext;
    }
}
#pragma thumb on
