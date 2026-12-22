#include "main/code_020200e8.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_020b6508.h"
#include "main/code_0201f8d4.h"
#include "main/code_02062280.h"
#include "main/code_02020378.h"
#include "main/code_02020388.h"

#pragma thumb on

void func_0202017c(void *a, s32 b, s32 c) {
    func_02020378(a, 0, 3);
    func_02020388((s32) a, 0, 2, c, 0);
    data_020f1900 = b;
}

void func_02020150(void *a, s32 b, s32 c) {
    func_02020378(a, 0, 3);
    func_02020388((s32) a, 0, 1, c, 0);
    data_020f1900 = b;
}

void func_02020130(void *a, s32 b) {
    func_02020378(a, 0, 4);
    func_02020388((s32) a, 0, 2, 90, 0);
}

void func_02020114(void *a, s32 b) {
    data_020f190c = b;
    func_020b6714(data_020f5008, 40, data_020f190c);
}

void func_020200f4(s32 a, s32 b) {
    data_020f190c |= b;
    func_020b6714(data_020f5008, 40, data_020f190c);
}

s32 func_020200e8(UnkStruct_020f18c8 *a) {
    return data_020f190c;
}
