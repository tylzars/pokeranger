#include "main/code_0203f27c.h"

// Percent rate for a hit type, 0 for none.
u32 Pokemon::GetHitRate(u32 hitType) {
    u32 rate = 0;
    switch (hitType) {
        case LINE_TYPE_NORMAL:
            rate = 100;
            break;
        case LINE_TYPE_DOKU:
            rate = mRecord->mHitRates->mHitType2Rate;
            break;
        case LINE_TYPE_HIKOU:
            rate = mRecord->mHitRates->mHitType4Rate;
            break;
        case LINE_TYPE_GHOST:
            rate = mRecord->mHitRates->mHitType7Rate;
            break;
        case LINE_TYPE_HONOO:
            rate = mRecord->mHitRates->mHitType9Rate;
            break;
        case LINE_TYPE_MIZU:
            rate = mRecord->mHitRates->mHitType10Rate;
            break;
        case LINE_TYPE_KUSA:
            rate = mRecord->mHitRates->mHitType12Rate;
            break;
        case LINE_TYPE_KOORI:
            rate = mRecord->mHitRates->mHitType13Rate;
            break;
        case LINE_TYPE_MUSI:
            rate = mRecord->mHitRates->mHitType5Rate;
            break;
        case LINE_TYPE_JIMEN:
            rate = mRecord->mHitRates->mHitType3Rate;
            break;
        case LINE_TYPE_IWA:
            rate = mRecord->mHitRates->mHitType6Rate;
            break;
        case LINE_TYPE_ESP:
            rate = mRecord->mHitRates->mHitType14Rate;
            break;
        case LINE_TYPE_KAKUTOU:
            rate = mRecord->mHitRates->mHitType1Rate;
            break;
        case LINE_TYPE_DENKI:
            rate = mRecord->mHitRates->mHitType11Rate;
            break;
        case 17:
            rate = mRecord->mHitRates->mHitType17Rate;
            break;
        case 18:
            rate = mRecord->mHitRates->mHitType18Rate;
            break;
    }
    return rate;
}
