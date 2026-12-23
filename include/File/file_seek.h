#pragma once

#include "types.h"
#include "code_020cb8fc.h"
#include "File/compressible_file_open.h"

BOOL SeekFileFromStart(CompressibleFile *file, s32 offset, ...);
