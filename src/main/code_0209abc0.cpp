#include "main/code_0209abc0.h"
#include "main/code_02098a3c.h"
#include "main/code_02097f4c.h"
#include "main/code_02003260.h"
#include "main/code_020ad118.h"
#include "main/code_020b20e8.h"
#include "main/code_020b51f8.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_0206fd84.h"
#include "main/code_02097e70.h"
#include "main/code_02006e80.h"

#pragma thumb on

const WindowPreset gWindowPresets[8] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},   {2, 17, 28, 6, 5, 1, 0, 1, 2, 1}, {2, 17, 28, 6, 5, 1, 0, 1, 2, 1},
    {2, 17, 28, 6, 5, 1, 0, 1, 0, 1}, {2, 21, 28, 2, 5, 1, 0, 1, 2, 1}, {2, 17, 28, 6, 5, 1, 0, 1, 2, 1},
    {2, 17, 28, 6, 5, 1, 0, 1, 2, 1}, {2, 19, 28, 4, 5, 1, 0, 1, 2, 0},
};

const WindowPreset *gCurrentWindowPreset;

MessageWindow *SetupMessageWindow(u8 kind) {
    UnkStruct_020ad118 scope;
    MessageWindow *window;
    const WindowPreset *preset;
    u8 charSpacing;
    u8 lineSpacing;
    u8 hasDelay;
    gCurrentWindowPreset = &gWindowPresets[kind];
    window = func_02098a8c(data_020f4754, kind);
    if (window == NULL) {
        window = ::new ((void *) ::operator new(0x10c))
            MessageWindow(1, gCurrentWindowPreset->mCol, gCurrentWindowPreset->mRow, gCurrentWindowPreset->mWidth,
                          gCurrentWindowPreset->mHeight);
        func_02099c90(window, gCurrentWindowPreset->mTextX, gCurrentWindowPreset->mTextY);
        preset = gCurrentWindowPreset;
        charSpacing = preset->mCharSpacing;
        lineSpacing = preset->mLineSpacing;
        window->mUnk_57 = charSpacing;
        window->mUnk_58 = lineSpacing;
        hasDelay = preset->mHasTextDelay;
        if (hasDelay == 0) {
            window->mUnk_8e = hasDelay;
        }
        if (kind != 7) {
            func_02099104(window, gGameData->mUnk_0002);
        } else {
            func_02099104(window, preset->mStyle);
        }
        window->mUnk_4c = kind;
    } else {
        window->func_0209a350();
        window->Reset();
    }
    MessageArgs *dest = (MessageArgs *) window;
    if (window != NULL) {
        dest = &window->mUnk_1c;
    }
    CopyMessageArgs((MessageArgs *) gMessageTextMgr, dest);
    return window;
}

MessageWindow *ShowCharacterMessage(u8 kind, s32 speakerId, s32 textId) {
    Unk02003260A *speaker = func_02003758(data_020f1884, speakerId);
    MessageWindow *window = SetupMessageWindow(kind);
    if (speaker != NULL) {
        if (speaker->vfunc_08() == 3 || speaker->vfunc_08() == 4) {
            window->func_02099bd8(2);
        } else if (speaker->vfunc_24() == 0) {
            window->func_02099bd8(0);
        } else {
            window->func_02099bd8(1);
        }
    }
    func_02099e20(window, textId);
    return window;
}

MessageWindow *ShowMessageWithArgs(u8 kind, s32 textId, s32 pokemonId1, s32 pokemonId2, s32 yakumonoId1,
                                   s32 yakumonoId2) {
    MessageWindow *window = SetupMessageWindow(kind);
    window->mUnk_1c.mPokemonId1 = pokemonId1;
    window->mUnk_1c.mPokemonId2 = pokemonId2;
    window->mUnk_1c.mYakumonoId1 = yakumonoId1;
    window->mUnk_1c.mYakumonoId2 = yakumonoId2;
    func_02099e20(window, textId);
    return window;
}

BOOL IsMessageWindowBusy(u8 kind) {
    MessageWindow *window = func_02098a8c(data_020f4754, kind);
    if (window != NULL) {
        if ((window->mUnk_4d & 8) > 0) {
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

void CloseMessageWindow(u8 kind) {
    MessageWindow *window = func_02098a8c(data_020f4754, kind);
    if (window != NULL) {
        window->mUnk_4d |= 7;
    }
}

BOOL IsMessageWindowClosed(u8 kind) {
    if (func_02098a8c(data_020f4754, kind) == NULL) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb off
