#pragma once

#include "types.h"
#include "code_020cc0b4.h"
#include "sound_archive_load.h"

// Callback of a card or backup transfer; it is called with the argument stored beside it.
typedef void (*CARDCallback)(void *arg);

#ifdef __cplusplus
extern "C" {
#endif

s32 FSi_ReadRomCallback(FSArchive *archive, void *dst, u32 src, u32 len);

#ifdef __cplusplus
}
#endif
