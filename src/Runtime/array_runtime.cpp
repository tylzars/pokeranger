#include "Runtime/array_runtime.h"
#include "Runtime/array_destroy_downward.h"
#include "Runtime/array_new.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "Runtime/array_construct_in_buffer.h"
#include "Runtime/array_construct.h"
#include "Runtime/array_element_destroy.h"
#include "Runtime/array_cleanup.h"
#include "Input/demo_pen_script.h"
#include "program_exit_and_flush_all.h"

#pragma thumb off

#pragma optimize_for_size off
#pragma exceptions on

void DestroyElementsDownTo(u8 *array, u8 *end, u32 size, void (*destructor)(void *)) {
    try {
        if (end <= array) {
            return;
        }
        do {
            end -= size;
            destructor(end);
        } while (end > array);
    } catch (...) {
        CallTerminateHandler();
    }
}

#pragma optimize_for_size off
#pragma exceptions on

extern "C" void *__cxa_vec_new(u32 count, u32 size, u32 header, void (*constructor)(void *),
                               void (*destructor)(void *)) {
    u8 *element;
    u8 *block;
    u8 *first;

    block = (u8 *) AllocBlock(count * size + header);
    if (block == NULL) {
        return NULL;
    }
    if (header != 0) {
        *(u32 *) (block + header - 4) = count;
        if (header >= 8) {
            *(u32 *) (block + header - 8) = size;
        }
    }
    if (constructor != NULL) {
        first = block + header;
        element = first;
        try {
            for (; count != 0; count--) {
                constructor(element);
                element += size;
            }
        } catch (...) {
            if (destructor != NULL) {
                DestroyElementsDownTo(first, element, size, destructor);
            }
            FreeBlock(block);
            throw;
        }
    }
    return block + header;
}

#pragma optimize_for_size off
#pragma exceptions on

u8 *ConstructArrayInBuffer(u8 *buffer, u32 count, u32 size, u32 header, void (*constructor)(void *),
                           void (*destructor)(void *)) {
    u8 *element;
    u8 *first;

    if (header != 0) {
        *(u32 *) (buffer + header - 4) = count;
        if (header >= 8) {
            *(u32 *) (buffer + header - 8) = size;
        }
    }
    if (constructor != NULL) {
        first = buffer + header;
        element = first;
        if (destructor != NULL) {
            try {
                for (; count != 0; count--) {
                    constructor(element);
                    element += size;
                }
            } catch (...) {
                DestroyElementsDownTo(first, element, size, destructor);
                throw;
            }
        } else {
            for (; count != 0; count--) {
                constructor(element);
                element += size;
            }
        }
    }
    return buffer + header;
}

#pragma optimize_for_size off
#pragma exceptions on

extern "C" void __cxa_vec_ctor(void *array, u32 count, u32 size, void (*constructor)(void *),
                               void (*destructor)(void *)) {
    if (constructor == NULL) {
        return;
    }
    u8 *first = (u8 *) array;
    if (destructor != NULL) {
        u8 *element;
        try {
            element = first;
            for (; count != 0; count--) {
                constructor(element);
                element += size;
            }
        } catch (...) {
            DestroyElementsDownTo(first, element, size, destructor);
            throw;
        }
    } else {
        for (; count != 0; count--) {
            constructor(first);
            first += size;
        }
    }
}

#pragma optimize_for_size off
#pragma exceptions on

void DestroyArrayElements(void *array, u32 count, u32 size, void (*destructor)(void *)) {
    u8 *element;

    if (destructor == NULL) {
        return;
    }
    element = (u8 *) array + count * size;
    try {
        for (; count != 0; count--) {
            element -= size;
            destructor(element);
        }
    } catch (...) {
        try {
            for (count--; count != 0; count--) {
                element -= size;
                destructor(element);
            }
        } catch (...) {
            CallTerminateHandler();
        }
        throw;
    }
}

#pragma optimize_for_size off
#pragma exceptions on

extern "C" void __cxa_vec_cleanup(void *array, u32 count, u32 size, void (*destructor)(void *)) {
    u8 *element;

    if (destructor == NULL) {
        return;
    }
    try {
        element = (u8 *) array + count * size;
        for (; count != 0; count--) {
            element -= size;
            destructor(element);
        }
    } catch (...) {
        CallTerminateHandler();
    }
}

#pragma optimize_for_size off
#pragma exceptions on

extern "C" void __cxa_vec_delete(void *array, u32 size, u32 header, void (*destructor)(void *)) {
    if (array == NULL) {
        return;
    }
    if (destructor != NULL) {
        DestroyArrayElements(array, ((u32 *) array)[-1], size, destructor);
    }
    FreeBlock((u8 *) array - header);
}

void DefaultTerminateHandler(void) {
    abort();
}

void CallTerminateHandler(void) {
    gTerminateHandler();
}

void (*gTerminateHandler)(void) = DefaultTerminateHandler;

#pragma thumb on
