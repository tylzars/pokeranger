#include "code_020beaf0.h"
#include "code_020be190.h"
#include "sound_command_requests.h"

static SNDWaveArc sWaveArcHeader;

NNSSndArc *ArcGetCurrent(void);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
void ArcSetFileAddress(u32 fileId, void *address);
void MI_CpuFill8(void *dstp, u32 b, u32 c);
void WaveArcTableDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
void DC_StoreRange(const void *startAddr, u32 nBytes);
void *NNS_SndHeapAlloc(NNSSndHeap *heap, u32 size, NNSSndHeapDisposeCallback callback, void *data1, u32 data2);
s32 func_020bdd8c(u32 fileId, void *buffer, u32 size, u32 offset);
void *ArcGetFileAddress(u32 fileId);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

// Loads the wave archive header and tables; the waves load one by one.
SNDWaveArc *LoadWaveArcTable(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    SNDWaveArc *tableArc;
    u32 len;
    u32 offsetBytes;
    s32 bytesRead;

    tableArc = ArcGetFileAddress(fileId);
    if (tableArc == 0) {
        if (func_020bdd8c(fileId, &sWaveArcHeader, 0x3c, 0) != 0x3c) {
            return 0;
        }
        offsetBytes = sWaveArcHeader.mWaveCount * 4;
        len = offsetBytes * 2 + 0x3c;
        if (heap == 0) {
            return 0;
        }
        tableArc =
            NNS_SndHeapAlloc(heap, len + 0x20, WaveArcTableDisposeCallback, bSetAddr ? ArcGetCurrent() : 0, fileId);
        if (tableArc == 0) {
            return 0;
        }
        bytesRead = func_020bdd8c(fileId, tableArc, offsetBytes + 0x3c, 0);
        if (bytesRead != offsetBytes + 0x3c) {
            return 0;
        }
        MI_CpuCopy8(tableArc->mWaveOffset, tableArc->mWaveOffset + tableArc->mWaveCount, offsetBytes);
        MI_CpuFill8(tableArc->mWaveOffset, 0, offsetBytes);
        DC_StoreRange(tableArc, len);
        if (bSetAddr != 0) {
            ArcSetFileAddress(fileId, tableArc);
        }
    }
    return tableArc;
}

// Clears the file address when mem is still the loaded copy.
void DisposeCallback(void *mem, NNSSndArc *arc, u32 fileId) {
    NNSSndArc *previousArc;
    u32 enabled;

    if (arc == 0) {
        return;
    }
    enabled = OS_DisableInterrupts();
    previousArc = NNS_SndArcSetCurrent(arc);
    if (mem == ArcGetFileAddress(fileId)) {
        ArcSetFileAddress(fileId, 0);
    }
    NNS_SndArcSetCurrent(previousArc);
    OS_RestoreInterrupts(enabled);
}

void SeqDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    DisposeCallback(mem, data1, data2);
    SND_InvalidateSeqData(mem, (u8 *) mem + size);
}
