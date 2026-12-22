#include "ov015/code_0210a354.h"
#include "ov015/code_02108400.h"
#include "cpu_copy_fill_2.h"

static u16 data_ov015_0210a828[10];
static u8 data_ov015_0210a83c[0x284];

static ParentParameter data_ov015_0210a7e0
    __attribute__((aligned(32))) = {0, 0, {0, 0}, 0x400131, 0, 1, 9, 0, 0, 0, 200, {0}, 0, 0x40, 0x40};

void func_ov015_0210a648(Unk0210a210 *param_1) {}

ParentParameter *func_ov015_0210a640() {
    return &data_ov015_0210a7e0;
}

u8 *func_ov015_0210a638() {
    return data_ov015_0210a83c;
}

u8 func_ov015_0210a628() {
    return *func_ov015_0210a638();
}

void func_ov015_0210a61c(u8 param_1) {
    *func_ov015_0210a638() = param_1;
}

u8 func_ov015_0210a60c() {
    return *(func_ov015_0210a638() + 1);
}

void func_ov015_0210a600(u8 param_1) {
    *(func_ov015_0210a638() + 1) = param_1;
}

u8 func_ov015_0210a5f0() {
    return *(func_ov015_0210a638() + 2);
}

void func_ov015_0210a5e4(u8 param_1) {
    *(func_ov015_0210a638() + 2) = param_1;
}

u32 func_ov015_0210a5d4() {
    return *(func_ov015_0210a638() + 3);
}

Unk0210a5c4 *func_ov015_0210a5c4() {
    return *(Unk0210a5c4 **) (func_ov015_0210a638() + 0x24);
}

u32 func_ov015_0210a5b4() {
    return *(u32 *) (func_ov015_0210a638() + 0x2c);
}

u32 func_ov015_0210a5a4() {
    return *(u32 *) (func_ov015_0210a638() + 0x30);
}

void *func_ov015_0210a594() {
    return *(void **) (func_ov015_0210a638() + 0x38);
}

void *func_ov015_0210a584() {
    return *(void **) (func_ov015_0210a638() + 0x3c);
}

Unk0210a574 *func_ov015_0210a574() {
    return *(Unk0210a574 **) (func_ov015_0210a638() + 0x28);
}

void func_ov015_0210a568(u16 param_1) {
    *(u16 *) (func_ov015_0210a638() + 0xc) = param_1;
}

u32 func_ov015_0210a558() {
    return *(u32 *) (func_ov015_0210a638() + 0x14);
}

void func_ov015_0210a54c(u32 param_1) {
    *(u32 *) (func_ov015_0210a638() + 0x14) = param_1;
}

void func_ov015_0210a540(u32 param_1) {
    *(u32 *) (func_ov015_0210a638() + 0x18) = param_1;
}

void func_ov015_0210a534(u32 param_1) {
    *(u32 *) (func_ov015_0210a638() + 0x20) = param_1;
}

u8 *func_ov015_0210a524() {
    return func_ov015_0210a638() + 0x90;
}

Unk0210a51c *func_ov015_0210a51c() {
    return (Unk0210a51c *) func_ov015_0210a524();
}

Unk0210a514 *func_ov015_0210a514() {
    return (Unk0210a514 *) func_ov015_0210a524();
}

void func_ov015_0210a500() {
    MI_CpuFill8(func_ov015_0210a514(), 0, 0x68);
}

Unk0210a4ec *func_ov015_0210a4ec() {
    return (Unk0210a4ec *) (func_ov015_0210a638() + 0x254);
}

void func_ov015_0210a4dc() {
    func_ov015_0210a4ec()->mUnk_18 = 0;
}

u32 func_ov015_0210a4cc() {
    return *(u32 *) (func_ov015_0210a638() + 4);
}

struct Unk0210a4a8 {
    u32 mUnk_00 : 8;
    u32 mUnk_08 : 4;
};

u8 func_ov015_0210a4bc() {
    return *(func_ov015_0210a638() + 0x40);
}

u32 func_ov015_0210a4a8() {
    return ((Unk0210a4a8 *) (func_ov015_0210a638() + 0x40))->mUnk_08;
}

u16 func_ov015_0210a498() {
    return *(u16 *) (func_ov015_0210a638() + 0x46);
}

u32 func_ov015_0210a494() {
    return 0x38;
}

Unk0210a210B *func_ov015_0210a484() {
    return (Unk0210a210B *) (func_ov015_0210a638() + 0x40);
}

u8 *func_ov015_0210a474() {
    return func_ov015_0210a638() + 0x78;
}

u32 func_ov015_0210a458(void *param_1) {
    u32 a = 0;
    for (u32 i = 0; i < 4; i++) {
        ((u8 *) &a)[i] = ((u8 *) param_1 + i)[2];
    }
    return a;
}

s16 func_ov015_0210a438(void *param_1) {
    u16 a = 0;
    for (u32 i = 0; i < 2; i++) {
        ((u8 *) &a)[i] = ((u8 *) param_1)[i];
    }
    return a;
}

void func_ov015_0210a410(u32 param_1, u32 *param_2, u32 *param_3) {
    *param_2 = param_1 % 10000;
    *param_3 = param_1 / 10000 % 10000;
}

u16 *func_ov015_0210a354(u32 param_1) {
    u32 a;
    u32 b;
    func_ov015_0210a410(param_1, &a, &b);
    data_ov015_0210a828[0] = a / 1000 + 48;
    a %= 1000;
    data_ov015_0210a828[1] = a / 100 + 48;
    a %= 100;
    data_ov015_0210a828[2] = a / 10 + 48;
    a %= 10;
    data_ov015_0210a828[3] = a + 48;
    data_ov015_0210a828[4] = 44;
    data_ov015_0210a828[5] = b / 1000 + 48;
    b %= 1000;
    data_ov015_0210a828[6] = b / 100 + 48;
    b %= 100;
    data_ov015_0210a828[7] = b / 10 + 48;
    b %= 10;
    data_ov015_0210a828[8] = b + 48;
    data_ov015_0210a828[9] = 0;
    return data_ov015_0210a828;
}
