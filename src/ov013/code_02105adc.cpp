#include "ov013/code_02105adc.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_02007048.h"
#include "ov013/code_02105b1c.h"

void UnkStruct_0210570c::func_ov013_02105adc() {
    s32 a = mUnk_2e8 >> 12;
    if (a != 0) {
        func_020071f8(this, 0, 0, 3, 21, a, 0);
        func_02007484(this, vfunc_08()->z, 3);
    }
}
