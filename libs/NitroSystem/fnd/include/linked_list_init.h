#pragma once

#include "types.h"
#include "linked_list_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

void SetFirstObject(NNSFndList *list, void *object);
void NNS_FndInitList(NNSFndList *list, u16 offset);

#ifdef __cplusplus
}
#endif
