#include "code_020bdd10.h"
#include "sound_archive_load.h"

void FatDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    NNSSndArc *arc = data1;

    arc->mFat = 0;
}
