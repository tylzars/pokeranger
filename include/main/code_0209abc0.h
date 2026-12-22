#pragma once

#include "types.h"

class MessageWindow;

struct WindowPreset {
    /* 0x00 */ u8 mCol;
    /* 0x01 */ u8 mRow;
    /* 0x02 */ u8 mWidth;
    /* 0x03 */ u8 mHeight;
    /* 0x04 */ u8 mTextX;
    /* 0x05 */ u8 mTextY;
    /* 0x06 */ u8 mCharSpacing;
    /* 0x07 */ u8 mLineSpacing;
    /* 0x08 */ u8 mHasTextDelay;
    /* 0x09 */ u8 mStyle;
};

extern const WindowPreset gWindowPresets[8];
extern const WindowPreset *gCurrentWindowPreset;

MessageWindow *func_0209accc(u8 kind);
MessageWindow *func_0209ac60(u8 kind, s32 speakerId, s32 textId);
MessageWindow *func_0209ac38(u8 kind, s32 textId, s32 pokemonId1, s32 pokemonId2, s32 yakumonoId1, s32 yakumonoId2);
BOOL func_0209ac08(u8 kind);
void func_0209abe0(u8 kind);
BOOL func_0209abc0(u8 kind);
