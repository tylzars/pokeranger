#pragma once

#include "types.h"
#include "string_length_count.h"
#include "thread_and_mutex_types.h"

typedef int (*FileReadFunc)(s32 fileHandle, u8 *buffer, u32 *countPtr);

typedef int (*FileWriteFunc)(s32 fileHandle, const u8 *buffer, const u32 *countPtr, u32 lastArg);

typedef int (*FileCloseFunc)(void);

// A C stdio stream: mode bits, the buffer and its position, and mWriteFunc which writes it out.
typedef struct FILE {
    /* 00 */ u32 mWriteFuncFirstArg;
    /* 04 */ u32 mUnk_04_0 : 2;
    /* 04 */ u32 mWriteMode : 3;
    /* 04 */ u32 mBufferMode : 2;
    /* 04 */ u32 mKind : 3;
    /* 04 */ u32 mWideMode : 2;
    /* 04 */ u32 mNoNewlineConversion : 1;
    /* 04 */ u32 mUnk_04_13 : 19;
    /* 08 */ u32 mWriteState : 3;
    /* 08 */ u32 mUnk_08_3 : 29;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mFailed;
    /* 0e */ u8 mUnk_0e[10];
    /* 18 */ u32 mPosition;
    /* 1c */ u8 *mBuffer;
    /* 20 */ u32 mBufferSize;
    /* 24 */ u8 *mBufferNext;
    /* 28 */ u32 mBufferRemaining;
    /* 2c */ u32 mPositionMask;
    /* 30 */ u32 mUnk_30;
    /* 34 */ u32 mBufferStartPosition;
    /* 38 */ u32 mUnk_38;
    /* 3c */ FileReadFunc mUnk_3c;
    /* 40 */ FileWriteFunc mWriteFunc;
    /* 44 */ FileCloseFunc mUnk_44;
    /* 48 */ u32 mWriteFuncLastArg;
} FILE;

#define FILE_MODE_READ 0x1
#define FILE_MODE_WRITE 0x2
#define FILE_BUFFER_MODE_NONE 0
#define FILE_BUFFER_MODE_LINE 1
#define FILE_BUFFER_MODE_FULL 2
#define FILE_KIND_WITH_WRITE_HOOK 2
#define FILE_STATE_IDLE 0
#define FILE_STATE_WRITING 1
#define FILE_STATE_READING 2
#define FILE_STATE_READING_EXTRA_FIRST 3
#define SCAN_OP_READ 0
#define SCAN_OP_UNREAD 1
#define SCAN_OP_AT_END 2
#define SCAN_INT_STATE_READ_SIGN 0x1
#define SCAN_INT_STATE_AFTER_SIGN 0x2
#define SCAN_INT_STATE_CHECK_RADIX_MARK 0x4
#define SCAN_INT_STATE_FIRST_DIGIT 0x8
#define SCAN_INT_STATE_DIGITS 0x10
#define SCAN_INT_STATE_ENDED 0x20
#define SCAN_INT_STATE_FAILED 0x40
#define SCAN_INT_STATES_STOPPED 0x60
#define SCAN_INT_STATES_VALID 0x34
#define SCAN_DOUBLE_STATE_READ_SIGN 0x1
#define SCAN_DOUBLE_STATE_START_NUMBER 0x2
#define SCAN_DOUBLE_STATE_LEADING_ZEROS 0x4
#define SCAN_DOUBLE_STATE_INT_DIGITS 0x8
#define SCAN_DOUBLE_STATE_POINT_FIRST 0x10
#define SCAN_DOUBLE_STATE_FRACTION_DIGITS 0x20
#define SCAN_DOUBLE_STATE_EXPONENT_MARK 0x40
#define SCAN_DOUBLE_STATE_EXPONENT_SIGN 0x80
#define SCAN_DOUBLE_STATE_EXPONENT_FIRST 0x100
#define SCAN_DOUBLE_STATE_EXPONENT_ZEROS 0x200
#define SCAN_DOUBLE_STATE_EXPONENT_DIGITS 0x400
#define SCAN_DOUBLE_STATE_DONE 0x800
#define SCAN_DOUBLE_STATE_FAILED 0x1000
#define SCAN_DOUBLE_STATE_NAN 0x2000
#define SCAN_DOUBLE_STATE_INFINITY 0x4000
#define SCAN_DOUBLE_STATE_HEX 0x8000
#define SCAN_DOUBLE_STATES_STOPPED 0x1800
#define SCAN_DOUBLE_STATES_VALID_END 0xe2c
#define SCAN_HEX_STATE_START 0x1
#define SCAN_HEX_STATE_LEADING_ZEROS 0x2
#define SCAN_HEX_STATE_INT_DIGITS 0x4
#define SCAN_HEX_STATE_FRACTION_DIGITS 0x8
#define SCAN_HEX_STATE_EXPONENT_MARK 0x10
#define SCAN_HEX_STATE_EXPONENT_SIGN 0x20
#define SCAN_HEX_STATE_EXPONENT_FIRST 0x40
#define SCAN_HEX_STATE_EXPONENT_ZEROS 0x80
#define SCAN_HEX_STATE_EXPONENT_DIGITS 0x100
#define SCAN_HEX_STATES_VALID_END 0x18e
#define SCAN_DOUBLE_MAX_DIGITS 20

typedef struct FileLock {
    /* 00 */ OSMutex mMutex;
    /* 14 */ u8 pad_14[4];
} FileLock;

typedef struct LocaleTime {
    /* 00 */ char *mAmPm;
    /* 04 */ char *mDateTime;
    /* 08 */ char *mTime12;
    /* 0c */ char *mDate;
    /* 10 */ char *mTime;
    /* 14 */ char *mDayNames;
    /* 18 */ char *mMonthNames;
    /* 1c */ char *mUnk_1c;
} LocaleTime;

typedef struct LocaleCollate {
    /* 00 */ s32 mFirst;
    /* 04 */ s32 mCharCount;
    /* 08 */ void *mUnk_08;
    /* 0c */ u16 *mOrder;
} LocaleCollate;

typedef struct EncodingTable {
    /* 00 */ s32 (*mToWide)(u16 *a, const u8 *b, u32 c);
    /* 04 */ int (*mFromWide)(char *dst, u16 wc);
} EncodingTable;

typedef struct LocaleTables {
    /* 00 */ LocaleTime *mTime;
    /* 04 */ LocaleCollate *mSort;
    /* 08 */ EncodingTable *mEncoding;
} LocaleTables;

#ifdef __cplusplus
extern "C" {
#endif

void FileResetBuffer(FILE *stream);
s32 FileFlushBuffer(FILE *file, u32 *written);
void ConvertNewlinesNop(u8 *buffer, u32 *remaining);
u32 FwriteBody(const u8 *source, u32 size, u32 count, FILE *file);
u32 fwrite(const void *source, u32 size, u32 count, FILE *file);
s32 fflush(FILE *file);
s32 wcstombs(char *dest, const u16 *source, size_t limit);
u32 WideCharToBytes(char *dest, u16 wide);

#ifdef __cplusplus
}
#endif

extern FileLock gLockMutexes[];
extern FILE gStdioFiles[3];
