#pragma once

#include "types.h"

typedef struct FSFile FSFile;

typedef struct FSArchive FSArchive;

typedef struct OSThread OSThread;

typedef s32 (*FS_ARCHIVE_READ_FUNC)(FSArchive *archive, void *dst, u32 src, u32 len);

typedef s32 (*FS_ARCHIVE_WRITE_FUNC)(FSArchive *archive, const void *src, u32 dst, u32 len);

typedef s32 (*FS_ARCHIVE_PROC_FUNC)(FSFile *file, u32 command);

struct FSDirEntry;

typedef struct FSFileID {
    /* 00 */ FSArchive *mArc;
    /* 04 */ u32 mFileId;
} FSFileID;

// A 12-byte area that FSFile.mProp, FSFile.mArg and the lookups through FSFile.mResult read in a different layout for
// each command: h directory position, d file id, e directory entry, b path buffer, w three words, p pointer and two
// sizes or positions.
typedef union FileCommandData {
    struct {
        /* 00 */ u32 mUnk_00;
        /* 04 */ u32 mUnk_04;
        /* 08 */ u32 mUnk_08;
    } w;
    struct {
        /* 00 */ FSFileID mId;
        /* 08 */ u32 mUnk_08;
    } d;
    struct {
        /* 00 */ FSArchive *mArc;
        /* 04 */ u16 mOwnId;
        /* 06 */ u16 mIndex;
        /* 08 */ u32 mPos;
    } h;
    struct {
        /* 00 */ struct FSDirEntry *mEntry;
        /* 04 */ u32 mSkipString;
        /* 08 */ u32 mUnk_08;
    } e;
    struct {
        /* 00 */ u8 *mBuf;
        /* 04 */ u32 mBufLen;
        /* 08 */ u16 mTotalLen;
        /* 0a */ u16 mDirId;
    } b;
    struct {
        /* 00 */ void *mUnk_00;
        /* 04 */ s32 mUnk_04;
        /* 08 */ s32 mUnk_08;
    } p;
} FileCommandData;

typedef FileCommandData Unk020f88cc;

typedef struct FSFileLink {
    /* 00 */ FSFile *mPrev;
    /* 04 */ FSFile *mNext;
} FSFileLink;

typedef struct OSThreadQueue {
    /* 00 */ OSThread *mHead;
    /* 04 */ OSThread *mTail;
} OSThreadQueue;

// A file system file or directory: its link, archive, status, command, error, thread queue, the locations mProp and
// mArg, the position or parent id, the path, a directory flag and the result pointer.
struct FSFile {
    /* 00 */ FSFileLink mLink;
    /* 08 */ FSArchive *mArc;
    /* 0c */ volatile u32 mStat;
    /* 10 */ u32 mCommand;
    /* 14 */ s32 mError;
    /* 18 */ u32 mQueue;
    /* 1c */ FileCommandData mProp;
    union {
        /* 28 */ u32 mPosition;
        /* 28 */ u32 mParentId;
    };
    /* 2c */ FileCommandData mArg;
    /* 38 */ const u8 *mPath;
    /* 3c */ u32 mFindDirectory;
    /* 40 */ FileCommandData *mResult;
    /* 44 */ FileCommandData *mUnk_44;
};

// A file system archive: its name, links to other archives, two thread queues, flags, file list, base address, FAT and
// FNT offsets and sizes with their backups, load memory, access functions and mProcFlag.
struct FSArchive {
    /* 00 */ u32 mName;
    /* 04 */ FSArchive *mNext;
    /* 08 */ FSArchive *mPrev;
    /* 0c */ u16 mSyncQ;
    /* 0e */ u16 mStatQ;
    /* 10 */ volatile u32 mFlag;
    /* 14 */ FSFileLink mList;
    /* 1c */ u8 *mBase;
    /* 20 */ u32 mFat;
    /* 24 */ u32 mFatSize;
    /* 28 */ u32 mFnt;
    /* 2c */ u32 mFntSize;
    /* 30 */ u32 mFatBak;
    /* 34 */ u32 mFntBak;
    /* 38 */ u32 mLoadMem;
    /* 3c */ FS_ARCHIVE_READ_FUNC mRead;
    /* 40 */ FS_ARCHIVE_WRITE_FUNC mWrite;
    /* 44 */ FS_ARCHIVE_READ_FUNC mTable;
    /* 48 */ FS_ARCHIVE_PROC_FUNC mProc;
    /* 4c */ u32 mProcFlag;
};

// File table entry: offset and size in the archive file, and the address it is loaded at.
typedef struct NNSSndArcFileInfo {
    /* 00 */ u32 mOffset;
    /* 04 */ u32 mSize;
    /* 08 */ void *mMem;
    /* 0c */ u32 mReserved;
} NNSSndArcFileInfo;

// The file table of a sound archive: mCount entries of file info (mFiles).
typedef struct NNSSndArcFat {
    /* 00 */ u8 mBlockHeader[8];
    /* 08 */ u32 mCount;
    /* 0c */ NNSSndArcFileInfo mFiles[1];
} NNSSndArcFat;

// Info block: offsets of the sequence, sequence archive, bank, wave archive, player and group tables.
typedef struct NNSSndArcInfo {
    /* 00 */ u8 mBlockHeader[8];
    /* 08 */ u32 mSeqOffset;
    /* 0c */ u32 mSeqArcOffset;
    /* 10 */ u32 mBankOffset;
    /* 14 */ u32 mWaveArcOffset;
    /* 18 */ u32 mPlayerInfoOffset;
    /* 1c */ u32 mGroupInfoOffset;
} NNSSndArcInfo;

// Symbol block of a sound archive; only a pointer to it is kept.
typedef struct NNSSndArcSymbol NNSSndArcSymbol;

// The header of a sound archive file: where the symbol, info, FAT and file image blocks are.
typedef struct NNSSndArcHeader {
    /* 00 */ u8 mFileHeader[0x10];
    /* 10 */ u32 mSymbolDataOffset;
    /* 14 */ u32 mSymbolDataSize;
    /* 18 */ u32 mInfoOffset;
    /* 1c */ u32 mInfoSize;
    /* 20 */ u32 mFatOffset;
    /* 24 */ u32 mFatSize;
    /* 28 */ u32 mFileImageOffset;
    /* 2c */ u32 mFileImageSize;
} NNSSndArcHeader;

// Sound archive.
typedef struct NNSSndArc {
    /* 00 */ NNSSndArcHeader mHeader;
    /* 30 */ u32 mFileOpen;
    /* 34 */ FSFile mFile;
    /* 7c */ FSFileID mFileId;
    /* 84 */ NNSSndArcFat *mFat;
    /* 88 */ NNSSndArcSymbol *mSymbol;
    /* 8c */ NNSSndArcInfo *mInfo;
} NNSSndArc;

// A mutex (0x14 bytes in this game): the word the wait functions take as a u16 pointer at 0, the holder, the lock count
// and the links into the mutex queue of the holder thread.
typedef struct OSMutex {
    /* 00 */ u16 mQueue;
    /* 02 */ u8 pad_02[2];
    /* 04 */ OSThread *mHolder;
    /* 08 */ u32 mLockCount;
    /* 0c */ struct OSMutex *mNext;
    /* 10 */ struct OSMutex *mPrev;
} OSMutex;

// Head and tail of the mutexes a thread holds.
typedef struct OSMutexQueue {
    /* 00 */ OSMutex *mHead;
    /* 04 */ OSMutex *mTail;
} OSMutexQueue;

struct OSThread {
    /* 00 */ u32 mCpsr;
    /* 04 */ u32 mR0;
    /* 08 */ u32 mR1;
    /* 0c */ u32 mR2;
    /* 10 */ u32 mR3;
    /* 14 */ u32 mR4;
    /* 18 */ u32 mR5;
    /* 1c */ u32 mR6;
    /* 20 */ u32 mR7;
    /* 24 */ u32 mR8;
    /* 28 */ u32 mR9;
    /* 2c */ u32 mR10;
    /* 30 */ u32 mR11;
    /* 34 */ u32 mR12;
    /* 38 */ u8 *mSp;
    /* 3c */ void (*mLr)(void);
    /* 40 */ u32 mPcPlus4;
    /* 44 */ u8 *mSpSvc;
    /* 48 */ u8 mCpContext[0x1c];
    /* 64 */ u32 mState;
    /* 68 */ OSThread *mNext;
    /* 6c */ u32 mId;
    /* 70 */ u32 mPriority;
    /* 74 */ u32 mProfiler;
    /* 78 */ u16 *mQueue;
    /* 7c */ OSMutexQueue mMutexQueue;
    /* 84 */ u8 *mStackBottom;
    /* 88 */ u8 *mStackTop;
    /* 8c */ u32 mStackWarningOffset;
    /* 90 */ u16 mUnk_90;
    /* 92 */ u8 pad_92[10];
    /* 9c */ OSThreadQueue mJoinQueue;
    /* a4 */ u8 mSpecific[0xc];
    /* b0 */ u32 mAlarmForSleep;
    /* b4 */ void (*mDestructor)(u32);
    /* b8 */ u32 mUnk_b8;
    /* bc */ u32 mUnk_bc;
};

#define TEX_PATTERN_KEEP_PALETTE 0xff
#define JOINT_ANIM_BLEND_FRAMES 0x1
#define JOINT_ANIM_WRAP_AROUND 0x2
#define NODE_DATA_MOVE_OMITTED 0x1
#define NODE_DATA_ROT_OMITTED 0x2
#define NODE_DATA_ROT_TWO_VALUES 0x8
#define NODE_DATA_ROT_FIXED_INDEX_MASK 0xf0
#define NODE_DATA_ROT_FIXED_NEGATIVE 0x100
#define NODE_DATA_ROT_FLIP_SECOND 0x200
#define NODE_DATA_ROT_FLIP_FIRST 0x400
#define JOINT_RESULT_NO_SCALE 0x1
#define JOINT_RESULT_NO_ROT 0x2
#define JOINT_RESULT_NO_MOVE 0x4
#define JOINT_RESULT_NO_SCALE_EX0 0x8
#define JOINT_RESULT_NO_SCALE_EX1 0x10
#define JOINT_RESULT_NO_SCALE_BOTH_EX 0x18
#define JOINT_RESULT_NO_SRT 0x7
#define JOINT_RESULT_EX0_PARENT_INVERSE 0x20
#define MODEL_ANIM_PRIORITY_INITIAL 0x7f
#define RENDER_STATE_NODE_VISIBLE 0x1
#define RENDER_STATE_NO_ALPHA 0x2
#define RENDER_STATE_NODE_SET 0x4
#define RENDER_STATE_MATERIAL_SET 0x8
#define RENDER_STATE_NODE_DESC_SET 0x10
#define RENDER_STATE_DONE 0x20
#define RENDER_STATE_SKIP_COMMAND 0x40
#define RENDER_STATE_RECORD 0x80
#define RENDER_STATE_NO_GE_COMMANDS 0x100
#define RENDER_STATE_SKIP_DRAW 0x200
#define RENDER_STATE_SKIP_MATRIX 0x400
#define RENDER_OBJ_RECORD 0x1
#define RENDER_OBJ_NO_GE_COMMANDS 0x2
#define RENDER_OBJ_SKIP_DRAW 0x4
#define RENDER_OBJ_SKIP_MATRIX 0x8
#define RENDER_OBJ_HINTS_STALE 0x10
#define MAT_RESULT_TEX_UNIT_SCALE 0x1
#define MAT_RESULT_TEX_NO_ROTATION 0x2
#define MAT_RESULT_TEX_NO_TRANSLATION 0x4
#define MAT_RESULT_TEX_MATRIX_SET 0x8
#define MAT_RESULT_TEX_MATRIX_MULTIPLY 0x10
#define MAT_RESULT_CLEAR_ALPHA 0x20
#define RENDER_CALLBACK_SLOT_COUNT 0x20
#define VIEWPORT_WHOLE_SCREEN 0xbfff0000
#define TARGET_MATRIX_POS_VEC 2
#define TARGET_MATRIX_TEXTURE 3
#define RENDER_GLOBALS_APPLY_BASE_CAMERA 0x1
#define RENDER_GLOBALS_APPLY_CAMERA 0x2
#define RENDER_GLOBALS_INV_CAMERA_CACHED 0x8
#define RENDER_GLOBALS_SRT_CAMERA_CACHED 0x80
#define RENDER_GLOBALS_BASE_CACHE_BITS 0xa4
#define NAME_TABLE_SCAN_BELOW_COUNT 0x10
#define DICT_ENTRY(T, entries, idx) ((T *) ((entries)->mData + (entries)->mSizeUnit * (idx)))
#define DICT_ENTRY_NAME(entries, idx) ((const u32 *) ((const u8 *) (entries) + (entries)->mOfsName + (idx) * 16))
#define MATERIAL_HAS_TEX_MATRIX 0x1
#define MATERIAL_TEX_SCALE_OMITTED 0x2
#define MATERIAL_TEX_ROT_OMITTED 0x4
#define MATERIAL_TEX_MOVE_OMITTED 0x8
#define MATERIAL_DROP_ALPHA 0x20
#define MATERIAL_HAS_EXTRA_MATRIX 0x2000
#define MATERIAL_POLY_ALPHA_MASK 0x1f0000
#define MATERIAL_POLY_FOG_BIT 0x8000
#define MATERIAL_POLY_TRANSLUCENT_DEPTH_BIT 0x800
#define MATERIAL_POLY_CULL_MASK 0xc0
#define MATERIAL_POLY_ID_MASK 0x3f000000
#define TEX_PARAM_FORMAT_MASK 0x1c000000
#define TEX_PARAM_FORMAT_COMPRESSED 0x14000000
#define TEX_PARAM_KEEP_MASK 0xc00f0000
#define TEXCOORD_SOURCE_MASK 0xc0000000
#define TEXCOORD_SOURCE_MODEL 0x40000000
#define TEXCOORD_SOURCE_ENVIRONMENT 0x80000000
#define TEXCOORD_SOURCE_PROJECTION 0xc0000000
#define TEX_SIZE_FIELD_MASK 0x7ff
#define TEX_SIZE_HEIGHT_MASK 0x3ff800
#define VRAM_HANDLE_OFFSET_MASK 0xffff
#define FILE_SIGNATURE_MODEL 0x30444d42
#define FILE_SIGNATURE_TEXTURE 0x30585442
#define FILE_SIGNATURE_VISIBILITY_ANIM 0x30415642
#define FILE_SIGNATURE_MATERIAL_COLOR_ANIM 0x30414d42
#define FILE_SIGNATURE_JOINT_ANIM 0x30414342
#define FILE_SIGNATURE_TEXTURE_SRT_ANIM 0x30415442
#define FILE_SIGNATURE_TEXTURE_PATTERN_ANIM 0x30505442
#define RES_BLOCK_SIGNATURE_MODEL_SET 0x304c444d
#define TEXTURE_FILE_TAG_WORD 0x30585442
#define RENDER_COMMAND_VECTOR_LENGTH 0x20
#define NODE_FLAG_MOVE_OMITTED 0x1
#define JOINT_RESULT_BIT_NO_MOVE 0x4
#define POLYATTR_FOG_BIT 0x8000

#ifdef __cplusplus
extern "C" {
#endif

void FatDisposeCallback(void *mem, u32 size, void *data1, u32 data2);

#ifdef __cplusplus
}
#endif
