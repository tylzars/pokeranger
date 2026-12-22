#pragma once

#include "types.h"
#include "code_020c07bc.h"
#include "sound_archive_stream.h"
#include "sound_archive_load.h"

extern u8 *data_020f5ab4;
extern OSMutex data_020f5ac4;

typedef enum Unk020bfaf0A {
    Unk020bfaf0A_0,
    Unk020bfaf0A_1,
} Unk020bfaf0A;

#ifdef __cplusplus
extern "C" {
#endif

void func_020bfaf0(LoadCommand *a);

#ifdef __cplusplus
}
#endif
