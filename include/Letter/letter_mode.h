#pragma once

#include "types.h"
#include "Mode/mode_bank.h"
#include "Mode/mode_mgr_classes.h"
#include "Message/text_printer.h"

void ModeLetterVBlank();

// Mode that scrolls a letter over a textured quad, then goes on to the next mode
class ModeLetter : public Mode {
public:
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    ModeLetter();
    virtual ~ModeLetter();
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();

    /* 34 */ s32 mPressFrame;
    /* 38 */ u32 mLetterFrames;
    /* 3c */ u32 mLineCount;
    /* 40 */ u8 *mTextPixels;
};
