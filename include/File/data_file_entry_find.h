#pragma once

#include "types.h"
#include "File/data_file_entry_get.h"

u8 *FindDataFileEntry(DataFile *dataFile, const char *name, ...);

// A data file entry read as a BG or object description, found by name.
inline BgDesc *FindBgDesc(DataFile *dataFile, const char *name) {
    return (BgDesc *) FindDataFileEntry(dataFile, name);
}

inline ObjDescEntry *FindObjDesc(DataFile *dataFile, const char *name) {
    return (ObjDescEntry *) FindDataFileEntry(dataFile, name);
}
