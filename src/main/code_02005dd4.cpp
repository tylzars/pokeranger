#include "main/code_02005dd4.h"
#include "main/code_02002398.h"
#include "main/code_02003260.h"
#include "main/code_02004058.h"
#include "main/code_02005c60.h"

#pragma thumb on

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_02005fcc(void *a) {
    ((UnkStruct_0200568c *) ((u8 *) a - 0x344))->UnkStruct_0200568c::~UnkStruct_0200568c();
}

// non-matching: frame, order: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_02005fb0(void *a) {
    delete ((UnkStruct_0200568c *) ((u8 *) a - 0x344));
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
s32 func_02005f94(void *a) {
    return func_02004058();
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_02005f78(void *a) {
    ((UnkStruct_0200568c *) ((u8 *) a - 0x2b8))->UnkStruct_0200568c::~UnkStruct_0200568c();
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words; 3 words differ (first
// +0x0)
void func_02005f5c(void *a, UnkStruct_02064f60 *b) {
    ((UnkStruct_0200568c *) ((u8 *) a - 0x2b8))->UnkStruct_0200568c::func_v2(b);
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
s32 *func_02005f40(void *a) {
    return ((UnkStruct_0200568c *) ((u8 *) a - 0x2b8))->UnkStruct_0200568c::func_02002590();
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
s32 *func_02005f24(void *a) {
    return ((UnkStruct_0200568c *) ((u8 *) a - 0x2b8))->UnkStruct_0200568c::func_02002584();
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
s32 func_02005f08(void *a) {
    return ((UnkStruct_0200568c *) ((u8 *) a - 0x2b8))->UnkStruct_0200568c::func_02002550();
}

// non-matching: frame, order: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_02005eec(void *a) {
    delete ((UnkStruct_0200568c *) ((u8 *) a - 0x2b8));
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_02005ed0(void *a) {
    ((UnkStruct_0200568c *) ((u8 *) a - 0x8))->UnkStruct_0200568c::vfunc_0c();
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
Vec3 *func_02005eb4(void *a) {
    return ((UnkStruct_0200568c *) ((u8 *) a - 0x8))->UnkStruct_0200568c::func_02002544();
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_02005e98(void *a) {
    ((UnkStruct_0200568c *) ((u8 *) a - 0x8))->UnkStruct_0200568c::~UnkStruct_0200568c();
}

// non-matching: size, frame: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_02005e7c(void *a) {
    delete ((UnkStruct_0200568c *) ((u8 *) a - 0x8));
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
Unk02003260A *func_02005e60(void *a) {
    return func_02005d08((Unk02003260A *) ((u8 *) a - 0x344));
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
Unk02003260A *func_02005e44(void *a) {
    return func_02003ca8((Unk02003260A *) ((u8 *) a - 0x344));
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
Unk02003260A *func_02005e28(void *a) {
    return func_02005d08((Unk02003260A *) ((u8 *) a - 0x2b8));
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
Unk02003260A *func_02005e0c(void *a) {
    return func_02003ca8((Unk02003260A *) ((u8 *) a - 0x2b8));
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
Unk02003260A *func_02005df0(void *a) {
    return func_02005d08((Unk02003260A *) ((u8 *) a - 0x8));
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
Unk02003260A *func_02005dd4(void *a) {
    return func_02003ca8((Unk02003260A *) ((u8 *) a - 0x8));
}
