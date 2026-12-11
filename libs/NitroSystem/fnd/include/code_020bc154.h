#pragma once

#include "types.h"
#include "linked_list_ops.h"

// Pointer to the T that starts offset bytes after base.
#define OFFSET_PTR(T, base, offset) ((T *) ((u8 *) (base) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif

void NNS_FndRemoveListObject(NNSFndList *list, void *object);
void NNS_FndInsertListObject(NNSFndList *list, void *target, void *object);
void NNS_FndPrependListObject(NNSFndList *list, void *object);
void NNS_FndAppendListObject(NNSFndList *list, void *object);

#ifdef __cplusplus
}
#endif
