#include "main/code_0200140c.h"

HeapView *ExchangeWord(HeapView **current, HeapView **heap) {
    HeapView *previous = *current;
    *current = *heap;
    return previous;
}
