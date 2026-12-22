#include "code_020cf668.h"
#include "code_020cf694.h"

void OS_Terminate(void);

void CARD_CheckEnabled(void) {
    if (IsEnabled() != 0) {
        return;
    }
    OS_Terminate();
}
