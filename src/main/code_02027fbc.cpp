#include "main/code_02027fbc.h"
#include "main/code_02007048.h"
#include "main/code_0200568c.h"
#include "main/code_020b62ac.h"

#pragma thumb off

inline Billboard::~Billboard() {
    DestructTextureVram(&mUnk_8c);
    DestructTextureVram(&mUnk_3c);
}

Billboard *func_02027fbc(Billboard *a) {
    *(void **) a = data_020e6338;
    a->Billboard::~Billboard();
    ::operator delete(a);
    return a;
}
