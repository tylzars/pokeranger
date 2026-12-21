#include "main/code_02090300.h"
#include "main/code_020834ec.h"
#include "main/code_02079d88.h"
#include "main/code_02074ad4.h"
#include "main/code_02072d54.h"
#include "main/code_02073eb8.h"

#pragma thumb on

UnkStruct_0207e554::~UnkStruct_0207e554() {}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_020904c0(void *a) {
    ((UnkStruct_020737c8 *) ((u8 *) a - 68))->UnkStruct_020737c8::~UnkStruct_020737c8();
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_020904a4(void *a) {
    ((UnkStruct_020737c8 *) ((u8 *) a - 68))->UnkStruct_020737c8::func_v26();
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_02090488(void *a) {
    ((UnkStruct_020737c8 *) ((u8 *) a - 68))->UnkStruct_020737c8::func_v27();
}

// non-matching: size, frame: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_0209046c(void *a) {
    delete ((UnkStruct_020737c8 *) ((u8 *) a - 68));
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_02090450(void *a) {
    ((UnkStruct_02074ad4 *) ((u8 *) a - 17688))->UnkStruct_02074ad4::~UnkStruct_02074ad4();
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_02090434(void *a) {
    func_020749a4(((UnkStruct_02074ad4 *) ((u8 *) a - 17688)));
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_02090418(void *a) {
    func_02074948();
}

// non-matching: frame, order: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_020903fc(void *a) {
    delete ((UnkStruct_02074ad4 *) ((u8 *) a - 17688));
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_02090370(void *a) {
    ((UnkStruct_02084328 *) ((u8 *) a - 28772))->UnkStruct_02084328::~UnkStruct_02084328();
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_02090354(void *a) {
    ((UnkStruct_02084328 *) ((u8 *) a - 28772))->UnkStruct_02084328::func_v27();
}

// non-matching: size: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_02090338(void *a) {
    ((UnkStruct_02084328 *) ((u8 *) a - 28772))->UnkStruct_02084328::func_v28();
}

// non-matching: frame, order: the thunk of 4 words vs the receiver adjust and the branch of 7 words
void func_0209031c(void *a) {
    delete ((UnkStruct_02084328 *) ((u8 *) a - 28772));
}
