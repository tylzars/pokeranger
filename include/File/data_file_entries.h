#pragma once

#include "types.h"
#include "File/data_file.h"

struct BgDesc;
struct ObjDescEntry;

u8 *GetDataFileEntry(DataFile *dataFile, u32 index);

// A data file entry read as a BG or object description, found by index.
inline BgDesc *GetBgDesc(DataFile *dataFile, u32 index) {
    return (BgDesc *) GetDataFileEntry(dataFile, index);
}

inline ObjDescEntry *GetObjDesc(DataFile *dataFile, u32 index) {
    return (ObjDescEntry *) GetDataFileEntry(dataFile, index);
}

u8 *FindDataFileEntry(DataFile *dataFile, const char *name, ...);

// A data file entry read as a BG or object description, found by name.
inline BgDesc *FindBgDesc(DataFile *dataFile, const char *name) {
    return (BgDesc *) FindDataFileEntry(dataFile, name);
}

inline ObjDescEntry *FindObjDesc(DataFile *dataFile, const char *name) {
    return (ObjDescEntry *) FindDataFileEntry(dataFile, name);
}

void RelocateDataFile(DataFile *dataFile);
void ClearDataFile(DataFile *dataFile);
