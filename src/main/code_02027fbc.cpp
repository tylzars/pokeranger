#include "main/code_02027fbc.h"
#include "main/code_02007048.h"
#include "main/code_020074ec.h"
#include "main/code_0200568c.h"
#include "main/code_020b6480.h"

#pragma thumb off

Unk02007048 *func_02027fbc(Unk02007048 *a) {
    *(void **) a = data_020e6338;
    *(void **) a = data_020e4b90;
    func_020b6480(&a->mUnk_8c);
    func_020b6480((Unk02007558 *) &a->mUnk_3c);
    ((UnkStruct_020074ec *) a)->UnkStruct_020074ec::~UnkStruct_020074ec();
    func_020b20cc(a);
    return a;
}
