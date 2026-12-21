#include "main/code_0202ad04.h"
#include "registers.h"

#pragma thumb off

UnkStruct_0202b5b0::UnkStruct_0202b5b0() {
    mUnk_04 = 0;
}

UnkStruct_0202b57c::UnkStruct_0202b57c() {
    data_020f3988 = this;
    func_0202ad0c();
}

void func_0202b4f8(u32 a, Unk020f3988B *b) {
    switch (a) {
        case 0:
            b->mUnk_00 = 32;
            b->mUnk_02 = 32;
            b->mUnk_04 = 0;
            break;
        case 1:
            b->mUnk_00 = 64;
            b->mUnk_02 = 32;
            b->mUnk_04 = 1984;
            break;
        case 2:
            b->mUnk_00 = 32;
            b->mUnk_02 = 64;
            b->mUnk_04 = 0;
            break;
        case 3:
            b->mUnk_00 = 64;
            b->mUnk_02 = 64;
            b->mUnk_04 = 1984;
            break;
    }
}

void func_0202b47c(u32 a, Unk020f3988B *b) {
    switch (a) {
        case 0:
            b->mUnk_00 = 16;
            b->mUnk_02 = 16;
            b->mUnk_04 = 0;
            break;
        case 1:
            b->mUnk_00 = 32;
            b->mUnk_02 = 32;
            b->mUnk_04 = 0;
            break;
        case 2:
            b->mUnk_00 = 64;
            b->mUnk_02 = 64;
            b->mUnk_04 = 0;
            break;
        case 3:
            b->mUnk_00 = 128;
            b->mUnk_02 = 128;
            b->mUnk_04 = 0;
            break;
    }
}

void func_0202b400(u32 a, Unk020f3988B *b) {
    switch (a) {
        case 0:
            b->mUnk_00 = 16;
            b->mUnk_02 = 16;
            b->mUnk_04 = 0;
            break;
        case 1:
            b->mUnk_00 = 32;
            b->mUnk_02 = 32;
            b->mUnk_04 = 0;
            break;
        case 2:
            b->mUnk_00 = 64;
            b->mUnk_02 = 64;
            b->mUnk_04 = 0;
            break;
        case 3:
            b->mUnk_00 = 128;
            b->mUnk_02 = 128;
            b->mUnk_04 = 0;
            break;
    }
}

void func_0202b380(u32 a, Unk020f3988B *b) {
    switch (a) {
        case 0:
            b->mUnk_00 = 16;
            b->mUnk_02 = 16;
            b->mUnk_04 = 0;
            break;
        case 1:
            b->mUnk_00 = 32;
            b->mUnk_02 = 32;
            b->mUnk_04 = 0;
            break;
        case 2:
            b->mUnk_00 = 64;
            b->mUnk_02 = 32;
            b->mUnk_04 = 0;
            break;
        case 3:
            b->mUnk_00 = 64;
            b->mUnk_02 = 64;
            b->mUnk_04 = 0;
            break;
    }
}

// non-matching: regs: in the second read the ldrh in r2, the ldrsh in r0 and the strh storing r2 vs the ldrh in r0, the
// ldrsh in r2 and the strh storing r0; 3 words differ (first +0x48)
void UnkStruct_0202b57c::func_0202b30c() {
    Unk0202ad04B b1;
    volatile Unk0202ad04B a1;
    volatile Unk0202ad04B a2;
    Unk0202ad04B b2;
    a1.mUnk_00 = reg_G2_BG0CNT;
    a1.mUnk_00S;
    b1.mUnk_00 = a1.mUnk_00;
    func_0202b4f8(b1.mUnk_00C.mUnk_00_14, &mUnk_08[0]);
    a2.mUnk_00 = reg_G2_BG1CNT;
    b2.mUnk_00 = a2.mUnk_00;
    s32 t = a2.mUnk_00S;
    func_0202b4f8(b2.mUnk_00C.mUnk_00_14, &mUnk_08[1]);
}

void UnkStruct_0202b57c::func_0202b2cc() {
    Unk0202ad04B b;
    volatile Unk0202ad04B a;
    a.mUnk_00 = reg_G2_BG2CNT;
    a.mUnk_00S;
    b.mUnk_00 = a.mUnk_00;
    func_0202b4f8(b.mUnk_00C.mUnk_00_14, &mUnk_08[2]);
}

void UnkStruct_0202b57c::func_0202b290() {
    Unk0202ad04B b;
    volatile Unk0202ad04B a;
    a.mUnk_00 = reg_G2_BG3CNT;
    b.mUnk_00 = a.mUnk_00;
    func_0202b4f8(b.mUnk_00C.mUnk_00_14, &mUnk_08[3]);
}

void UnkStruct_0202b57c::func_0202b250() {
    Unk0202ad04B b;
    volatile Unk0202ad04B a;
    a.mUnk_00 = reg_G2_BG2CNT;
    a.mUnk_00S;
    b.mUnk_00 = a.mUnk_00;
    func_0202b47c(b.mUnk_00C.mUnk_00_14, &mUnk_08[2]);
}

void UnkStruct_0202b57c::func_0202b214() {
    Unk0202ad04B b;
    volatile Unk0202ad04B a;
    a.mUnk_00 = reg_G2_BG3CNT;
    b.mUnk_00 = a.mUnk_00;
    func_0202b47c(b.mUnk_00C.mUnk_00_14, &mUnk_08[3]);
}

void UnkStruct_0202b57c::func_0202b19c() {
    Unk0202ad04B b1;
    Unk0202ad04B b2;
    volatile Unk0202ad04B a1;
    volatile Unk0202ad04B a2;
    if ((reg_G2_BG2CNT & 0x84) == 0) {
        a1.mUnk_00 = reg_G2_BG2CNT;
        a1.mUnk_00S;
        b1.mUnk_00 = a1.mUnk_00;
        func_0202b400(b1.mUnk_00C.mUnk_00_14, &mUnk_08[2]);
    } else {
        a2.mUnk_00 = reg_G2_BG2CNT;
        a2.mUnk_00S;
        b2.mUnk_00 = a2.mUnk_00;
        func_0202b380(b2.mUnk_00C.mUnk_00_14, &mUnk_08[2]);
    }
}

void UnkStruct_0202b57c::func_0202b12c() {
    Unk0202ad04B b1;
    Unk0202ad04B b2;
    volatile Unk0202ad04B a1;
    volatile Unk0202ad04B a2;
    if ((reg_G2_BG3CNT & 0x84) == 0) {
        a1.mUnk_00 = reg_G2_BG3CNT;
        b1.mUnk_00 = a1.mUnk_00;
        func_0202b400(b1.mUnk_00C.mUnk_00_14, &mUnk_08[3]);
    } else {
        a2.mUnk_00 = reg_G2_BG3CNT;
        b2.mUnk_00 = a2.mUnk_00;
        func_0202b380(b2.mUnk_00C.mUnk_00_14, &mUnk_08[3]);
    }
}

// non-matching: regs: in the second read the ldrh in r2, the ldrsh in r0 and the strh storing r2 vs the ldrh in r0, the
// ldrsh in r2 and the strh storing r0; 3 words differ (first +0x44)
void UnkStruct_0202b57c::func_0202b0bc() {
    Unk0202ad04B b1;
    volatile Unk0202ad04B a1;
    volatile Unk0202ad04B a2;
    Unk0202ad04B b2;
    a1.mUnk_00 = reg_G2S_DB_BG0CNT;
    b1.mUnk_00 = a1.mUnk_00;
    func_0202b4f8(b1.mUnk_00C.mUnk_00_14, &mUnk_08[4]);
    a2.mUnk_00 = reg_G2S_DB_BG1CNT;
    b2.mUnk_00 = a2.mUnk_00;
    s32 t = a2.mUnk_00S;
    func_0202b4f8(b2.mUnk_00C.mUnk_00_14, &mUnk_08[5]);
}

void UnkStruct_0202b57c::func_0202b07c() {
    Unk0202ad04B b;
    volatile Unk0202ad04B a;
    a.mUnk_00 = reg_G2S_DB_BG2CNT;
    a.mUnk_00S;
    b.mUnk_00 = a.mUnk_00;
    func_0202b4f8(b.mUnk_00C.mUnk_00_14, &mUnk_08[6]);
}

void UnkStruct_0202b57c::func_0202b040() {
    Unk0202ad04B b;
    volatile Unk0202ad04B a;
    a.mUnk_00 = reg_G2S_DB_BG3CNT;
    b.mUnk_00 = a.mUnk_00;
    func_0202b4f8(b.mUnk_00C.mUnk_00_14, &mUnk_08[7]);
}

void UnkStruct_0202b57c::func_0202b000() {
    Unk0202ad04B b;
    volatile Unk0202ad04B a;
    a.mUnk_00 = reg_G2S_DB_BG2CNT;
    a.mUnk_00S;
    b.mUnk_00 = a.mUnk_00;
    func_0202b47c(b.mUnk_00C.mUnk_00_14, &mUnk_08[6]);
}

void UnkStruct_0202b57c::func_0202afc4() {
    Unk0202ad04B b;
    volatile Unk0202ad04B a;
    a.mUnk_00 = reg_G2S_DB_BG3CNT;
    b.mUnk_00 = a.mUnk_00;
    func_0202b47c(b.mUnk_00C.mUnk_00_14, &mUnk_08[7]);
}

void UnkStruct_0202b57c::func_0202af4c() {
    Unk0202ad04B b1;
    Unk0202ad04B b2;
    volatile Unk0202ad04B a1;
    volatile Unk0202ad04B a2;
    if ((reg_G2S_DB_BG2CNT & 0x84) == 0) {
        a1.mUnk_00 = reg_G2S_DB_BG2CNT;
        a1.mUnk_00S;
        b1.mUnk_00 = a1.mUnk_00;
        func_0202b400(b1.mUnk_00C.mUnk_00_14, &mUnk_08[6]);
    } else {
        a2.mUnk_00 = reg_G2S_DB_BG2CNT;
        a2.mUnk_00S;
        b2.mUnk_00 = a2.mUnk_00;
        func_0202b380(b2.mUnk_00C.mUnk_00_14, &mUnk_08[6]);
    }
}

void UnkStruct_0202b57c::func_0202aedc() {
    Unk0202ad04B b1;
    Unk0202ad04B b2;
    volatile Unk0202ad04B a1;
    volatile Unk0202ad04B a2;
    if ((reg_G2S_DB_BG3CNT & 0x84) == 0) {
        a1.mUnk_00 = reg_G2S_DB_BG3CNT;
        b1.mUnk_00 = a1.mUnk_00;
        func_0202b400(b1.mUnk_00C.mUnk_00_14, &mUnk_08[7]);
    } else {
        a2.mUnk_00 = reg_G2S_DB_BG3CNT;
        b2.mUnk_00 = a2.mUnk_00;
        func_0202b380(b2.mUnk_00C.mUnk_00_14, &mUnk_08[7]);
    }
}

void UnkStruct_0202b57c::func_0202ad0c() {
    u32 a = reg_GX_DISPCNT;
    volatile u32 c = a;
    c;
    mUnk_48.mUnk_00 = a;
    u32 b = reg_GXS_DB_DISPCNT;
    volatile u32 d = b;
    d;
    mUnk_4c.mUnk_00 = b;
    switch (mUnk_48.mUnk_00C.mUnk_00_0) {
        case 0:
            func_0202b30c();
            func_0202b2cc();
            func_0202b290();
            break;
        case 1:
            func_0202b30c();
            func_0202b2cc();
            func_0202b214();
            break;
        case 2:
            func_0202b30c();
            func_0202b250();
            func_0202b214();
            break;
        case 3:
            func_0202b30c();
            func_0202b2cc();
            func_0202b12c();
            break;
        case 4:
            func_0202b30c();
            func_0202b250();
            func_0202b12c();
            break;
        case 5:
            func_0202b30c();
            func_0202b19c();
            func_0202b12c();
            break;
    }
    switch (mUnk_4c.mUnk_00C.mUnk_00_0) {
        case 0:
            func_0202b0bc();
            func_0202b07c();
            func_0202b040();
            break;
        case 1:
            func_0202b0bc();
            func_0202b07c();
            func_0202afc4();
            break;
        case 2:
            func_0202b0bc();
            func_0202b000();
            func_0202afc4();
            break;
        case 3:
            func_0202b0bc();
            func_0202b07c();
            func_0202aedc();
            break;
        case 4:
            func_0202b0bc();
            func_0202b000();
            func_0202aedc();
            break;
        case 5:
            func_0202b0bc();
            func_0202af4c();
            func_0202aedc();
            break;
    }
}

void func_0202ad08() {}

void func_0202ad04() {}
