#include "main/code_020da718.h"
#include "type_string_match_and_global_object_register.h"

#pragma thumb off
#pragma optimize_for_size off

void func_020da718(void) {
    Unk020da984 *p;

    while ((p = gGlobalDestructorChain) != 0) {
        gGlobalDestructorChain = p->mUnk_00;
        ((void (*)(u32, s32)) p->mUnk_04)(p->mUnk_08, -1);
    }
}

void func_020da768(void) {
    void (**p)(void);

    for (p = __sinit__; p != 0 && *p != 0; p++) {
        (*p)();
    }
}
