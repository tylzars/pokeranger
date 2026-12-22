#pragma once

#include "types.h"
#include "code_020c6258.h"

typedef struct OSMutex Unk020c6d00B;
typedef struct OSThread Unk020c6d00;

#ifdef __cplusplus
extern "C" {
#endif

Unk020c6d00B *PopThreadMutex(Unk020c6d00 *a);
void DequeueItem(Unk020c6d00 *a, Unk020c6d00B *b);
void EnqueueTail(Unk020c6d00 *a, Unk020c6d00B *b);

#ifdef __cplusplus
}
#endif
