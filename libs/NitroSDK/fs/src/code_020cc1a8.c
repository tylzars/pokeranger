#include "code_020cc1a8.h"
#include "code_020caef8.h"

void OnRomReadDone(void *a) {
    NotifyArchiveAsyncEnd(a, 0);
}
