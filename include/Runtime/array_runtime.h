#pragma once

#include "types.h"

extern void (*gTerminateHandler)(void);

extern "C" void CallTerminateHandler(void);
void DefaultTerminateHandler(void);
extern "C" void __cxa_vec_delete(void *array, u32 size, u32 header, void (*destructor)(void *));

extern "C" void __cxa_vec_cleanup(void *array, u32 count, u32 size, void (*destructor)(void *));

void DestructArrayElements(void *array, u32 count, u32 size, void (*destructor)(void *));

extern "C" void __cxa_vec_ctor(void *array, u32 count, u32 size, void (*constructor)(void *),
                               void (*destructor)(void *));

u8 *ConstructArrayInBuffer(u8 *buffer, u32 count, u32 size, u32 header, void (*constructor)(void *),
                           void (*destructor)(void *));

extern "C" void *__cxa_vec_new(u32 count, u32 size, u32 header, void (*constructor)(void *),
                               void (*destructor)(void *));

void DestructElementsDownTo(u8 *array, u8 *end, u32 size, void (*destructor)(void *));
