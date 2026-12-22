#include "main/code_020b7cb8.h"
#include "code_020bd28c.h"

#pragma thumb on

void func_020b7cb8(s32 sound, ...) {
    func_020bd28c(*(NNSSndSeqPlayer ***) (&sound + 1));
}
