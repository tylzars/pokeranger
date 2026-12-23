#include "global_object_destructor_registration.h"

DestructorEntry *gGlobalDestructorChain;

void __register_global_object(u32 object, u32 destructor, DestructorEntry *entry) {
    entry->mNext = gGlobalDestructorChain;
    entry->mDestructor = (void (*)(u32)) destructor;
    entry->mObject = object;
    gGlobalDestructorChain = entry;
}
