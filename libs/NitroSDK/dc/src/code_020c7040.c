#include "code_020c7040.h"
#include "code_020c63a4.h"
#include "code_020c6014.h"
#include "code_020c7350.h"
#include "code_020c7ce8.h"
#include "code_020c7d94.h"
#include "code_020c8100.h"
#include "code_020c9fb8.h"
#include "main/code_0209ade8.h"
#include "card_backup_identify_and_requests.h"
#include "code_020cfc70.h"
#include "decompression_context_and_init.h"
#include "code_020cea5c.h"
#include "model_texture_bind_2.h"

void func_020c5d5c(void);

void func_020c7040(void) {
    OS_InitArena();
    func_020c9fb8();
    OS_InitLock();
    OS_InitArenaEx();
    func_020c5d5c();
    func_020c7d04();
    MI_Init();
    OS_InitVAlarm();
    OSi_InitVramExclusive();
    func_020c65fc();
    OS_InitReset();
    func_020d2a24();
    func_020cff10();
    func_020cea5c();
}
