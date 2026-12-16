#pragma once

#include "types.h"
#include "linked_list_ops.h"

#define ARCHIVE_SIGNATURE 0x4352414e
#define ARCHIVE_BYTE_ORDER 0xfffe
#define ARCHIVE_VERSION 0x100
#define ARCHIVE_BLOCK_FAT 0x46415442
#define ARCHIVE_BLOCK_FNT 0x464e5442
#define ARCHIVE_BLOCK_IMAGE 0x46494d47
#define ARCHIVE_BLOCK_HEADER_SIZE 8
#define EXP_HEAP_HEAD(heap) ((NNSiFndExpHeapHead *) ((heap) + 1))
#define EXP_HEAP_MIN_FREE_BLOCK_SIZE 0x10
#define ARCHIVE_HEADER_SIGNATURE 0x4352414e
#define ARCHIVE_HEADER_BYTE_ORDER 0xfffe
#define ARCHIVE_HEADER_VERSION 0x100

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
