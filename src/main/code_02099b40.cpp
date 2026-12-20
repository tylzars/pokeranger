#include "main/code_02099b40.h"
#include "main/code_02098ad4.h"
#include "main/code_0209a2b0.h"
#include "main/code_0209a000.h"
#include "main/code_020b5214.h"
#include "main/code_02088c34.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_02085d20.h"
#include "main/code_0209a0ac.h"
#include "main/code_0209a314.h"

#pragma thumb on

void func_02099b40(UnkStruct_0209a610 *a, u32 b) {
    func_0209a2b0((Unk0209a2b0 *) a, 1);
    a->mUnk_4e = b;
    func_02098e70(data_020f4754, a, 1);
    func_0209a314(a, a->mUnk_53, a->mUnk_54);
    func_0209a0ac(a);
}

#pragma thumb off
