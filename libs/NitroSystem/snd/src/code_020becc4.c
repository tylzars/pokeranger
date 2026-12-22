#include "code_020becc4.h"
#include "code_020bdd28.h"
#include "code_020bdd44.h"
#include "code_020bea78.h"
#include "code_020beaf0.h"
#include "code_020be180.h"

NNSSndSeqData *func_020bee38(u32 a, NNSSndHeap *b, BOOL c) {
    NNSSndSeqData *r = ArcGetFileAddress(a);

    if (r == 0) {
        r = NNSi_SndArcLoadFile(a, SeqDisposeCallback, c ? ArcGetCurrent() : 0, a, b);
        if (c != 0 && r != 0) {
            ArcSetFileAddress(a, r);
        }
    }
    return r;
}

NNSSndSeqArc *func_020bedbc(u32 a, NNSSndHeap *b, BOOL c) {
    NNSSndSeqArc *r = ArcGetFileAddress(a);

    if (r == 0) {
        r = NNSi_SndArcLoadFile(a, SeqDisposeCallback, c ? ArcGetCurrent() : 0, a, b);
        if (c != 0 && r != 0) {
            ArcSetFileAddress(a, r);
        }
    }
    return r;
}

SNDBankData *func_020bed40(u32 a, NNSSndHeap *b, BOOL c) {
    SNDBankData *r = ArcGetFileAddress(a);

    if (r == 0) {
        r = NNSi_SndArcLoadFile(a, func_020beab4, c ? ArcGetCurrent() : 0, a, b);
        if (c != 0 && r != 0) {
            ArcSetFileAddress(a, r);
        }
    }
    return r;
}

SNDWaveArc *func_020becc4(u32 a, NNSSndHeap *b, BOOL c) {
    SNDWaveArc *r = ArcGetFileAddress(a);

    if (r == 0) {
        r = NNSi_SndArcLoadFile(a, func_020bea78, c ? ArcGetCurrent() : 0, a, b);
        if (c != 0 && r != 0) {
            ArcSetFileAddress(a, r);
        }
    }
    return r;
}
