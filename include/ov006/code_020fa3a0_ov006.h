#pragma once

#include "types.h"
#include "main/code_0201f150.h"
#include "main/code_02096248.h"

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
    /* 3c */ s32 mLineCount;
    /* 40 */ u8 *mTextPixels;
};
