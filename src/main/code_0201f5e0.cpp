#include "main/code_0201f5e0.h"
#include "main/code_0201dba4.h"

#pragma thumb on

inline ObjMgrBase::~ObjMgrBase() {}

ModeSoundLoad::~ModeSoundLoad() {}

ObjSubMgr::~ObjSubMgr() {
    data_020f1984 = NULL;
    mUnk_3c3c = (s32) data_020e6138;
    data_020f4740 = 0;
    mUnk_3c3c = (s32) data_020e6194;
}
