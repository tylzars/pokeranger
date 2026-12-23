#include "code_020bde38.h"
#include "sound_archive_load.h"
#include "code_020bdd10.h"
#include "code_020bdd28.h"

u32 GetArcFileOffset(u32 fileId) {
    NNSSndArcFat *fat = sCurrent->mFat;

    if (fileId >= fat->mCount) {
        return 0;
    }
    return fat->mFiles[fileId].mOffset;
}
