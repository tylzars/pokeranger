#include "main/code_02097e5c.h"
#include "main/code_02098a3c.h"
#include "main/code_02097e70.h"

#pragma thumb on

void SetMessageColors(MessageBitmap *bitmap, MessageColors colors) {
    bitmap->mTextColor = colors.mTextColor;
    bitmap->mSecondColor = colors.mSecondColor;
    bitmap->mBackColor = colors.mBackColor;
}

#pragma thumb off
