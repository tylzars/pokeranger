#pragma once

#include "types.h"
#include "registers.h"
#include "main/code_02098a3c.h"
#include "main/code_0206fd84.h"
#include "main/code_0209abc0.h"
#include "main/code_02006e80.h"
#include "main/code_02003260.h"
#include "main/code_02097f4c.h"
#include "main/code_0201f150.h"

struct GameData;
// Frames of the save states.
#define ERROR_FRAME_COUNT 180
#define SAVE_DIALOG_CLOSE_FRAME_COUNT 10
#define SAVING_WRITE_FRAME 30
#define SAVING_FRAME_COUNT 0x294
class State;

class ModeSaveCompleteInit : public Mode {
public:
    ModeSaveCompleteInit();
};

class ModeSaveComplete : public ModeSaveCompleteInit {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    ModeSaveComplete();
    virtual ~ModeSaveComplete();
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();

    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ GameData *mSaveBuffer;
    /* 40 */ u8 pad_40[0x4];
    /* 44 */ FontHolder mFont;
    /* 48 */ MessageTextMgr mMessages;
    /* 78 */ MessageWindowMgr mWindowMgr;
    union {
        /* e4 */ s32 mCurrentStateWord;
        /* e4 */ State *mCurrentState;
    };
};

struct SaveMessageWindowCarrier {
    MessageWindow *mWindow;
};

struct SaveMessage {
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    SaveMessage() {}
    SaveMessage(s32 a);
    void SetWindow(SaveMessageWindowCarrier ref) {
        MessageWindow *window = ref.mWindow;
        MessageWindow *held = mWindow;
        if (held != ref.mWindow) {
            if (held != NULL) {
                held->~MessageWindow();
                ::operator delete(held);
            }
            mWindow = window;
        }
    }
    ~SaveMessage() {
        RemoveMessageWindow(gMessageWindowMgr, mWindow);
        MessageWindow *window = mWindow;
        if (window != NULL) {
            window->~MessageWindow();
            ::operator delete(window);
        }
    }

    /* 00 */ MessageWindow *mWindow;
};

struct SaveMessageWindowPointer {
    SaveMessageWindowPointer(MessageWindow *window) : mWindow(window) {}
    ~SaveMessageWindowPointer() {
        MessageWindow *window = mWindow;
        if (window != NULL) {
            window->~MessageWindow();
            ::operator delete(window);
        }
    }
    SaveMessageWindowCarrier Detach() {
        MessageWindow *window = mWindow;
        mWindow = NULL;
        SaveMessageWindowCarrier ref;
        ref.mWindow = window;
        return ref;
    }

    /* 00 */ MessageWindow *mWindow;
};

inline SaveMessage::SaveMessage(s32 textId) {
    mWindow = NULL;
    {
        SaveMessageWindowPointer window(ShowMessageWithArgs(1, textId, 0, 0, 0, 0));
        SetWindow(window.Detach());
    }
    SetupMessageWindowBg(mWindow, 1);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1300;
    mWindow->mWindowFlags = mWindow->mWindowFlags & ~MESSAGE_WINDOW_STOPPED;
}

struct SaveMessagePointer {
    SaveMessagePointer(s32 textId) {
        SaveMessage *message = new SaveMessage(textId);
        mMessage = message;
    }
    ~SaveMessagePointer() {
        delete mMessage;
    }

    /* 00 */ SaveMessage *mMessage;
};

class State {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    virtual ~State() {}
    virtual BOOL Update();
};

class ConfirmPrompt {
public:
    ConfirmPrompt() : mConfirmed(0), mPromptButtons(0, 9) {
        func_0208ee58(&mPromptButtons, 15, 128, 96, 30, 0);
    }
    ~ConfirmPrompt() {}
    BOOL UpdateConfirmPrompt();

    /* 00 */ u8 mConfirmed;
    /* 04 */ UnkStruct_0208eebc mPromptButtons;
    /* 74 */ HSN::FgmHandle mFgmHandle;
};

class SaveDialog : public State {
public:
    SaveDialog(s32 textId);
    virtual ~SaveDialog();
    virtual BOOL Update();

    /* 04 */ u32 mAnsweredFrames;
    /* 08 */ SaveMessagePointer mMessage;
    /* 0c */ ConfirmPrompt mUnk_0c;
};

class Saving : public State {
public:
    Saving(GameData *saveBuffer);
    virtual ~Saving();
    virtual BOOL Update();

    /* 04 */ u8 mFailed;
    /* 05 */ u8 mSaveRequestsDone;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ u32 mSaveFrames;
    /* 0c */ SaveMessage mMessage;
    /* 10 */ GameData *mSaveBuffer;
};

BOOL ShouldShowSaveDialog();

struct GameDataCopy {
    /* 00 */ u32 pad_00[0x983];
};

struct SaveDataCopy {
    /* 00 */ u32 pad_00[0xc35];
};

class RengerNet : public State {
public:
    RengerNet();
    virtual BOOL Update();

    union {
        /* 04 */ u8 pad_04[0x4];
        /* 04 */ u32 mUnk_04;
    };
    /* 08 */ SaveMessagePointer mMessage;
};

class SaveDialog0 : public SaveDialog {
public:
    SaveDialog0(s32 textId);
};

class SaveDialog1 : public SaveDialog {
public:
    SaveDialog1(s32 textId);
};

class SaveDialog2 : public SaveDialog {
public:
    SaveDialog2(s32 textId);
};

class Error : public State {
public:
    Error(s32 textId);
    virtual BOOL Update();

    /* 04 */ u32 mShownFrames;
    /* 08 */ SaveMessage mMessage;
};
