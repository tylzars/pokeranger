#include "main/code_0201d5a8.h"
#include "main/code_0201d38c.h"
#include "main/code_0201d0dc.h"
#include "main/code_0201d4e4.h"

#pragma thumb off

void DeactivateBgHandle(BgHandle &handle) {
    DeactivateBgHandleInTable(gBgHandleEntries, &handle);
}
