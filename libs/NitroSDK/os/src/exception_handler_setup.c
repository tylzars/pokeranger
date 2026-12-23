#include "exception_handler_setup.h"
#include "lock_word_and_bus_ownership.h"
#include "console_type_detection.h"
#include "exception_handler_and_memory_protection.h"

void (*gUserExceptionHandler)(struct ExceptionContext *a);
void (*gDebugExceptionVector)(void);
s32 OSi_UserExceptionHandlerArg;
ExceptionRegisters OSi_ExContext;

typedef struct DtcmTail {
    /* 000 */ u8 pad_000[0xfdc];
    /* fdc */ void (*mExceptionHandler)(void);
} DtcmTail;

void InitException(void) {
    u32 vector = *HW_EXCP_VECTOR_MAIN;
    DtcmTail *dtcmTail = (DtcmTail *) 0x027c3000;

    if (vector >= 0x2600000 && vector < 0x2800000) {
        gDebugExceptionVector = (void (*)(void)) vector;
    } else {
        gDebugExceptionVector = 0;
    }
    if (gDebugExceptionVector == 0 || (OS_GetConsoleType() & 0x40000000) == 0) {
        *HW_EXCP_VECTOR_MAIN = (u32) OSi_ExceptionHandler;
        dtcmTail->mExceptionHandler = OSi_ExceptionHandler;
    }
    gUserExceptionHandler = 0;
}

void SetUserExceptionHandler(void (*handler)(struct ExceptionContext *), s32 arg) {
    gUserExceptionHandler = handler;
    OSi_UserExceptionHandlerArg = arg;
}
