#include "code_020c713c.h"
#include "code_020c6950.h"
#include "code_020c7350.h"
#include "interrupt_control_4.h"

extern char SDK_SYS_STACKSIZE[];
extern char SDK_IRQ_STACKSIZE[];

void *GetInitArenaHi(s32 arenaId) {
    switch (arenaId) {
        case 0:
            return (void *) 0x023e0000;
        case 2:
            if (OSi_MainExArenaEnabled == 0 || (OS_GetConsoleType() & 3) == 1) {
                return 0;
            }
            return (void *) 0x2700000;
        case 3:
            return (void *) 0x2000000;
        case 4: {
            u32 stackTop = (u32) DTCM_STACKS_END - (u32) SDK_IRQ_STACKSIZE;
            s32 stackSize = (s32) SDK_SYS_STACKSIZE;

            if (stackSize == 0) {
                u32 address = (u32) &OSi_IrqThreadQueue;

                if (address < 0x027c0060) {
                    address = 0x027c0060;
                }
                return (void *) address;
            }
            if (stackSize < 0) {
                return (void *) ((u32) &OSi_IrqThreadQueue - stackSize);
            }
            return (void *) (stackTop - stackSize);
        }
        case 5:
            return (void *) 0x027ff680;
        case 6:
            return (void *) 0x037f8000;
    }
    return 0;
}

void *GetInitArenaLo(u32 arenaId) {
    switch (arenaId) {
        case 0:
            return (void *) 0x0210cac0;
        case 2:
            if (OSi_MainExArenaEnabled == 0 || (OS_GetConsoleType() & 3) == 1) {
                return 0;
            }
            return (void *) 0x2400000;
        case 3:
            return (void *) 0x01fff760;
        case 4:
            return (void *) 0x027c0060;
        case 5:
            return (void *) 0x027ff000;
        case 6:
            return (void *) 0x037f8000;
    }
    return 0;
}
