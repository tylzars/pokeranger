#include "Runtime/static_init_and_destroy.h"
#include "type_string_match_and_global_object_register.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

void __call_static_initializers(void) {
    void (**entry)(void);

    for (entry = __sinit__; entry != NULL && *entry != NULL; entry++) {
        (*entry)();
    }
}

void RunGlobalDestructors(void) {
    DestructorEntry *entry;

    while ((entry = gGlobalDestructorChain) != NULL) {
        gGlobalDestructorChain = entry->mNext;
        ((void (*)(u32, s32)) entry->mDestructor)(entry->mObject, -1);
    }
}
