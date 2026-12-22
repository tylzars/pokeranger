#include "code_020cf668.h"
#include "code_020cf694.h"
#include "code_020c80ec.h"

void CARD_CheckEnabled(void) {
    if (IsEnabled() != 0) {
        return;
    }
    OS_Terminate();
}
