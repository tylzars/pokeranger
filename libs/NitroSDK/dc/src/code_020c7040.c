#include "code_020c7040.h"
#include "code_020c615c.h"
#include "code_020c5dd4.h"
#include "arena_cache_init_2.h"
#include "code_020c7ce8.h"
#include "code_020c7d94.h"
#include "code_020c8100.h"
#include "code_020c9fb8.h"
#include "File/cartridge_data_read.h"
#include "card_backup_identify_and_requests.h"
#include "decompression_context_and_init.h"
#include "code_020ce970.h"
#include "model_texture_bind_2.h"
#include "interrupt_control_7.h"

void InitOs(void) {
    OS_InitArena();
    InitFifoLink();
    OS_InitLock();
    OS_InitArenaEx();
    ClearThreadWakeBits();
    InitException();
    MI_Init();
    OS_InitVAlarm();
    OSi_InitVramExclusive();
    InitThread();
    OS_InitReset();
    InitCartridge();
    InitCardAccess();
    InitPower();
}
