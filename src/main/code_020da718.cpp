#include "main/code_020da718.h"
#include "type_string_match_and_global_object_register.h"

#pragma thumb off
#pragma optimize_for_size off

void func_020da768(void) {
    void (**entry)(void);

    for (entry = __sinit__; entry != NULL && *entry != NULL; entry++) {
        (*entry)();
    }
}

void RunGlobalDestructors(void) {
    Unk020da984 *entry;

    while ((entry = gGlobalDestructorChain) != NULL) {
        gGlobalDestructorChain = entry->mUnk_00;
        ((void (*)(u32, s32)) entry->mUnk_04)(entry->mUnk_08, -1);
    }
}
