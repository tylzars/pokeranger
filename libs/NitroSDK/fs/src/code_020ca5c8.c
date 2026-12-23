#include "code_020ca5c8.h"
#include "code_020cbe2c.h"
#include "archive_load_and_table_reading.h"
#include "callees_020ca000.h"

void CopyArchiveTableBytes(SyncReadParam *a, void *b, u32 c) {
    FSArchive *arc;
    s32 result;
    u32 enabled;

    arc = a->mArc;
    arc->mFlag |= 0x200;
    result = arc->mTable(arc, b, a->mPos, c);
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
    a->mPos += c;
}

s32 SetFileDirectoryByNumber(FSFile *a, u32 b) {
    a->mStat |= 4;
    a->mArg.h.mArc = a->mArc;
    a->mArg.h.mPos = 0;
    a->mArg.h.mIndex = 0;
    a->mArg.h.mOwnId = b;
    return TranslateCommand(a, 2);
}

s32 ReadAtFilePosition(FSFile *a) {
    FSArchive *arc;
    u32 position;
    u32 len;
    u32 dst;
    position = a->mPosition;
    len = a->mArg.w.mUnk_08;
    arc = a->mArc;
    dst = a->mArg.w.mUnk_00;
    a->mPosition = position + len;
    return arc->mRead(arc, (void *) dst, position, len);
}

s32 WriteAtFilePosition(FSFile *a) {
    FSArchive *arc;
    u32 position;
    u32 len;
    u32 src;
    position = a->mPosition;
    len = a->mArg.w.mUnk_08;
    arc = a->mArc;
    src = a->mArg.w.mUnk_00;
    a->mPosition = position + len;
    return arc->mWrite(arc, (const void *) src, position, len);
}

s32 SetFileDirectory(FSFile *a) {
    FSArchive *arc;
    FileCommandData *arg;
    struct {
        u32 mUnk_00;
        u16 mUnk_04;
        u16 mUnk_06;
    } dirInfo;
    SyncReadParam readParam;

    arc = a->mArc;
    arg = &a->mArg;
    readParam.mArc = arc;
    readParam.mPos = arc->mFnt + arg->h.mOwnId * 8;
    CopyArchiveTableBytes(&readParam, &dirInfo, 8);
    a->mProp = *arg;
    if (arg->h.mIndex == 0 && arg->h.mPos == 0) {
        a->mProp.h.mIndex = dirInfo.mUnk_04;
        a->mProp.h.mPos = arc->mFnt + dirInfo.mUnk_00;
    }
    a->mPosition = dirInfo.mUnk_06 & 0xfff;
    return 0;
}

s32 ReadNextDirectoryItem(FSFile *a) {
    struct FSDirEntry *entry;
    u8 lengthByte;
    u16 dirId;
    SyncReadParam readParam;

    entry = a->mArg.e.mEntry;
    readParam.mArc = a->mArc;
    readParam.mPos = a->mProp.h.mPos;
    CopyArchiveTableBytes(&readParam, &lengthByte, 1);
    entry->mUnk_10 = lengthByte & 0x7f;
    entry->mUnk_0c = (lengthByte >> 7) & 1;
    if (entry->mUnk_10 == 0) {
        return 1;
    }
    if (a->mArg.w.mUnk_04 != 0) {
        readParam.mPos += entry->mUnk_10;
    } else {
        CopyArchiveTableBytes(&readParam, entry->mUnk_14, entry->mUnk_10);
        entry->mUnk_14[entry->mUnk_10] = 0;
    }
    if (entry->mUnk_0c != 0) {
        CopyArchiveTableBytes(&readParam, &dirId, 2);
        entry->mUnk_00.h.mArc = a->mArc;
        entry->mUnk_00.h.mOwnId = dirId & 0xfff;
        entry->mUnk_00.h.mIndex = 0;
        entry->mUnk_00.h.mPos = 0;
    } else {
        entry->mUnk_00.d.mId.mArc = a->mArc;
        entry->mUnk_00.d.mId.mFileId = a->mProp.h.mIndex;
        a->mProp.h.mIndex = a->mProp.h.mIndex + 1;
    }
    a->mProp.h.mPos = readParam.mPos;
    return 0;
}

s32 FindEntryByPath(FSFile *a) {
    struct FSDirEntry entry;
    u32 findDirectory;
    u32 k;
    const u8 *path;
    u32 value;
    s32 nameLen;
    u8 firstChar;

    findDirectory = a->mFindDirectory;
    path = a->mPath;
    TranslateCommand(a, 2);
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
                    if (a->mProp.h.mOwnId != 0) {
                        SetFileDirectoryByNumber(a, a->mPosition);
                    }
                    path += 2;
                    goto next;
                }
            }
            if (nameLen > 0x7f) {
                return 1;
            }
            a->mArg.e.mEntry = &entry;
            a->mArg.e.mSkipString = 0;
            do {
                if (TranslateCommand(a, 3) != 0) {
                    return 1;
                }
            } while (value != entry.mUnk_0c || nameLen != entry.mUnk_10 ||
                     FSi_StrNICmp(path, entry.mUnk_14, nameLen) != 0);
            if (value != 0) {
                a->mArg = entry.mUnk_00;
                path += nameLen;
                TranslateCommand(a, k);
            } else {
                if (findDirectory != 0) {
                    return 1;
                }
                a->mResult->d.mId = entry.mUnk_00.d.mId;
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
    *a->mResult = a->mProp;
    return 0;
}

s32 BuildFullPath(FSFile *a) {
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

    arc = a->mArc;
    arg = &a->mArg;
    InitFile((FSFile *) &dirFile);
    dirFile.mArc = a->mArc;
    if (((a->mStat & 0x20) ? 1 : 0) != 0) {
        dirId = a->mProp.h.mOwnId;
        fileIdOrLen = 0x10000;
    } else {
        fileIdOrLen = a->mProp.w.mUnk_00;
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
