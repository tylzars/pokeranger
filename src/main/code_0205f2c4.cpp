#include "main/code_0205f2c4.h"
#include "main/code_020db5d8.h"
#include "main/code_0205f778.h"
#include "main/code_0205ed84.h"
#include "main/code_020519cc.h"
#include "main/code_02047210.h"
#include "main/code_020346f0.h"

#pragma thumb on

static Unk0205ed84C data_020e7b4c = {(Unk0205ed84B *) &data_020f44d8, 0, 0, 0};
static Unk0205ed84C *data_020e7b44[2] = {&data_020e7b4c, 0};
static Unk0205ed84H data_020e7b5c = {data_020e7b44, 0, 0, 0};

void func_0205f4e0(Unk020519ccC *a, Unk0205f2c4J *b) {
    func_0205ff30(&a->mUnk_03c4);
    a->mUnk_03c4.mUnk_11 = 0;
    Unk0205f2c4J v = *b;
    a->mUnk_03c4.mUnk_14 = v.mUnk_00;
    a->mUnk_03c4.mUnk_18 = v.mUnk_04;
}

void func_0205f42c(Unk020519ccC *a) {
    if (a->mUnk_0040 == 0) {
        func_02061eec(&a->mUnk_0050);
        func_02061604(&a->mUnk_007c);
        func_02061b0c(&a->mUnk_00a8);
        func_02061b0c(&a->mUnk_00e0);
        func_02061278(&a->mUnk_0118);
        func_020609d0(&a->mUnk_014c);
        func_02060548(&a->mUnk_0208);
        ((MapWeatherSmokeWhite *) &a->mUnk_0244)->vfunc_2();
        ((MapWeatherSmokeWhite *) &a->mUnk_02a4)->vfunc_2();
        ((MapWeatherSmokeWhite *) &a->mUnk_0304)->vfunc_2();
        ((MapWeatherSmokeWhite *) &a->mUnk_0364)->vfunc_2();
        func_02060260(&a->mUnk_03c4);
        func_0205fb94(&a->mUnk_03e4);
        func_0205fed4(&a->mUnk_0408);
        func_02062064(a);
    }
}

void func_0205f37c(Unk020519ccC *a) {
    if (a->mUnk_0040 == 0) {
        func_02061e9c(&a->mUnk_0050);
        func_0206159c(&a->mUnk_007c);
        func_02061b08(&a->mUnk_00a8);
        func_02061b08(&a->mUnk_00e0);
        func_0206118c(&a->mUnk_0118);
        func_02060960(&a->mUnk_014c);
        func_02060500(&a->mUnk_0208);
        ((MapWeatherSmokeWhite *) &a->mUnk_0244)->vfunc_3();
        ((MapWeatherSmokeWhite *) &a->mUnk_02a4)->vfunc_3();
        ((MapWeatherSmokeWhite *) &a->mUnk_0304)->vfunc_3();
        ((MapWeatherSmokeWhite *) &a->mUnk_0364)->vfunc_3();
        func_0206025c(&a->mUnk_03c4);
        func_0205fb54(&a->mUnk_03e4);
        func_0205fe94(&a->mUnk_0408);
    }
}

void func_0205f2cc(Unk020519ccC *a) {
    func_0205ff3c(&a->mUnk_03c4);
    func_0205f9e8(&a->mUnk_03e4);
    ((MapWeatherSmokeWhite *) &a->mUnk_0244)->vfunc_4();
    ((MapWeatherSmokeWhite *) &a->mUnk_02a4)->vfunc_4();
    ((MapWeatherSmokeWhite *) &a->mUnk_0304)->vfunc_4();
    ((MapWeatherSmokeWhite *) &a->mUnk_0364)->vfunc_4();
    if (a->mUnk_0041 == 0) {
        func_02061c34(&a->mUnk_0050);
        func_020613a0(&a->mUnk_007c);
        func_02061718(&a->mUnk_00a8);
        func_02061718(&a->mUnk_00e0);
        func_02061058(&a->mUnk_0118);
        func_020605fc(&a->mUnk_014c);
        func_020602c0(&a->mUnk_0208);
        func_0205fc04(&a->mUnk_0408);
    }
}

Unk0205ed84H *func_0205f2c4() {
    return &data_020e7b5c;
}
