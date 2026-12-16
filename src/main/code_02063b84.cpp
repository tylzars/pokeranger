#include "main/code_02063b84.h"

#pragma thumb on

Unk02063924::Unk02063924(u16 a) : Unk02063b84(a) {
    mUnk_4c = 0x1000;
    mUnk_50 = 0;
    mUnk_51 = 0;
    mUnk_52 = 0;
}

Unk02063924::Unk02063924(Unk02063924 &a) : Unk02063b84(a) {
    mUnk_4c = a.mUnk_4c;
    mUnk_50 = a.mUnk_50;
    mUnk_51 = a.mUnk_51;
    mUnk_52 = a.mUnk_52;
}
