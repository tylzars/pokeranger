#include "code_020becc4.h"
#include "code_020bdd28.h"
#include "code_020bdd44.h"
#include "code_020bea78.h"
#include "code_020beaf0.h"
#include "code_020be180.h"

NNSSndSeqData *LoadSeq(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    NNSSndSeqData *seqData = ArcGetFileAddress(fileId);

    if (seqData == NULL) {
        seqData = NNSi_SndArcLoadFile(fileId, SeqDisposeCallback, bSetAddr ? ArcGetCurrent() : NULL, fileId, heap);
        if (bSetAddr != 0 && seqData != NULL) {
            ArcSetFileAddress(fileId, seqData);
        }
    }
    return seqData;
}

NNSSndSeqArc *LoadSeqArc(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    NNSSndSeqArc *seqArc = ArcGetFileAddress(fileId);

    if (seqArc == NULL) {
        seqArc = NNSi_SndArcLoadFile(fileId, SeqDisposeCallback, bSetAddr ? ArcGetCurrent() : NULL, fileId, heap);
        if (bSetAddr != 0 && seqArc != NULL) {
            ArcSetFileAddress(fileId, seqArc);
        }
    }
    return seqArc;
}

SNDBankData *LoadBank(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    SNDBankData *bank = ArcGetFileAddress(fileId);

    if (bank == NULL) {
        bank = NNSi_SndArcLoadFile(fileId, BankDisposeCallback, bSetAddr ? ArcGetCurrent() : NULL, fileId, heap);
        if (bSetAddr != 0 && bank != NULL) {
            ArcSetFileAddress(fileId, bank);
        }
    }
    return bank;
}

SNDWaveArc *LoadWaveArc(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    SNDWaveArc *waveArc = ArcGetFileAddress(fileId);

    if (waveArc == NULL) {
        waveArc = NNSi_SndArcLoadFile(fileId, WaveArcDisposeCallback, bSetAddr ? ArcGetCurrent() : NULL, fileId, heap);
        if (bSetAddr != 0 && waveArc != NULL) {
            ArcSetFileAddress(fileId, waveArc);
        }
    }
    return waveArc;
}
