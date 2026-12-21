#include "main/code_0202aab8.h"
#include "main/code_0201dba4.h"
#include "main/code_02095c48.h"
#include "main/code_02096064.h"
#include "main/code_0202ac88.h"
#include "main/code_020a2fb4.h"

#pragma thumb off

ObjMainMgr::ObjMainMgr(s32 b) : ObjMgrBase(b) {
    s32 *p = &mUnk_3c3c;
    func_02096064((Unk02096064 *) p);
    mUnk_3c3c = (s32) data_020e6164;
    data_020f473c = p;
    data_020f197c = (Unk020f1984 *) this;
}

ObjSubMgr::ObjSubMgr(s32 b) : ObjMgrBase(b) {
    s32 *p = &mUnk_3c3c;
    func_02096064((Unk02096064 *) p);
    mUnk_3c3c = (s32) data_020e6138;
    data_020f4740 = p;
    data_020f1984 = (Unk020f1984 *) this;
}
