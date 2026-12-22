#include "code_020bde38.h"
#include "sound_archive_load.h"
#include "code_020bdd10.h"
#include "code_020bdd28.h"

u32 GetArcFileOffset(u32 fileId) {
    Unk020f5a6cB *fat = sCurrent->mUnk_80;

    if (fileId >= fat->mUnk_08) {
        return 0;
    }
    return fat->mUnk_0c[fileId].mUnk_00;
}
