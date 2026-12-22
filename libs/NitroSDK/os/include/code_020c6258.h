#pragma once

#include "types.h"
#include "sound_archive_load.h"
#include "code_020c615c.h"

extern Unk020f699c data_020f699c;
extern OSThread data_020f69f0;

#ifdef __cplusplus
extern "C" {
#endif

void func_020c6258(void);

#ifdef __cplusplus
}
#endif

typedef struct Unk020f6994 {
    /* 00 */ OSThread *mUnk_00;
} Unk020f6994;

#ifdef __cplusplus
extern "C" {
#endif

OSThread *func_020c6344(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void OS_WakeupThreadDirect(OSThread *thread);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void func_020c63a4(u16 *a);
void func_020c6418(u16 *a);
void func_020c6480(void);
void func_020c64d8(void);
void func_020c65fc(void);

#ifdef __cplusplus
}
#endif
