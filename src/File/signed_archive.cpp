#include "File/signed_archive.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"

#pragma thumb off

// Key the signature of a signed archive is checked with
static const u8 gSignatureKey[128] = {
    0xde, 0x9f, 0xd5, 0x31, 0x99, 0x62, 0x58, 0x33, 0x70, 0x9c, 0xec, 0x94, 0xc8, 0x44, 0x32, 0x8e, 0x7c, 0xe4, 0x2d,
    0xd7, 0x1f, 0x90, 0xb8, 0xb1, 0x92, 0x09, 0xf2, 0x4a, 0x5f, 0x04, 0x1c, 0x6b, 0x65, 0x25, 0x53, 0x24, 0x10, 0xfa,
    0xd2, 0x2d, 0x83, 0x08, 0x82, 0x98, 0x3a, 0x13, 0xc2, 0x0d, 0xea, 0x3b, 0xa6, 0xaa, 0xb5, 0x22, 0xa6, 0x3b, 0xff,
    0xfc, 0x56, 0x1d, 0x65, 0x92, 0x08, 0xd9, 0x24, 0x15, 0x3a, 0x6c, 0x67, 0x0d, 0x7e, 0x60, 0x20, 0x75, 0x0c, 0xbc,
    0xbe, 0x25, 0x1f, 0xc5, 0xcb, 0xbe, 0x77, 0xd6, 0x63, 0xe7, 0xdc, 0x55, 0xc5, 0x78, 0x85, 0x69, 0x2e, 0x99, 0x51,
    0xf4, 0xaf, 0x2e, 0xf8, 0xde, 0x9b, 0xe0, 0xf6, 0xa7, 0x87, 0x1a, 0x6a, 0x30, 0xd1, 0xda, 0x15, 0x8c, 0xfd, 0x7d,
    0xd4, 0xf3, 0x09, 0xad, 0x18, 0x4a, 0x60, 0x44, 0x36, 0x3d, 0xa4, 0xbc, 0x5e, 0x5d,
};

void SetSignedArchive(SignedArchive *archive, u8 *data, s32 size) {
    archive->mData = data;
    archive->mSize = size;
}

s32 CountArchiveEntries(SignedArchive *archive) {
    ArchiveEntry *entry = (ArchiveEntry *) (archive->mData + SIGNATURE_SIZE);
    s32 i = 0;
    for (; entry->mOffset != 0;) {
        entry++;
        i++;
    }
    return i - 1;
}

s32 GetArchiveEntrySize(SignedArchive *archive, s32 index) {
    ArchiveEntry *table = (ArchiveEntry *) (archive->mData + SIGNATURE_SIZE);
    ArchiveEntry *entry = &table[index + 1];
    s32 nextOffset = entry[1].mOffset;
    if (nextOffset == 0) {
        return archive->mSize - entry->mOffset - SIGNATURE_SIZE;
    }
    return nextOffset - entry->mOffset;
}

u8 *GetArchiveEntryData(SignedArchive *archive, s32 index) {
    ArchiveEntry *table = (ArchiveEntry *) (archive->mData + SIGNATURE_SIZE);
    s32 offset = table[index + 1].mOffset;
    return (u8 *) offset + (s32) table;
}

const char *GetArchiveEntryName(SignedArchive *archive, s32 index) {
    ArchiveEntry *table = (ArchiveEntry *) (archive->mData + SIGNATURE_SIZE);
    return table[index + 1].mName;
}

u16 *GetArchiveText(SignedArchive *archive) {
    u8 *table = archive->mData + SIGNATURE_SIZE;
    return (u16 *) (table + *(s32 *) table);
}

BOOL VerifySignedArchive(SignedArchive *archive) {
    return VerifySignature(archive->mData + SIGNATURE_SIZE, archive->mSize - SIGNATURE_SIZE, archive->mData);
}

void *AllocSignatureWork(u32 size) {
    return AllocBlock(size);
}

void FreeSignatureWork(void *block) {
    FreeBlock(block);
}

BOOL VerifySignature(u8 *data, s32 size, u8 *signature) {
    SetSignatureWorkAllocator(AllocSignatureWork, FreeSignatureWork);
    return DoesSignatureMatchData(data, size, signature, gSignatureKey) != 0;
}
