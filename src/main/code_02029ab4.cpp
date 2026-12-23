#include "main/code_02095d48.h"
#include "main/code_02029ab4.h"
#include "main/code_0206fd84.h"
#include "code_020c5034.h"
#include "code_020c4fd4.h"
#include "main/code_020b6508.h"

#pragma thumb off

void func_02029be8(Obj *obj, void *data, u32 size) {
    if (obj->mUnk_20 != NULL && (obj->mUnk_28 & 0x40) == 0) {
        DC_FlushRange(data, size);
        func_020b6618(data_020f5008, 0x96, (s32) GX_LoadOBJ, (s32) data, obj->mUnk_20->mBlock->mUnk_00, size);
    }
}

void func_02029b74(Obj *obj, void *data, u32 size) {
    if (obj->mUnk_20 != NULL && (obj->mUnk_28 & 0x40) == 0) {
        DC_FlushRange(data, size);
        func_020b6618(data_020f5008, 0x96, (s32) GXS_LoadOBJ, (s32) data, obj->mUnk_20->mBlock->mUnk_00, size);
    }
}

void func_02029b14(Obj *obj, void *data, u32 size) {
    if (obj->mUnk_24 != NULL) {
        DC_FlushRange(data, size);
        func_020b6674(data_020f5008, 0x37, (s32) data, obj->mUnk_24->mUnk_04->mBlock->mUnk_00, size);
    }
}

void func_02029ab4(Obj *obj, void *data, u32 size) {
    if (obj->mUnk_24 != NULL) {
        DC_FlushRange(data, size);
        func_020b6674(data_020f5008, 0x68, (s32) data, obj->mUnk_24->mUnk_04->mBlock->mUnk_00, size);
    }
}
