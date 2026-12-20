#include "main/code_020297c0.h"
#include "main/code_02029ab4.h"
#include "main/code_02095b54.h"
#include "main/code_02095d20.h"
#include "main/code_0202a360.h"
#include "main/code_02095df8.h"
#include "main/code_020961bc.h"
#include "main/code_0201dba4.h"

#pragma thumb off

void func_02029908(Unk020295fc *a, s32 b, u32 c, s32 d) {
    a->mUnk_28 |= 0x80;
    a->mUnk_1c = b;
    if (a->mUnk_20 != 0) {
        if ((a->mUnk_28 & 0x100) == 0) {
            if (func_0202a3a8(a) == 0) {
                if (a->mUnk_20 != 0) {
                    func_02095d20((Unk02095d20 *) a->mUnk_20);
                }
            }
            a->mUnk_20 = 0;
        }
    }
    if (a->mUnk_20 == 0) {
        if ((a->mUnk_28 & 0x40) == 0) {
            a->mUnk_20 = (Unk020295fcH *) func_02095b9c((Unk02095b54 *) ((u8 *) data_020f197c + 0x418),
                                                        ((Unk020295fcE *) a->mUnk_1c)->mUnk_08->mUnk_04, 0x20);
        } else {
            a->mUnk_20 = (Unk020295fcH *) func_02095b9c((Unk02095b54 *) ((u8 *) data_020f197c + 0x418),
                                                        ((Unk020295fcE *) a->mUnk_1c)->mUnk_04->mUnk_04 << 5, 0x20);
        }
    }
    if (d != 0) {
        func_02029be8((Unk02029ab4 *) a, ((Unk020295fcE *) a->mUnk_1c)->mUnk_08->mUnk_00,
                      ((Unk020295fcE *) a->mUnk_1c)->mUnk_08->mUnk_04);
    }
    if (a->mUnk_24 != 0) {
        if ((a->mUnk_28 & 0x200) == 0) {
            if (func_0202a360(a) == 0) {
                if (a->mUnk_24 != 0) {
                    func_020961bc((Unk020961bc *) a->mUnk_24);
                }
            }
            a->mUnk_24 = 0;
        }
    }
    if (a->mUnk_24 == 0) {
        if (c == 0) {
            c = ((Unk020295fcE *) a->mUnk_1c)->mUnk_0c->mUnk_04;
        } else {
            c <<= 5;
        }
        a->mUnk_24 =
            (Unk020295fcB *) func_02095e3c((Unk02095df8 *) ((u8 *) data_020f197c + 0x3c3c),
                                           (signed char *) ((Unk020295fcE *) a->mUnk_1c)->mUnk_0c->mUnk_00, 0x10, c);
    }
    if (d != 0) {
        func_02029b14((Unk02029ab4 *) a, ((Unk020295fcE *) a->mUnk_1c)->mUnk_0c->mUnk_00, (u16) c);
    }
}

void func_020297c0(Unk020295fc *a, s32 b, u32 c, s32 d) {
    a->mUnk_28 |= 0x80;
    a->mUnk_1c = b;
    if (a->mUnk_20 != 0) {
        if (a->mUnk_20 != 0) {
            func_02095d20((Unk02095d20 *) a->mUnk_20);
        }
    }
    if ((a->mUnk_28 & 0x40) == 0) {
        a->mUnk_20 = (Unk020295fcH *) func_02095b9c((Unk02095b54 *) ((u8 *) data_020f1984 + 0x418),
                                                    ((Unk020295fcE *) a->mUnk_1c)->mUnk_08->mUnk_04, 0x20);
    } else {
        a->mUnk_20 = (Unk020295fcH *) func_02095b9c((Unk02095b54 *) ((u8 *) data_020f1984 + 0x418),
                                                    ((Unk020295fcE *) a->mUnk_1c)->mUnk_04->mUnk_04 << 5, 0x20);
    }
    if (d != 0) {
        func_02029b74((Unk02029ab4 *) a, ((Unk020295fcE *) a->mUnk_1c)->mUnk_08->mUnk_00,
                      ((Unk020295fcE *) a->mUnk_1c)->mUnk_08->mUnk_04);
    }
    if (a->mUnk_24 != 0) {
        if (a->mUnk_24 != 0) {
            func_020961bc((Unk020961bc *) a->mUnk_24);
        }
    }
    if (c == 0) {
        c = ((Unk020295fcE *) a->mUnk_1c)->mUnk_0c->mUnk_04;
    } else {
        c <<= 5;
    }
    a->mUnk_24 =
        (Unk020295fcB *) func_02095e3c((Unk02095df8 *) ((u8 *) data_020f1984 + 0x3c3c),
                                       (signed char *) ((Unk020295fcE *) a->mUnk_1c)->mUnk_0c->mUnk_00, 0x10, c);
    if (d != 0) {
        func_02029ab4((Unk02029ab4 *) a, ((Unk020295fcE *) a->mUnk_1c)->mUnk_0c->mUnk_00, (u16) c);
    }
}
