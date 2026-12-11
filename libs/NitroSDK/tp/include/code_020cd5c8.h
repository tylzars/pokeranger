#pragma once

#include "registers.h"
#include "types.h"
#include "file_archive_access_2.h"
#include "touch_panel_sampling.h"

#ifdef __cplusplus
extern "C" {
#endif

void TP_RequestAutoSamplingStartAsync(u32 vcount, u32 frequence, TPData *samplingBufs, u32 bufSize);
void TP_SetCalibrateParam(TPCalibrateParam *param);

#ifdef __cplusplus
}
#endif
