#include "main/code_02006d54.h"
#include "main/code_020b62ac.h"
#include "main/code_02007048.h"

#pragma thumb off

inline Billboard::~Billboard() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

static void DeleteBillboard(Billboard *billboard) {
    delete billboard;
}
