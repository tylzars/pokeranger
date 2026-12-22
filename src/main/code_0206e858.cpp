#include "main/code_0206e858.h"

#pragma thumb off

void func_0206e858(Unk0206b4acB *handle) {
    Unk0206b4acD *emitter = handle->mEmitter;
    if (emitter != NULL) {
        if (emitter->mManager != NULL) {
            func_0206b4ac(emitter->mManager, handle);
        }
    }
}
