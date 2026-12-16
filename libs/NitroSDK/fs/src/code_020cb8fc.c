#include "code_020cb8fc.h"

u32 func_020cb8fc(FSFile *file, s32 offset, s32 mode) {
    switch (mode) {
        case 0:
            offset += (s32) file->mProp.p.mUnk_00;
            break;
        case 1:
            offset += file->mProp.p.mUnk_08;
            break;
        case 2:
            offset += file->mProp.p.mUnk_04;
            break;
        default:
            return 0;
    }
    if (offset < (s32) file->mProp.p.mUnk_00) {
        offset = (s32) file->mProp.p.mUnk_00;
    }
    if (offset > file->mProp.p.mUnk_04) {
        offset = file->mProp.p.mUnk_04;
    }
    file->mProp.p.mUnk_08 = offset;
    return 1;
}
