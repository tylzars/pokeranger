#pragma once

#include "types.h"
#include "main/code_020295fc.h"

struct Unk0206450cB;
struct Unk020f1984;

typedef struct Unk020f1984B {
    union {
        /* 0x0 */ u8 mUnk_00;
        /* 0x0 */ u32 mUnk_00_w;
        struct {
            /* 0x0 */ u16 mUnk_00_0;
            /* 0x2 */ u16 mUnk_00_2;
        };
    };
    /* 0x4 */ u16 mUnk_04;
    /* 0x6 */ s16 mUnk_06;
} Unk020f1984B;

Unk020f1984B *func_02029284(Unk020f1984 *a);
void func_020292a0(Unk020f1984 *a);
void func_02029328(Unk020f1984 *a);
void func_02029354(Unk020f1984 *a);
Unk020f1984B *func_020295e4(Unk020295fc *a);

class UnkStruct_02029434 : public Unk020295fc {
public:
    UnkStruct_02029434(u16 a, const void *b);
    virtual ~UnkStruct_02029434();
    u8 *func_02029380(u8 *a);
    void func_02029390(const void *a);

    /* 4c */ Unk0206450cB *mUnk_4c;
};
