#include "main/code_0202aab8.h"
#include "main/code_0201dba4.h"
#include "main/code_02095b14.h"
#include "main/code_02095d48.h"
#include "main/code_0202ac88.h"
#include "main/code_020a2fb4.h"

ObjMainMgr *data_020f197c;

#pragma thumb off

ObjMainMgr::ObjMainMgr(s32 b) : ObjMgrBase(b) {
    data_020f197c = this;
}

ObjSubMgr::ObjSubMgr(s32 b) : ObjMgrBase(b) {
    data_020f1984 = this;
}
