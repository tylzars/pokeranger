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

MessageWindow *SetupMessageWindow(u8 kind);
MessageWindow *ShowCharacterMessage(u8 kind, s32 speakerId, s32 textId);
MessageWindow *ShowMessageWithArgs(u8 kind, s32 textId, s32 speciesNo1, s32 speciesNo2, s32 yakumonoId1,
                                   s32 yakumonoId2);
BOOL IsMessageWindowBusy(u8 kind);
void CloseMessageWindow(u8 kind);
BOOL IsMessageWindowClosed(u8 kind);
