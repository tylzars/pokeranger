#include "main/code_0202c370.h"
#include "main/code_0202ad04.h"
#include "main/code_02003260.h"

#pragma thumb off

void *DeleteBgMgr(BgMgr *mgr) {
    *(const void **) mgr = gBgMgrVtable;
    gBgMgr = NULL;
    *(const void **) mgr = gBgMgrBaseVtable;
    ::operator delete(mgr);
    return mgr;
}

void DestructBgMgr(BgMgr *mgr) {
    *(const void **) mgr = gBgMgrVtable;
    gBgMgr = NULL;
    *(const void **) mgr = gBgMgrBaseVtable;
}

void *DeleteBgMgrBase(BgMgrBase *mgr) {
    *(const void **) mgr = gBgMgrBaseVtable;
    ::operator delete(mgr);
    return mgr;
}

void DestructBgMgrBase(BgMgrBase *mgr) {
    *(const void **) mgr = gBgMgrBaseVtable;
}
