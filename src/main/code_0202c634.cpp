#include "main/code_0202c634.h"
#include "main/code_0202c654.h"
#include "main/code_020346f0.h"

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
