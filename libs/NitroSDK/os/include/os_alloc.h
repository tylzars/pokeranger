#pragma once

#include "types.h"

// Heap cell header.
typedef struct Cell {
    /* 00 */ struct Cell *prev;
    /* 04 */ struct Cell *next;
    /* 08 */ s32 size;
} Cell;

#ifdef __cplusplus
extern "C" {
#endif

Cell *DLExtract(Cell *list, Cell *cell);
Cell *DLAddFront(Cell *list, Cell *cell);

#ifdef __cplusplus
}
#endif
