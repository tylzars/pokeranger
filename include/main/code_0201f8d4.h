#pragma once

#include "types.h"

void StartSubScreenFadeToWhite(void *mgr, s32 frames);

void StartSubFadeToBlack(void *fade, s32 frames);
void StartMainFadeToBlack(void *fade, s32 frames);

s32 GetMainScreenFadeRemaining(void *fade);

void FadeInSubScreen(void *fade, s32 frames);

struct Unk020b63a0C;

extern Unk020b63a0C data_020f191c;
extern Unk020b63a0C data_020f1934;

void FadeInMainScreenEx(void *fade, s32 frames, s32 delay);
void SetSubScreenFadeDelay(void *fade, s16 delay);
void SetMainScreenFadeDelay(void *fade, s16 delay);

void FadeInMainScreen(void *fade, s32 frames);

void SetScreenFadeMode(void *fade, s32 screen, s32 mode);

s32 IsSubScreenFadedIn(void *fade);
s32 IsMainScreenFadedIn(void *fade);
s32 IsSubScreenFadedOut(void *fade);
s32 IsMainScreenFadedOut(void *fade);
s32 IsMainScreenFadedIn(void *fade);

#include "main/code_020346f0.h"

struct Unk0202004c {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ s16 mUnk_10;
    /* 0x12 */ s16 mUnk_12;
    /* 0x14 */ s16 mUnk_14;
};

void func_0202004c();

struct Unk020b63a0C;
struct StreamSound;
class UnkStruct_020f18c8;

struct Unk0201fb7c {
    /* 00 */ s32 mUnk_00[2];
    ~Unk0201fb7c() {}
};

extern const s32 data_020dd300[5];
extern Unk020b63a0C data_020f191c;

void func_0201f8d4(void *a);
void func_0201f934(void *a, s32 b);
void func_0201fb7c(void *a, s32 b);
void func_0201ff08(void *a, s32 b);
void func_0201ff24(void *a, s32 b);
void func_0201ff40(void *a, s32 b, s32 c);
void func_0201ff7c(void *a, s32 b);
void func_0201ff94(void *a, s32 b);
void func_0201ffac(void *a);
void func_0201ffbc(void *a);
void func_020200cc(void *a, s32 b);
s32 func_020200e8(UnkStruct_020f18c8 *a);
void func_020200f4(s32 a, s32 b);
void func_02020114(void *a, s32 b);
void func_02020130(void *a, s32 b);
void func_02020150(void *a, s32 b, s32 c);
void func_0202017c(void *a, s32 b, s32 c);

extern Unk020b63a0C data_020f1934;

extern Unk0202004c data_020f194c[2];
extern StreamSound *gStreamSound;
extern u8 data_020f1900;
extern u8 data_020f1904;
extern u8 data_020f1908;
extern s32 data_020f190c;
extern s32 data_020f1910;

void StartScreenFade(void *fade, s32 screen, s32 state, s32 frames, s32 delay);

void StartMainScreenFadeToWhite(void *mgr, s32 frames);

class ModeFade {
public:
    ModeFade();
    ~ModeFade();
};
