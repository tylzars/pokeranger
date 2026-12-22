#include "main/code_02006d90.h"
#include "main/code_020b62ac.h"
#include "main/code_02007048.h"

#pragma thumb on

inline Billboard::~Billboard() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

static void Unk02006d94A_inline(Billboard *a) {
    a->~Billboard();
}

#pragma thumb off
