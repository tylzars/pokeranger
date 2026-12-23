#include "main/code_020aee8c.h"

#pragma thumb off

HSN::HeapExpBuf::HeapExpBuf(u32 size)
    : std::auto_ptr<u8>(static_cast<u8 *>(AllocBlock(size))), HeapExp((u32 *) get(), size) {}
