#include "code_020bdd1c.h"
#include "sound_archive_load.h"

void InfoDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    NNSSndArc *arc = data1;

    arc->mInfo = 0;
}
