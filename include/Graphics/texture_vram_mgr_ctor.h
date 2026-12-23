#pragma once

#include "types.h"
#include "Runtime/array_construct_in_buffer.h"
#include "Graphics/texture_vram_mgr.h"

VramRef *DestructVramRef(VramRef *ref);
void ConstructVramRef(VramRef *ref);
