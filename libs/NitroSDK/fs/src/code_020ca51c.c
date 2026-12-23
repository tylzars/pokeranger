#include "code_020ca51c.h"
#include "code_020ca33c.h"
#include "code_020ca5c8.h"

s32 OpenFileFastCommand(FSFile *a) {
    u32 fatEntry[2];
    SyncReadParam readParam;
    FSArchive *arc = a->mArc;
    u32 fileId = a->mArg.w.mUnk_04;
    u32 entryOffset = fileId << 3;

    if (entryOffset >= arc->mFatSize) {
        return 1;
    }
    readParam.mArc = arc;
    readParam.mPos = arc->mFat + entryOffset;
    CopyArchiveTableBytes(&readParam, fatEntry, 8);
    a->mArg.w.mUnk_00 = fatEntry[0];
    a->mArg.w.mUnk_04 = fatEntry[1];
    a->mArg.w.mUnk_08 = fileId;
    return TranslateCommand(a, 7);
}

s32 OpenFileDirectCommand(FSFile *a) {
    a->mProp.w.mUnk_04 = a->mArg.w.mUnk_00;
    a->mPosition = a->mArg.w.mUnk_00;
    a->mProp.w.mUnk_08 = a->mArg.w.mUnk_04;
    a->mProp.w.mUnk_00 = a->mArg.w.mUnk_08;
    return 0;
}

s32 CloseFileCommand(FSFile *a) {
    return 0;
}
