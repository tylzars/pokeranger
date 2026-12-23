#include "file_command_handlers.h"
#include "file_open_read_and_seek.h"
#include "interrupt_and_copy_declarations.h"
#include "file_command_dispatch.h"
#include "thread_creation_and_scheduling.h"

// Compares two names for len characters, ignoring case; returns the difference of the first pair that differs.
s32 FSi_StrNICmp(const u8 *str1, const u8 *str2, u32 len) {
    u32 charIndex;
    u32 firstChar;
    u32 secondChar;

    for (charIndex = 0; charIndex < len; charIndex++) {
        firstChar = str1[charIndex] - 0x41;
        secondChar = str2[charIndex] - 0x41;
        if (firstChar <= 0x19) {
            firstChar += 0x20;
        }
        if (secondChar <= 0x19) {
            secondChar += 0x20;
        }
        if (firstChar != secondChar) {
            return firstChar - secondChar;
        }
    }
    return 0;
}

void CopyArchiveTableBytes(SyncReadParam *ctx, void *dst, u32 len) {
    FSArchive *arc;
    s32 result;
    u32 enabled;

    arc = ctx->mArc;
    arc->mFlag |= 0x200;
    result = arc->mTable(arc, dst, ctx->mPos, len);
    switch (result) {
        case 0:
        case 1:
            arc->mFlag &= ~0x200;
            break;
        case 6:
            enabled = OS_DisableInterrupts();
            if (arc->mFlag & 0x200) {
                do {
                    SleepThread(&arc->mSyncQ);
                } while (arc->mFlag & 0x200);
            }
            OS_RestoreInterrupts(enabled);
            break;
    }
    ctx->mPos += len;
}

s32 SetFileDirectoryByNumber(FSFile *file, u32 dirId) {
    file->mStat |= 4;
    file->mArg.h.mArc = file->mArc;
    file->mArg.h.mPos = 0;
    file->mArg.h.mIndex = 0;
    file->mArg.h.mOwnId = dirId;
    return TranslateCommand(file, 2);
}

s32 ReadAtFilePosition(FSFile *file) {
    FSArchive *arc;
    u32 position;
    u32 len;
    u32 dst;
    position = file->mPosition;
    len = file->mArg.w.mUnk_08;
    arc = file->mArc;
    dst = file->mArg.w.mUnk_00;
    file->mPosition = position + len;
    return arc->mRead(arc, (void *) dst, position, len);
}

s32 WriteAtFilePosition(FSFile *file) {
    FSArchive *arc;
    u32 position;
    u32 len;
    u32 src;
    position = file->mPosition;
    len = file->mArg.w.mUnk_08;
    arc = file->mArc;
    src = file->mArg.w.mUnk_00;
    file->mPosition = position + len;
    return arc->mWrite(arc, (const void *) src, position, len);
}

s32 SetFileDirectory(FSFile *file) {
    FSArchive *arc;
    FileCommandData *arg;
    struct {
        u32 mUnk_00;
        u16 mUnk_04;
        u16 mUnk_06;
    } dirInfo;
    SyncReadParam readParam;

    arc = file->mArc;
    arg = &file->mArg;
    readParam.mArc = arc;
    readParam.mPos = arc->mFnt + arg->h.mOwnId * 8;
    CopyArchiveTableBytes(&readParam, &dirInfo, 8);
    file->mProp = *arg;
    if (arg->h.mIndex == 0 && arg->h.mPos == 0) {
        file->mProp.h.mIndex = dirInfo.mUnk_04;
        file->mProp.h.mPos = arc->mFnt + dirInfo.mUnk_00;
    }
    file->mPosition = dirInfo.mUnk_06 & 0xfff;
    return 0;
}

s32 ReadNextDirectoryItem(FSFile *file) {
    struct FSDirEntry *entry;
    u8 lengthByte;
    u16 dirId;
    SyncReadParam readParam;

    entry = file->mArg.e.mEntry;
    readParam.mArc = file->mArc;
    readParam.mPos = file->mProp.h.mPos;
    CopyArchiveTableBytes(&readParam, &lengthByte, 1);
    entry->mUnk_10 = lengthByte & 0x7f;
    entry->mUnk_0c = (lengthByte >> 7) & 1;
    if (entry->mUnk_10 == 0) {
        return 1;
    }
    if (file->mArg.w.mUnk_04 != 0) {
        readParam.mPos += entry->mUnk_10;
    } else {
        CopyArchiveTableBytes(&readParam, entry->mUnk_14, entry->mUnk_10);
        entry->mUnk_14[entry->mUnk_10] = 0;
    }
    if (entry->mUnk_0c != 0) {
        CopyArchiveTableBytes(&readParam, &dirId, 2);
        entry->mUnk_00.h.mArc = file->mArc;
        entry->mUnk_00.h.mOwnId = dirId & 0xfff;
        entry->mUnk_00.h.mIndex = 0;
        entry->mUnk_00.h.mPos = 0;
    } else {
        entry->mUnk_00.d.mId.mArc = file->mArc;
        entry->mUnk_00.d.mId.mFileId = file->mProp.h.mIndex;
        file->mProp.h.mIndex = file->mProp.h.mIndex + 1;
    }
    file->mProp.h.mPos = readParam.mPos;
    return 0;
}

s32 FindEntryByPath(FSFile *file) {
    struct FSDirEntry entry;
    u32 findDirectory;
    u32 k;
    const u8 *path;
    u32 value;
    s32 nameLen;
    u8 firstChar;

    findDirectory = file->mFindDirectory;
    path = file->mPath;
    TranslateCommand(file, 2);
    firstChar = *path;
    if (firstChar != 0) {
        k = 2;
        do {
            for (nameLen = 0; value = path[nameLen], value != 0 && (value != 0x2f && value != 0x5c); nameLen++) {
            }
            if (value != 0 || findDirectory != 0) {
                value = 1;
            }
            if (nameLen == 0) {
                return 1;
            }
            if (firstChar == 0x2e) {
                if (nameLen == 1) {
                    path += 1;
                    goto next;
                }
                if ((nameLen == 2) & (path[1] == 0x2e)) {
                    if (file->mProp.h.mOwnId != 0) {
                        SetFileDirectoryByNumber(file, file->mPosition);
                    }
                    path += 2;
                    goto next;
                }
            }
            if (nameLen > 0x7f) {
                return 1;
            }
            file->mArg.e.mEntry = &entry;
            file->mArg.e.mSkipString = 0;
            do {
                if (TranslateCommand(file, 3) != 0) {
                    return 1;
                }
            } while (value != entry.mUnk_0c || nameLen != entry.mUnk_10 ||
                     FSi_StrNICmp(path, entry.mUnk_14, nameLen) != 0);
            if (value != 0) {
                file->mArg = entry.mUnk_00;
                path += nameLen;
                TranslateCommand(file, k);
            } else {
                if (findDirectory != 0) {
                    return 1;
                }
                file->mResult->d.mId = entry.mUnk_00.d.mId;
                return 0;
            }
        next:
            path += (*path != 0) ? 1 : 0;
            firstChar = *path;
        } while (firstChar != 0);
    }
    if (findDirectory == 0) {
        return 1;
    }
    *file->mResult = file->mProp;
    return 0;
}

s32 BuildFullPath(FSFile *file) {
    struct FSDirEntry entry;
    FSFile dirFile;
    FSArchive *arc;
    FileCommandData *arg;
    u32 dirId;
    u32 fileIdOrLen;
    u32 k;
    u32 dirCountOrLen;
    u32 offset;
    u32 nameLen;
    u8 *buf;
    u32 pos;

    arc = file->mArc;
    arg = &file->mArg;
    InitFile((FSFile *) &dirFile);
    dirFile.mArc = file->mArc;
    if (((file->mStat & 0x20) ? 1 : 0) != 0) {
        dirId = file->mProp.h.mOwnId;
        fileIdOrLen = 0x10000;
    } else {
        fileIdOrLen = file->mProp.w.mUnk_00;
        if (arg->b.mTotalLen != 0) {
            dirId = arg->b.mDirId;
        } else {
            k = 0;
            dirCountOrLen = 0;
            dirId = 0x10000;
            do {
                SetFileDirectoryByNumber((FSFile *) &dirFile, k);
                if (k == 0) {
                    dirCountOrLen = dirFile.mPosition;
                }
                dirFile.mArg.e.mEntry = &entry;
                dirFile.mArg.e.mSkipString = 1;
                if (TranslateCommand((FSFile *) &dirFile, 3) == 0) {
                    do {
                        if (entry.mUnk_0c == 0 && entry.mUnk_00.w.mUnk_04 == fileIdOrLen) {
                            dirId = dirFile.mProp.h.mOwnId;
                            break;
                        }
                    } while (TranslateCommand((FSFile *) &dirFile, 3) == 0);
                }
                if (dirId != 0x10000) {
                    break;
                }
                k++;
            } while (k < dirCountOrLen);
        }
    }
    if (dirId == 0x10000) {
        arg->b.mTotalLen = 0;
        return 1;
    }
    if (arg->b.mTotalLen == 0) {
        dirCountOrLen = 0;
        if (arc->mName <= 0xff) {
            dirCountOrLen += 1;
        } else if (arc->mName <= 0xff00) {
            dirCountOrLen += 2;
        } else {
            dirCountOrLen += 3;
        }
        dirCountOrLen += 2;
        if (fileIdOrLen != 0x10000) {
            dirCountOrLen += entry.mUnk_10;
        }
        k = dirId;
        if (dirId != 0) {
            SetFileDirectoryByNumber((FSFile *) &dirFile, dirId);
            do {
                SetFileDirectoryByNumber((FSFile *) &dirFile, dirFile.mPosition);
                dirFile.mArg.e.mEntry = &entry;
                dirFile.mArg.e.mSkipString = 1;
                if (TranslateCommand((FSFile *) &dirFile, 3) == 0) {
                    do {
                        if (entry.mUnk_0c != 0 && entry.mUnk_00.h.mOwnId == k) {
                            dirCountOrLen += entry.mUnk_10 + 1;
                            break;
                        }
                    } while (TranslateCommand((FSFile *) &dirFile, 3) == 0);
                }
                k = dirFile.mProp.h.mOwnId;
            } while (k != 0);
        }
        arg->b.mTotalLen = dirCountOrLen + 1;
        arg->b.mDirId = dirId;
    }
    buf = arg->b.mBuf;
    if (buf == 0) {
        return 0;
    }
    pos = arg->b.mTotalLen;
    if (arg->b.mBufLen < pos) {
        return 1;
    }
    offset = 0;
    if (arc->mName <= 0xff) {
        nameLen = 1;
    } else if (arc->mName <= 0xff00) {
        nameLen = 2;
    } else {
        nameLen = 3;
    }
    MI_CpuCopy8(arc, buf, nameLen);
    offset += nameLen;
    MI_CpuCopy8(":/", buf + offset, 2);
    SetFileDirectoryByNumber((FSFile *) &dirFile, dirId);
    if (fileIdOrLen != 0x10000) {
        dirFile.mArg.e.mEntry = &entry;
        dirFile.mArg.e.mSkipString = 0;
        if (TranslateCommand((FSFile *) &dirFile, 3) == 0) {
            do {
                if (entry.mUnk_0c == 0 && entry.mUnk_00.w.mUnk_04 == fileIdOrLen) {
                    break;
                }
            } while (TranslateCommand((FSFile *) &dirFile, 3) == 0);
        }
        fileIdOrLen = entry.mUnk_10 + 1;
        MI_CpuCopy8(entry.mUnk_14, buf + pos - fileIdOrLen, fileIdOrLen);
        pos -= fileIdOrLen;
    } else {
        *(buf + pos - 1) = 0;
        pos -= 1;
    }
    if (dirId != 0) {
        do {
            SetFileDirectoryByNumber((FSFile *) &dirFile, dirFile.mPosition);
            dirFile.mArg.e.mEntry = &entry;
            dirFile.mArg.e.mSkipString = 0;
            *(buf + pos - 1) = 0x2f;
            pos -= 1;
            if (TranslateCommand((FSFile *) &dirFile, 3) == 0) {
                do {
                    if (entry.mUnk_0c != 0 && entry.mUnk_00.h.mOwnId == dirId) {
                        nameLen = entry.mUnk_10;
                        MI_CpuCopy8(entry.mUnk_14, buf + pos - nameLen, nameLen);
                        pos -= nameLen;
                        break;
                    }
                } while (TranslateCommand((FSFile *) &dirFile, 3) == 0);
            }
            dirId = dirFile.mProp.h.mOwnId;
        } while (dirId != 0);
    }
    return 0;
}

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

void FSi_ReleaseCommand(FSFile *file, s32 result) {
    u32 enabled;
    FSFile *prev;
    FSFile *next;

    enabled = OS_DisableInterrupts();
    prev = file->mLink.mPrev;
    next = file->mLink.mNext;
    if (prev != 0) {
        prev->mLink.mNext = next;
    }
    if (next != 0) {
        next->mLink.mPrev = prev;
    }
    file->mLink.mPrev = 0;
    file->mLink.mNext = file->mLink.mPrev;
    file->mStat &= ~FILE_STATUS_BIT_COMMAND_MASK;
    file->mError = result;
    WakeupThread((u16 *) &file->mQueue);
    OS_RestoreInterrupts(enabled);
}
