#pragma once

#include "types.h"
#include "File/data_file_entry_get.h"

u8 *FindDataFileEntry(DataFile *dataFile, const char *name, ...);
