#include "main/code_0202c370.h"
#include "main/code_0202ad04.h"
#include "main/code_02003260.h"

#pragma thumb off

void *DeleteBgMgr(void *mgr) {
    *(const void **) mgr = gBgMgrVtable;
    data_020f3988 = NULL;
    *(const void **) mgr = gBgMgrBaseVtable;
    ::operator delete(mgr);
    return mgr;
}

void DestructBgMgr(void *mgr) {
    *(const void **) mgr = gBgMgrVtable;
    data_020f3988 = NULL;
    *(const void **) mgr = gBgMgrBaseVtable;
}

void *DeleteBgMgrBase(void *mgr) {
    *(const void **) mgr = gBgMgrBaseVtable;
    ::operator delete(mgr);
    return mgr;
}

void DestructBgMgrBase(void *mgr) {
    *(const void **) mgr = gBgMgrBaseVtable;
}
