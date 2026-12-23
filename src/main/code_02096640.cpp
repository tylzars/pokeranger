#include "main/code_02096248.h"
#include "main/code_020b20b0.h"

#pragma thumb on

TextPrinter::TextPrinter() {
    mFlags = 0;
    mPixels = NULL;
    mOwnsPixels = FALSE;
    mPenX = 0;
    mPenY = 0;
    mStartX = 0;
    mStartY = 0;
    mCharSpacing = 1;
    mLineSpacing = 1;
    mTextColor = 1;
    mSecondColor = 0;
    mBackColor = 0;
    mScrollRemaining = 0;
}

#pragma thumb off

#pragma thumb on

TextPrinter::~TextPrinter() {
    if (mOwnsPixels != FALSE) {
        func_020b20b0(mPixels);
    }
}
#pragma thumb off
