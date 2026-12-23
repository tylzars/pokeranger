#include "system_startup_init_calls.h"
#include "thread_creation_and_scheduling.h"
#include "lock_word_and_bus_ownership.h"
#include "memory_arena_bounds_and_init.h"
#include "exception_handler_setup.h"
#include "tick_counter_and_alarm_init.h"
#include "reset_request_and_mac_address.h"
#include "processor_fifo_link_init.h"
#include "File/cartridge_data_read.h"
#include "card_backup_requests_and_access_init.h"
#include "memory_init_and_decompression_context.h"
#include "power_reply_callback_and_init.h"
#include "vram_lock_init_and_release.h"
#include "interrupt_callbacks_and_enable_mask.h"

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
