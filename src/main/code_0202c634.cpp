#include "main/code_0202c634.h"
#include "main/code_020346f0.h"

#pragma thumb off

void FreeStaggerNumber(PokemonList *list, u32 number) {
    if (number & 1) {
        list->mOddStaggerCount--;
    } else {
        list->mEvenStaggerCount--;
    }
}
