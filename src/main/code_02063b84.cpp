#include "main/code_02063b84.h"

#pragma thumb on

InfoHpGaugePointObj::InfoHpGaugePointObj(u16 a) : InfoHpGaugeObj(a) {
    mUnk_4c = 0x1000;
    mUnk_50 = 0;
    mUnk_51 = 0;
    mUnk_52 = 0;
}

InfoHpGaugePointObj::InfoHpGaugePointObj(InfoHpGaugePointObj &a) : InfoHpGaugeObj(a) {
    mUnk_4c = a.mUnk_4c;
    mUnk_50 = a.mUnk_50;
    mUnk_51 = a.mUnk_51;
    mUnk_52 = a.mUnk_52;
}
