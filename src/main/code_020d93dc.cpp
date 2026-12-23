#include "main/code_020d93dc.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

extern "C" void __end__catch(CatchRecord *record) {
    void *object;
    void (*destructor)(void *, s32);

    object = record->mObject;
    if (object != NULL) {
        destructor = record->mDestructor;
        if (destructor != NULL) {
            destructor(object, -1);
        }
    }
}
