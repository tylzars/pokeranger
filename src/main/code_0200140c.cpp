#include "main/code_0200140c.h"

HeapView *func_0200140c(HeapView **current, HeapView **heap) {
    HeapView *previous = *current;
    *current = *heap;
    return previous;
}
