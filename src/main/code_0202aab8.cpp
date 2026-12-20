#include "main/code_0202aab8.h"
#include "main/code_0201dba4.h"
#include "main/code_02095c48.h"
#include "main/code_02096064.h"
#include "main/code_0202ac88.h"
#include "main/code_020a2fb4.h"

#pragma thumb off

// non-matching: regs: the stores at +0, +4 and +0x408..+0x414 take their value from r1, not r2
void *func_0202ab60(void *a, s32 b) {
    UnkStruct_0201ee88 *t = (UnkStruct_0201ee88 *) a;
    *(void **) t = data_020e6108;
    t->mUnk_0004 = -1;
    t->mUnk_0408 = 0;
    t->mUnk_040c = 0;
    t->mUnk_0410 = 0;
    t->mUnk_0414 = 0;
    func_02095c48((Unk02095b54 *) &t->mUnk_0418, b);
    func_0202ac88(&t->mUnk_3c38);
    *(void **) t = data_020e60d4;
    s32 *p = &t->mUnk_3c3c;
    func_02096064((Unk02096064 *) p);
    t->mUnk_3c3c = (s32) data_020e6164;
    data_020f473c = p;
    data_020f197c = (Unk020f1984 *) t;
    return t;
}

// non-matching: regs: the stores at +0, +4 and +0x408..+0x414 take their value from r1, not r2
void *func_0202aab8(void *a, s32 b) {
    UnkStruct_0201ee4c *t = (UnkStruct_0201ee4c *) a;
    *(void **) t = data_020e6108;
    t->mUnk_0004 = -1;
    t->mUnk_0408 = 0;
    t->mUnk_040c = 0;
    t->mUnk_0410 = 0;
    t->mUnk_0414 = 0;
    func_02095c48((Unk02095b54 *) &t->mUnk_0418, b);
    func_0202ac88(&t->mUnk_3c38);
    *(void **) t = data_020e60a4;
    s32 *p = &t->mUnk_3c3c;
    func_02096064((Unk02096064 *) p);
    t->mUnk_3c3c = (s32) data_020e6138;
    data_020f4740 = p;
    data_020f1984 = (Unk020f1984 *) t;
    return t;
}
