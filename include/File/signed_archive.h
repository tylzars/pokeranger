#pragma once

#include "types.h"
#include "signature_verification.h"

// Bytes of signature in front of the entry table
#define SIGNATURE_SIZE 0x80
struct SignedArchive {
    /* 00 */ u8 *mData;
    /* 04 */ s32 mSize;
};

struct ArchiveEntry {
    /* 00 */ s32 mOffset;
    /* 04 */ char mName[0xc];
    /* 10 */ s32 mDataFileOffset;
    /* 14 */ s32 mDataFileSize;
    /* 18 */ u8 pad_18[0x10];
};

BOOL VerifySignature(u8 *data, s32 size, u8 *signature);
void FreeSignatureWork(void *block);
void *AllocSignatureWork(u32 size);
BOOL VerifySignedArchive(SignedArchive *archive);
u16 *GetArchiveText(SignedArchive *archive);
const char *GetArchiveEntryName(SignedArchive *archive, s32 index);
u8 *GetArchiveEntryData(SignedArchive *archive, s32 index);
s32 GetArchiveEntrySize(SignedArchive *archive, s32 index);
s32 CountArchiveEntries(SignedArchive *archive);
void SetSignedArchive(SignedArchive *archive, u8 *data, s32 size);
