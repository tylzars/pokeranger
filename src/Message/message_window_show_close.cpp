#include "Message/message_window_show_close.h"
#include "Message/message_window.h"
#include "Message/message_text_mgr.h"
#include "Character/character_mgr.h"
#include "Memory/heap_setting_exchange.h"
#include "Memory/new_and_delete.h"
#include "Memory/block_heap.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Menu/menu_screens.h"
#include "Message/message_bitmap.h"
#include "Sprite/billboard.h"

#pragma thumb on

const WindowPreset gWindowPresets[8] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},   {2, 17, 28, 6, 5, 1, 0, 1, 2, 1}, {2, 17, 28, 6, 5, 1, 0, 1, 2, 1},
    {2, 17, 28, 6, 5, 1, 0, 1, 0, 1}, {2, 21, 28, 2, 5, 1, 0, 1, 2, 1}, {2, 17, 28, 6, 5, 1, 0, 1, 2, 1},
    {2, 17, 28, 6, 5, 1, 0, 1, 2, 1}, {2, 19, 28, 4, 5, 1, 0, 1, 2, 0},
};

const WindowPreset *gCurrentWindowPreset;

// A window of this kind is reset and reused; a new one takes the player's style, kind 7 the preset's.
MessageWindow *SetupMessageWindow(u8 kind) {
    HeapSettingsScope scope;
    MessageWindow *window;
    const WindowPreset *preset;
    u8 charSpacing;
    u8 lineSpacing;
    u8 hasDelay;
    gCurrentWindowPreset = &gWindowPresets[kind];
    window = FindMessageWindowByKind(gMessageWindowMgr, kind);
    if (window == NULL) {
        window = new MessageWindow(1, gCurrentWindowPreset->mCol, gCurrentWindowPreset->mRow,
                                   gCurrentWindowPreset->mWidth, gCurrentWindowPreset->mHeight);
        SetMessageTextOrigin(window, gCurrentWindowPreset->mTextX, gCurrentWindowPreset->mTextY);
        preset = gCurrentWindowPreset;
        charSpacing = preset->mCharSpacing;
        lineSpacing = preset->mLineSpacing;
        window->mCharSpacing = charSpacing;
        window->mLineSpacing = lineSpacing;
        hasDelay = preset->mHasTextDelay;
        if (hasDelay == 0) {
            window->mCharDelay = hasDelay;
        }
        if (kind != 7) {
            SetMessageWindowStyle(window, gGameData->mMessageWindowStyle);
        } else {
            SetMessageWindowStyle(window, preset->mStyle);
        }
        window->mKind = kind;
    } else {
        window->ResetFlagsAndArgs();
        window->Reset();
    }
    MessageString *dest = window;
    CopyMessageArgs(gMessageTextMgr, &dest->mArgs);
    return window;
}

MessageWindow *ShowCharacterMessage(u8 kind, s32 speakerId, s32 textId) {
    Character *speaker = FindCharacter(gCharacterMgr, speakerId);
    MessageWindow *window = SetupMessageWindow(kind);
    if (speaker != NULL) {
        if (speaker->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON ||
            speaker->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
            window->SetHighlightColors(2);
        } else if (speaker->GetPlayerKind() == 0) {
            window->SetHighlightColors(0);
        } else {
            window->SetHighlightColors(1);
        }
    }
    StartMessageTextById(window, textId);
    return window;
}

MessageWindow *ShowMessageWithArgs(u8 kind, s32 textId, s32 speciesNo1, s32 speciesNo2, s32 yakumonoId1,
                                   s32 yakumonoId2) {
    MessageWindow *window = SetupMessageWindow(kind);
    window->mArgs.mSpeciesNo1 = speciesNo1;
    window->mArgs.mSpeciesNo2 = speciesNo2;
    window->mArgs.mYakumonoId1 = yakumonoId1;
    window->mArgs.mYakumonoId2 = yakumonoId2;
    StartMessageTextById(window, textId);
    return window;
}

BOOL IsMessageWindowBusy(u8 kind) {
    MessageWindow *window = FindMessageWindowByKind(gMessageWindowMgr, kind);
    if (window != NULL) {
        if ((window->mWindowFlags & MESSAGE_WINDOW_STOPPED) > 0) {
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

void CloseMessageWindow(u8 kind) {
    MessageWindow *window = FindMessageWindowByKind(gMessageWindowMgr, kind);
    if (window != NULL) {
        window->mWindowFlags |= MESSAGE_WINDOW_CLOSE;
    }
}

BOOL IsMessageWindowClosed(u8 kind) {
    if (FindMessageWindowByKind(gMessageWindowMgr, kind) == NULL) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb off
