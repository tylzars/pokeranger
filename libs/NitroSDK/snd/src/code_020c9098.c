#include "code_020c9098.h"
#include "code_020c6d70.h"
#include "code_020c6e34.h"
#include "code_020c6ea4.h"

extern OSMutex sSndMutex;

void LockSoundMutex(void) {
    LockMutex(&sSndMutex);
}

void UnlockSoundMutex(void) {
    UnlockMutex(&sSndMutex);
}
