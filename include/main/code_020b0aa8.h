#pragma once

#include "types.h"
#include "code_020b7f44.h"

// Bytes of signature in front of the entry table
#define SIGNATURE_SIZE 0x80
struct Unk020b0aa8A {
    /* 00 */ u8 *mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk020b0aa8B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0xc];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 pad_18[0x10];
};

BOOL VerifySignature(u8 *data, s32 size, u8 *signature);
void FreeSignatureWork(void *block);
void *AllocSignatureWork(u32 size);
s32 func_020b0b0c(Unk020b0aa8A *archive);
u16 *func_020b0b28(Unk020b0aa8A *archive);
const char *func_020b0b3c(Unk020b0aa8A *archive, s32 index);
u8 *func_020b0b58(Unk020b0aa8A *archive, s32 index);
s32 func_020b0b78(Unk020b0aa8A *archive, s32 index);
s32 func_020b0bb0(Unk020b0aa8A *archive);
void func_020b0bdc(Unk020b0aa8A *archive, u8 *data, s32 size);
