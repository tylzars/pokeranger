#include "main/code_02000f90.h"
#include "main/code_020b2148.h"
#include "main/code_020b2bfc.h"
#include "main/code_02000d88.h"
#include "main/code_02000dd8.h"
#include "main/code_02000e10.h"
#include "main/code_020b23ec.h"
#include "main/code_020b494c.h"

#pragma thumb off

s32 UnkStruct_02000dd8::func_02001174() {
    return func_020b2380(&mUnk_24);
}

void UnkStruct_02000dd8::func_02001164(u32 *a) {
    func_020b2148(&mUnk_24, a);
}

u32 *UnkStruct_02000dd8::func_02001130(s32 a) {
    return func_020b21f8(&mUnk_24, a, mUnk_22, mUnk_20, mUnk_21, mUnk_23);
}

s32 UnkStruct_02000dd8::func_0200111c() {
    return func_020b2598(&mUnk_24, mUnk_20);
}

s32 UnkStruct_02000dd8::func_0200110c() {
    return func_020b25c8(&mUnk_24);
}

s32 UnkStruct_02000dd8::func_02001104() {
    return mUnk_30;
}

s32 UnkStruct_02000dd8::func_020010fc() {
    return mUnk_2c;
}

s32 UnkStruct_02000dd8::func_020010ec(u32 a) {
    return func_020b23ec(&mUnk_24, a);
}

s32 UnkStruct_02000dd8::func_020010dc(u32 a) {
    return func_020b2470(&mUnk_24, a);
}

s32 UnkStruct_02000dd8::func_020010cc(u32 a) {
    return func_020b249c(&mUnk_24, a);
}

s32 UnkStruct_02000dd8::func_020010bc() {
    return func_020b2530(&mUnk_24);
}

void UnkStruct_0200103c::func_020010b8() {}

void UnkStruct_0200103c::func_020010b4(s32 a) {}

s32 UnkStruct_0200103c::func_020010ac(s32 a) {
    return 0;
}

s32 UnkStruct_0200103c::func_020010a4() {
    return 0;
}

s32 UnkStruct_0200103c::func_0200109c() {
    return 0;
}

s32 UnkStruct_0200103c::func_02001094() {
    return -16;
}

s32 UnkStruct_0200103c::func_0200108c() {
    return 0;
}

// non-matching: size: the D1 copy this definition emits is 0x28 bytes (ARM) where the function at its address is 0x18
// bytes (Thumb)
UnkStruct_0200103c::~UnkStruct_0200103c() {
    func_020010b8();
}

UnkStruct_02000dc8::~UnkStruct_02000dc8() {}

UnkStruct_02000f90::~UnkStruct_02000f90() {
    data_020f186c = 0;
    func_020b4974(&mUnk_1c);
    data_020f1870 = 0;
    data_020f1868 = 0;
}

void UnkStruct_02000f90::func_02000fe0() {}
