#include "main/code_02097e5c.h"
#include "main/code_02098a3c.h"
#include "main/code_02097e70.h"

#pragma thumb on

void SetMessageColors(MessageBitmap *bitmap, Unk0209a610B colors) {
    bitmap->mTextColor = colors.mUnk_00;
    bitmap->mSecondColor = colors.mUnk_04;
    bitmap->mBackColor = colors.mUnk_08;
}

#pragma thumb off
