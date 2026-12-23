#include "main/code_02006d54.h"
#include "main/code_020b62ac.h"
#include "main/code_02007048.h"

#pragma thumb off

inline Billboard::~Billboard() {
    DestructTextureVram(&mUnk_8c);
    DestructTextureVram(&mUnk_3c);
}

static void DeleteBillboard(Billboard *billboard) {
    delete billboard;
}
