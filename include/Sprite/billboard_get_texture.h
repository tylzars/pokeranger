#pragma once

#include "types.h"
#include "Graphics/texture_upload_or_queue.h"

struct Billboard;

TextureVram *GetBillboardTexture(Billboard &billboard);
