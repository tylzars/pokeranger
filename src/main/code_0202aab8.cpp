#include "main/code_0202aab8.h"
#include "main/code_0201dba4.h"
#include "main/code_02095b14.h"
#include "main/code_02095d48.h"
#include "main/code_0202ac88.h"
#include "main/code_0209b2f0.h"

ObjMainMgr *gObjMainMgr;

#pragma thumb off

ObjMainMgr::ObjMainMgr(s32 vramSize) : ObjMgrBase(vramSize) {
    gObjMainMgr = this;
}

ObjSubMgr::ObjSubMgr(s32 vramSize) : ObjMgrBase(vramSize) {
    gObjSubMgr = this;
}
