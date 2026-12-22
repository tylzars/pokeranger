#pragma once

#include "types.h"

typedef struct DestructorEntry {
    /* 00 */ struct DestructorEntry *mNext;
    /* 04 */ void (*mDestructor)(u32);
    /* 08 */ u32 mObject;
} DestructorEntry;

#ifdef __cplusplus
extern "C" {
#endif

extern DestructorEntry *gGlobalDestructorChain;

void __register_global_object(u32 object, u32 destructor, DestructorEntry *entry);

#ifdef __cplusplus
}
#endif
