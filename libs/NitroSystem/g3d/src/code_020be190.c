#include "code_020bdd28.h"
#include "code_020be190.h"

NNSSndArc *NNS_SndArcSetCurrent(NNSSndArc *arc) {
    NNSSndArc *previousArc = sCurrent;

    sCurrent = arc;
    return previousArc;
}
