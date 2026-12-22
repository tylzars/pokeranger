#pragma once

#include "types.h"
#include "main/code_02000dd8.h"
#include "main/code_020b20e8.h"
#include <memory>

namespace HSN {

class HeapExpBuf : private std::auto_ptr<u8>, public HeapExp {
public:
    HeapExpBuf(u32 a);
    virtual ~HeapExpBuf();
};

} // namespace HSN
