#include "code_020ca51c.h"
#include "code_020ca33c.h"
#include "code_020ca5c8.h"

s32 OpenFileFastCommand(FSFile *file) {
    u32 fatEntry[2];
    SyncReadParam readParam;
    FSArchive *arc = file->mArc;
    u32 fileId = file->mArg.w.mUnk_04;
    u32 entryOffset = fileId << 3;

    if (entryOffset >= arc->mFatSize) {
        return 1;
    }
    readParam.mArc = arc;
    readParam.mPos = arc->mFat + entryOffset;
    CopyArchiveTableBytes(&readParam, fatEntry, 8);
    file->mArg.w.mUnk_00 = fatEntry[0];
    file->mArg.w.mUnk_04 = fatEntry[1];
    file->mArg.w.mUnk_08 = fileId;
    return TranslateCommand(file, 7);
}

s32 OpenFileDirectCommand(FSFile *file) {
    file->mProp.w.mUnk_04 = file->mArg.w.mUnk_00;
    file->mPosition = file->mArg.w.mUnk_00;
    file->mProp.w.mUnk_08 = file->mArg.w.mUnk_04;
    file->mProp.w.mUnk_00 = file->mArg.w.mUnk_08;
    return 0;
}

s32 CloseFileCommand(FSFile *file) {
    return 0;
}
