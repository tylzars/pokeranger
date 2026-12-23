#include "Pokemon/stagger_number.h"
#include "Pokemon/stagger_number_alloc.h"
#include "Pokemon/states_fly_away_and_circle.h"

#pragma thumb off

// Hands out numbers so that odd and even holders stay balanced.
s32 AllocStaggerNumber(PokemonList *list) {
    s32 *numberPtr = &list->mLastStaggerNumber;
    list->mLastStaggerNumber++;
    if (list->mOddStaggerCount > list->mEvenStaggerCount) {
        if (list->mLastStaggerNumber & 1) {
            (*numberPtr)++;
        }
    } else {
        if ((list->mLastStaggerNumber & 1) == 0) {
            (*numberPtr)++;
        }
    }
    if (list->mLastStaggerNumber & 1) {
        list->mOddStaggerCount++;
    } else {
        list->mEvenStaggerCount++;
    }
    return list->mLastStaggerNumber;
}

void FreeStaggerNumber(PokemonList *list, u32 number) {
    if (number & 1) {
        list->mOddStaggerCount--;
    } else {
        list->mEvenStaggerCount--;
    }
}

#pragma thumb on
