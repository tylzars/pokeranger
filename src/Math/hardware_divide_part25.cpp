#include "Graphics/vblank_interrupt.h"
#include "registers.h"
#include "vertical_and_horizontal_blank_interrupts.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "Graphics/call_queue.h"

#pragma thumb off

void GetDivideResults(u32 *quotient, u32 *remainder) {
    while ((reg_CP_DIVCNT & 0x8000) != 0) {
    }
    *quotient = reg_CP_DIV_RESULT_L;
    while ((reg_CP_DIVCNT & 0x8000) != 0) {
    }
    *remainder = reg_CP_DIVREM_RESULT_L;
}
