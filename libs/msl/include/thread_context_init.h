#pragma once

#include "types.h"
#include "thread_and_mutex_types.h"

#ifdef __cplusplus
extern "C" {
#endif

void ThreadInitContext(OSThread *a, void (*b)(void *), u8 *c);

#ifdef __cplusplus
}
#endif
