#include "main/code_020646b4.h"
#include "main/code_02001afc.h"
#include "main/code_0206fd84.h"
#include "main/code_020b20e8.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 IsCachedFileOpen(FSFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

Unk0206450c *InitLoadedDataFile(Unk0206450c *node, const char *path) {
    FSFile file;
    node->mUnk_00 = NULL;
    node->mUnk_04 = NULL;
    func_020b5124(&node->mUnk_08);
    node->mUnk_44 = NULL;
    node->mUnk_48 = path;
    node->mUnk_4c = 0;
    node->mUnk_50 = 1;
    node->mUnk_52 = 0;
    func_020cbe2c(&file);
    if (func_020b45b8(&file, path) != 0) {
        node->mUnk_44 = func_020b20e8(((func_020b4554(&file) >> 2) + 1) << 2);
        node->mUnk_4c = ((func_020b4554(&file) >> 2) + 1) << 2;
        func_020b44a0(&file, node->mUnk_44, 0);
        DC_FlushRange(node->mUnk_44, func_020b4554(&file));
        func_020b5148(&node->mUnk_08, node->mUnk_44, func_020b4554(&file));
    }
    if (IsCachedFileOpen(&file)) {
        FS_CloseFile(&file);
    }
    return node;
}

Unk0206450c *InitEmptyDataFile(Unk0206450c *node, u32 size, s32 flags) {
    u32 words;
    node->mUnk_00 = NULL;
    node->mUnk_04 = NULL;
    func_020b5124(&node->mUnk_08);
    node->mUnk_44 = NULL;
    node->mUnk_48 = NULL;
    node->mUnk_4c = 0;
    node->mUnk_50 = 1;
    node->mUnk_52 = flags;
    words = (size >> 2) + 1;
    node->mUnk_44 = func_020b20e8(words * 4);
    node->mUnk_4c = words << 2;
    return node;
}

void func_020646b4(Unk0206450c *node, const void *path) {
    FSFile file;
    if (node->mUnk_44 != NULL) {
        func_020cbe2c(&file);
        if (func_020b45b8(&file, (const char *) path) != 0) {
            func_020b44a0(&file, node->mUnk_44, 0);
            DC_FlushRange(node->mUnk_44, func_020b4554(&file));
            func_020b5148(&node->mUnk_08, node->mUnk_44, func_020b4554(&file));
            node->mUnk_48 = (const char *) path;
            if (IsCachedFileOpen(&file)) {
                FS_CloseFile(&file);
            }
        } else if (IsCachedFileOpen(&file)) {
            FS_CloseFile(&file);
        }
    }
}

#pragma thumb off
