#include "main/code_020aee8c.h"

#pragma thumb off

HSN::HeapExpBuf::HeapExpBuf(u32 a)
    : std::auto_ptr<u8>(static_cast<u8 *>(func_020b20e8(a))), HeapExp((u32 *) get(), a) {}
