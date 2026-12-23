#pragma once

#include "types.h"
#include "File/compressible_file_open.h"

CompressibleFile *InitAndOpenFile(CompressibleFile *file, const char *path, ...);
