#include "code_020becc4.h"
#include "code_020bdd28.h"
#include "code_020bdd44.h"
#include "code_020bea78.h"
#include "code_020beaf0.h"
#include "code_020be180.h"

SNDWaveArc *func_020becc4(u32 a, NNSSndHeap *b, BOOL c) {
    SNDWaveArc *r = func_020bdd44(a);

    if (r == 0) {
        r = NNSi_SndArcLoadFile(a, func_020bea78, c ? func_020be180() : 0, a, b);
        if (c != 0 && r != 0) {
            func_020bdd28(a, r);
        }
    }
    return r;
}

SNDBankData *func_020bed40(u32 a, NNSSndHeap *b, BOOL c) {
    SNDBankData *r = func_020bdd44(a);

    if (r == 0) {
        r = NNSi_SndArcLoadFile(a, func_020beab4, c ? func_020be180() : 0, a, b);
        if (c != 0 && r != 0) {
            func_020bdd28(a, r);
        }
    }
    return r;
}

NNSSndSeqArc *func_020bedbc(u32 a, NNSSndHeap *b, BOOL c) {
    NNSSndSeqArc *r = func_020bdd44(a);

    if (r == 0) {
        r = NNSi_SndArcLoadFile(a, SeqDisposeCallback, c ? func_020be180() : 0, a, b);
        if (c != 0 && r != 0) {
            func_020bdd28(a, r);
        }
    }
    return r;
}

NNSSndSeqData *func_020bee38(u32 a, NNSSndHeap *b, BOOL c) {
    NNSSndSeqData *r = func_020bdd44(a);

    if (r == 0) {
        r = NNSi_SndArcLoadFile(a, SeqDisposeCallback, c ? func_020be180() : 0, a, b);
        if (c != 0 && r != 0) {
            func_020bdd28(a, r);
        }
    }
    return r;
}
