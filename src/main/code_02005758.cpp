#include "main/code_02005758.h"
#include "main/code_02002708.h"
#include "main/code_02006e80.h"
#include "main/code_02002e6c.h"
#include "main/code_02064440.h"
#include "main/code_02064f60.h"
#include "main/code_0206be10.h"
#include "main/code_020b6480.h"
#include "main/code_02046e18.h"
#include "main/code_02005c60.h"
#include "main/code_020074ec.h"

#pragma thumb on

inline UnkStruct_02005c68::~UnkStruct_02005c68() {}

Unk02003260A *func_02005824(Unk02003260A *a) {
    *(void **) a = data_020e434c;
    a->mUnk_08 = (u32) data_020e44f0;
    a->mUnk_2b8 = (u32) data_020e4508;
    a->mUnk_344 = (u32) data_020e4530;
    if (a->mUnk_2f8) {
        func_0206be10((Unk020698d4 *) ((u8 *) a->mUnk_2f8 + 0x19b0), (s32) a);
    }
    func_02002e6c(data_020f1884, a);
    func_02002708(data_020f1884, (Unk02002708 *) a);
    func_020039e0(data_020f1884, a);
    func_02003a20(data_020f1884, a);
    func_02064440((Unk0206450cB *) &a->mUnk_45c);
    ((UnkStruct_02005c68 *) &a->mUnk_344)->UnkStruct_02005c68::~UnkStruct_02005c68();
    func_02064f60((UnkStruct_02064f60 *) &a->mUnk_2b8);
    a->mUnk_08 = (u32) data_020e4b90;
    func_020b6480(&a->mUnk_94);
    func_020b6480(&a->mUnk_44);
    ((UnkStruct_020074ec *) &a->mUnk_08)->UnkStruct_020074ec::~UnkStruct_020074ec();
    *(void **) a = data_020e48ec;
    a->mUnk_04 = 0;
    return a;
}

Unk02003260A *func_02005758(Unk02003260A *a) {
    *(void **) a = data_020e434c;
    a->mUnk_08 = (u32) data_020e44f0;
    a->mUnk_2b8 = (u32) data_020e4508;
    a->mUnk_344 = (u32) data_020e4530;
    if (a->mUnk_2f8) {
        func_0206be10((Unk020698d4 *) ((u8 *) a->mUnk_2f8 + 0x19b0), (s32) a);
    }
    func_02002e6c(data_020f1884, a);
    func_02002708(data_020f1884, (Unk02002708 *) a);
    func_020039e0(data_020f1884, a);
    func_02003a20(data_020f1884, a);
    func_02064440((Unk0206450cB *) &a->mUnk_45c);
    ((UnkStruct_02005c68 *) &a->mUnk_344)->UnkStruct_02005c68::~UnkStruct_02005c68();
    func_02064f60((UnkStruct_02064f60 *) &a->mUnk_2b8);
    a->mUnk_08 = (u32) data_020e4b90;
    func_020b6480(&a->mUnk_94);
    func_020b6480(&a->mUnk_44);
    ((UnkStruct_020074ec *) &a->mUnk_08)->UnkStruct_020074ec::~UnkStruct_020074ec();
    *(void **) a = data_020e48ec;
    a->mUnk_04 = 0;
    return a;
}
