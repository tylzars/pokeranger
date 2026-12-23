#pragma once

#include "types.h"
#include "file_open_read_and_seek.h"
#include "File/compressible_file.h"

BOOL SeekFileFromStart(CompressibleFile *file, s32 offset, ...);
