#include "main/code_020b0aa8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"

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

void func_020b0bdc(Unk020b0aa8A *archive, u8 *data, s32 size) {
    archive->mUnk_00 = data;
    archive->mUnk_04 = size;
}

s32 func_020b0bb0(Unk020b0aa8A *archive) {
    Unk020b0aa8B *entry = (Unk020b0aa8B *) (archive->mUnk_00 + SIGNATURE_SIZE);
    s32 i = 0;
    for (; entry->mUnk_00 != 0;) {
        entry++;
        i++;
    }
    return i - 1;
}

s32 func_020b0b78(Unk020b0aa8A *archive, s32 index) {
    Unk020b0aa8B *table = (Unk020b0aa8B *) (archive->mUnk_00 + SIGNATURE_SIZE);
    Unk020b0aa8B *entry = &table[index + 1];
    s32 nextOffset = entry[1].mUnk_00;
    if (nextOffset == 0) {
        return archive->mUnk_04 - entry->mUnk_00 - SIGNATURE_SIZE;
    }
    return nextOffset - entry->mUnk_00;
}

u8 *func_020b0b58(Unk020b0aa8A *archive, s32 index) {
    Unk020b0aa8B *table = (Unk020b0aa8B *) (archive->mUnk_00 + SIGNATURE_SIZE);
    s32 offset = table[index + 1].mUnk_00;
    return (u8 *) offset + (s32) table;
}

const char *func_020b0b3c(Unk020b0aa8A *archive, s32 index) {
    Unk020b0aa8B *table = (Unk020b0aa8B *) (archive->mUnk_00 + SIGNATURE_SIZE);
    return (const char *) &table[index + 1].pad_04[0];
}

u16 *func_020b0b28(Unk020b0aa8A *archive) {
    u8 *table = archive->mUnk_00 + SIGNATURE_SIZE;
    return (u16 *) (table + *(s32 *) table);
}

s32 func_020b0b0c(Unk020b0aa8A *archive) {
    return VerifySignature(archive->mUnk_00 + SIGNATURE_SIZE, archive->mUnk_04 - SIGNATURE_SIZE, archive->mUnk_00);
}

void *AllocSignatureWork(u32 size) {
    return func_020b20e8(size);
}

void FreeSignatureWork(void *block) {
    func_020b20b0(block);
}

BOOL VerifySignature(u8 *data, s32 size, u8 *signature) {
    func_020b7f44(AllocSignatureWork, FreeSignatureWork);
    return func_020b7ff0(data, size, signature, (u8 *) gSignatureKey) != 0;
}
