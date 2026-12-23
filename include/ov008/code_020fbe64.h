#pragma once

#include "types.h"
#include "main/code_020a9470.h"

struct StaffrollGlyph;
struct StaffrollBack;

void ConstructStaffrollGlyph(StaffrollGlyph *glyph);
void QueueStaffrollBack(StaffrollBack *back);
StaffrollBack *InitStaffrollBack(StaffrollBack *back, u32 numberOrSize);
void UpdateStaffrollGlyph(StaffrollGlyph *glyph, s32 touchX, s32 touchY, u32 isPressed, bool isHeld, s32 centerX,
                          s32 centerY, s32 micStrength);

struct Unk020fc4f4A {
    /* 00 */ u8 *mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

struct Unk020fc4f4G;

struct StaffrollKomaPos {
    /* 00 */ s8 mX;
    /* 01 */ s8 mY;
};

struct StaffrollKomaTable {
    /* 00 */ StaffrollKomaPos mPositions[0xfe];
    /* 1fc */ s32 mUnk_1fc;
};

s32 GetAbsoluteValue(s32 a);
u32 RoundUpToWord(u32 a);
u32 RoundDownToWord(u32 a);
void func_ov008_020fc510(Unk020a9b4cA *a, u32 b, Unk020fc4f4G c);
Unk020fc4f4A *func_ov008_020fc560(Unk020fc4f4A *a);
void func_ov008_020fc588(Unk020fc4f4A *a, u32 b, Unk020fc4f4G c);
void func_ov008_020fc5d8(Unk020a9b4cA *a, u32 b);
void func_ov008_020fc6bc(Unk020fc4f4A *a, u32 b);
u32 func_ov008_020fc790(Unk020fc4f4A *a, u32 b);
Unk020fc4f4A *func_ov008_020fc804(Unk020fc4f4A *a);
Unk020fc4f4A *func_ov008_020fc814(Unk020fc4f4A *a);
void func_ov008_020fc83c(Unk020fc4f4A *a, u32 b, Unk020fc4f4G c);
void UploadStaffrollEndPalette(void *end, s32 endFrames);
void DrawStaffrollEnd(void *end, u32 endFrames);
void DrawStaffrollKoma(s32 x, s32 y, s32 alpha, u32 frame);
void DrawStaffrollEndPicture(u32 a);
void DrawStaffrollQuad(s32 x, s32 y, s32 depth, s32 width, s32 height);

struct Unk020fc4f4E : Unk020fc4f4A {
    /* 0c */ u32 *mUnk_0c;
    /* 10 */ u32 mUnk_10;
};

void *InitStaffrollEnd(void *end);
