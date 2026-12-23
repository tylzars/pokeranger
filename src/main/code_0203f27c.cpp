#include "main/code_0203f27c.h"

// Percent rate for a hit type, 0 for none.
u32 Pokemon::GetHitRate(u32 hitType) {
    u32 rate = 0;
    switch (hitType) {
        case 0:
            rate = 100;
            break;
        case 2:
            rate = mRecord->mHitRates->mHitType2Rate;
            break;
        case 4:
            rate = mRecord->mHitRates->mHitType4Rate;
            break;
        case 7:
            rate = mRecord->mHitRates->mHitType7Rate;
            break;
        case 9:
            rate = mRecord->mHitRates->mHitType9Rate;
            break;
        case 10:
            rate = mRecord->mHitRates->mHitType10Rate;
            break;
        case 12:
            rate = mRecord->mHitRates->mHitType12Rate;
            break;
        case 13:
            rate = mRecord->mHitRates->mHitType13Rate;
            break;
        case 5:
            rate = mRecord->mHitRates->mHitType5Rate;
            break;
        case 3:
            rate = mRecord->mHitRates->mHitType3Rate;
            break;
        case 6:
            rate = mRecord->mHitRates->mHitType6Rate;
            break;
        case 14:
            rate = mRecord->mHitRates->mHitType14Rate;
            break;
        case 1:
            rate = mRecord->mHitRates->mHitType1Rate;
            break;
        case 11:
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
