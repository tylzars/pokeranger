#include "main/code_020b447c.h"

#pragma thumb on
#pragma optimization_level 0

BOOL func_020b447c(FSFile *a, ...) {
    u32 c;
    if ((c = func_020cb8fc(*(FSFile **) &a, *(s32 *) (&a + 1), 0)) != 0) {
        return 1;
    }
    return 0;
}
