#include "main/code_0208ee74.h"
#include "main/code_020878ac.h"
#include "main/code_02006e80.h"
#include "main/code_02095df8.h"
#include "main/code_0208f878.h"
#include "code_020c5034.h"
#include "code_020c4fd4.h"
#include "main/code_020b6714.h"
#include "main/code_0201dba4.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208fbf8.h"
#include "main/code_020961bc.h"
#include "main/code_02003260.h"

#pragma thumb on

UnkStruct_0208eebc::UnkStruct_0208eebc(u16 a, s32 b) {
    s32 i;
    s32 j;
    mUnk_40 = 0;
    mUnk_44 = 0;
    mUnk_6c = 0;
    for (i = 0; i < 9; i++) {
        mUnk_48[i] = 0;
    }
    for (j = 0; j < b; j++) {
        UnkStruct_0208fbf8 *p = new UnkStruct_0208fbf8(a);
        mUnk_48[j] = (UnkStruct_0208802cD *) p;
    }
    if (mUnk_40 == 0) {
        for (i = 0; i < 16; i++) {
            mUnk_00[i] = 0x2529;
        }
        if ((a & 0x20) != 0) {
            mUnk_40 = (Unk0208e938B *) func_02095e3c((Unk02095df8 *) ((u8 *) data_020f1984 + 0x3c3c),
                                                     (signed char *) this, 16, 32);
            DC_FlushRange(this, 32);
            func_020b6674(data_020f5008, 0x68, (s32) this, mUnk_40->mUnk_04->mUnk_00->mUnk_00, 32);
        } else {
            mUnk_40 = (Unk0208e938B *) func_02095e3c((Unk02095df8 *) ((u8 *) data_020f197c + 0x3c3c),
                                                     (signed char *) this, 16, 32);
            DC_FlushRange(this, 32);
            func_020b6674(data_020f5008, 0x37, (s32) this, mUnk_40->mUnk_04->mUnk_00->mUnk_00, 32);
        }
    }
    if (mUnk_44 == 0) {
        for (i = 0; i < 16; i++) {
            mUnk_20[i] = 0x7fff;
        }
        if ((a & 0x20) != 0) {
            mUnk_44 = (Unk0208e938B *) func_02095e3c((Unk02095df8 *) ((u8 *) data_020f1984 + 0x3c3c),
                                                     (signed char *) mUnk_20, 16, 32);
            DC_FlushRange(mUnk_20, 32);
            func_020b6674(data_020f5008, 0x68, (s32) mUnk_20, mUnk_44->mUnk_04->mUnk_00->mUnk_00, 32);
        } else {
            mUnk_44 = (Unk0208e938B *) func_02095e3c((Unk02095df8 *) ((u8 *) data_020f197c + 0x3c3c),
                                                     (signed char *) mUnk_20, 16, 32);
            DC_FlushRange(mUnk_20, 32);
            func_020b6674(data_020f5008, 0x37, (s32) mUnk_20, mUnk_44->mUnk_04->mUnk_00->mUnk_00, 32);
        }
    }
    for (i = 0; i < 9; i++) {
        if (mUnk_48[i] != 0) {
            func_0208f878((Unk0208f878 *) mUnk_48[i], 1);
        }
    }
}
#pragma thumb off

#pragma thumb on

UnkStruct_0208eebc::~UnkStruct_0208eebc() {
    s32 i;
    if (mUnk_40 != 0) {
        if (mUnk_40 != 0) {
            func_020961bc((Unk020961bc *) mUnk_40);
        }
    }
    if (mUnk_44 != 0) {
        if (mUnk_44 != 0) {
            func_020961bc((Unk020961bc *) mUnk_44);
        }
    }
    for (i = 0; i < 9; i++) {
        UnkStruct_0208fbf8 *p = (UnkStruct_0208fbf8 *) mUnk_48[i];
        if (p != 0) {
            if (p != 0) {
                p->~UnkStruct_0208fbf8();
                ::operator delete(p);
            }
        }
    }
}
#pragma thumb off
