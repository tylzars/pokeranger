#pragma once

#include "types.h"
#include "console_type_detection.h"
#include "file_and_archive_types.h"

typedef struct OverlayTableImage {
    /* 00 */ u32 mData;
    /* 04 */ u32 mSize;
} OverlayTableImage;

// Callback of a card or backup transfer; it is called with the argument stored beside it.
typedef void (*CARDCallback)(void *arg);

#ifdef __cplusplus
extern "C" {
#endif

s32 IsAvailable(void);
void FS_Init(u32 dmaNo);
u32 FS_TryLoadTable(u32 mem, u32 size);
u32 SetDefaultFsDma(u32 dmaNo);
void FSi_InitRom(u32 dmaNo);
FSResult FSi_EmptyArchiveProc(FSFile *file, FSCommandType command);
s32 ReadDummyCallback(FSArchive *arc, void *dst, u32 src, u32 len);
FSResult FSi_RomArchiveProc(FSFile *file, FSCommandType command);
s32 WriteDummyCallback(FSArchive *arc, const void *src, u32 dst, u32 len);
FSResult FSi_ReadRomCallback(FSArchive *archive, void *dst, u32 src, u32 len);
void OnRomReadDone(void *arc);

static inline const CARDRomRegion *GetNameTableRegion(void) {
    return (const CARDRomRegion *) 0x027ffe40;
}

static inline const CARDRomRegion *GetFileTableRegion(void) {
    return (const CARDRomRegion *) 0x027ffe48;
}

#ifdef __cplusplus
}
#endif

extern u32 is_init;
extern u32 fsi_card_lock_id;
extern u32 fsi_default_dma_no;
extern OverlayTableImage fsi_ovt9;
extern OverlayTableImage fsi_ovt7;
extern FSArchive fsi_arc_rom;
