#include "main/code_0200140c.h"

UnkStruct_020b2690 *func_0200140c(UnkStruct_020b2690 **current, UnkStruct_020b2690 **heap) {
    UnkStruct_020b2690 *previous = *current;
    *current = *heap;
    return previous;
}
