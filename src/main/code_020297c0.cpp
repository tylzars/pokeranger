#include "main/code_020297c0.h"
#include "main/code_02029ab4.h"
#include "main/code_02095b14.h"
#include "main/code_0202a360.h"
#include "main/code_02095d48.h"
#include "main/code_0201dba4.h"

#pragma thumb off

void SetMainObjDesc(Obj *obj, s32 desc, u32 paletteCount, s32 upload) {
    obj->mUnk_28 |= 0x80;
    obj->mUnk_1c = desc;
    if (obj->mUnk_20 != NULL) {
        if ((obj->mUnk_28 & 0x100) == 0) {
            if (func_0202a3a8(obj) == 0) {
                if (obj->mUnk_20 != NULL) {
                    func_02095d20((Unk02095d20 *) obj->mUnk_20);
                }
            }
            obj->mUnk_20 = NULL;
        }
    }
    if (obj->mUnk_20 == NULL) {
        if ((obj->mUnk_28 & 0x40) == 0) {
            obj->mUnk_20 = (Unk020295fcH *) func_02095b9c((Unk02095b54 *) ((u8 *) data_020f197c + 0x418),
                                                          ((Unk020295fcE *) obj->mUnk_1c)->mChars->mSize, 0x20);
        } else {
            obj->mUnk_20 = (Unk020295fcH *) func_02095b9c((Unk02095b54 *) ((u8 *) data_020f197c + 0x418),
                                                          ((Unk020295fcE *) obj->mUnk_1c)->mFrames->mSize << 5, 0x20);
        }
    }
    if (upload != 0) {
        func_02029be8((Unk02029ab4 *) obj, ((Unk020295fcE *) obj->mUnk_1c)->mChars->mData,
                      ((Unk020295fcE *) obj->mUnk_1c)->mChars->mSize);
    }
    if (obj->mUnk_24 != NULL) {
        if ((obj->mUnk_28 & 0x200) == 0) {
            if (func_0202a360(obj) == 0) {
                if (obj->mUnk_24 != NULL) {
                    func_020961bc((Unk020961bc *) obj->mUnk_24);
                }
            }
            obj->mUnk_24 = NULL;
        }
    }
    if (obj->mUnk_24 == NULL) {
        if (paletteCount == 0) {
            paletteCount = ((Unk020295fcE *) obj->mUnk_1c)->mPalette->mSize;
        } else {
            paletteCount <<= 5;
        }
        obj->mUnk_24 = (Unk020295fcB *) func_02095e3c((Unk02095df8 *) ((u8 *) data_020f197c + 0x3c3c),
                                                      (signed char *) ((Unk020295fcE *) obj->mUnk_1c)->mPalette->mData,
                                                      0x10, paletteCount);
    }
    if (upload != 0) {
        func_02029b14((Unk02029ab4 *) obj, ((Unk020295fcE *) obj->mUnk_1c)->mPalette->mData, (u16) paletteCount);
    }
}

void SetSubObjDesc(Obj *obj, s32 desc, u32 paletteCount, s32 upload) {
    obj->mUnk_28 |= 0x80;
    obj->mUnk_1c = desc;
    if (obj->mUnk_20 != NULL) {
        if (obj->mUnk_20 != NULL) {
            func_02095d20((Unk02095d20 *) obj->mUnk_20);
        }
    }
    if ((obj->mUnk_28 & 0x40) == 0) {
        obj->mUnk_20 = (Unk020295fcH *) func_02095b9c((Unk02095b54 *) ((u8 *) data_020f1984 + 0x418),
                                                      ((Unk020295fcE *) obj->mUnk_1c)->mChars->mSize, 0x20);
    } else {
        obj->mUnk_20 = (Unk020295fcH *) func_02095b9c((Unk02095b54 *) ((u8 *) data_020f1984 + 0x418),
                                                      ((Unk020295fcE *) obj->mUnk_1c)->mFrames->mSize << 5, 0x20);
    }
    if (upload != 0) {
        func_02029b74((Unk02029ab4 *) obj, ((Unk020295fcE *) obj->mUnk_1c)->mChars->mData,
                      ((Unk020295fcE *) obj->mUnk_1c)->mChars->mSize);
    }
    if (obj->mUnk_24 != NULL) {
        if (obj->mUnk_24 != NULL) {
            func_020961bc((Unk020961bc *) obj->mUnk_24);
        }
    }
    if (paletteCount == 0) {
        paletteCount = ((Unk020295fcE *) obj->mUnk_1c)->mPalette->mSize;
    } else {
        paletteCount <<= 5;
    }
    obj->mUnk_24 = (Unk020295fcB *) func_02095e3c((Unk02095df8 *) ((u8 *) data_020f1984 + 0x3c3c),
                                                  (signed char *) ((Unk020295fcE *) obj->mUnk_1c)->mPalette->mData,
                                                  0x10, paletteCount);
    if (upload != 0) {
        func_02029ab4((Unk02029ab4 *) obj, ((Unk020295fcE *) obj->mUnk_1c)->mPalette->mData, (u16) paletteCount);
    }
}
