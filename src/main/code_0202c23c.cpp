#include "main/code_0202c23c.h"

#pragma thumb off

// non-matching: size: the load of [r4, #8] at +0x44 uses r0, not r1, and r1 holds it as second argument of the call at
// +0x54; the call at +0x80 has no mov r0, r4 before it; 4 bytes smaller
Unk0202c330::~Unk0202c330() {
    *(const void **) this = data_020e64c4;
    if ((mUnk_14 & 0x200) == 0 && mUnk_10 != 0) {
        func_020b20b0((void *) mUnk_10);
    }
    if (mUnk_0c != 0) {
        func_0201cf54((Unk0201cf54 *) data_020f18c0, (Unk020b5214B **) mUnk_0c);
    }
    if (mUnk_08 != 0) {
        func_0201c970(data_020f18bc);
    }
    if (mUnk_20 != 0) {
        mUnk_20->mUnk_24 = mUnk_24;
    }
    if (mUnk_24 != 0) {
        mUnk_24->mUnk_20 = mUnk_20;
    } else {
        *func_0202c35c() = mUnk_20;
    }
}
