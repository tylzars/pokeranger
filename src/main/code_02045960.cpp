#include "main/code_02045960.h"

int GetSegmentAnimSet(int kind) {
    switch (kind) {
        case 0:
            return 0;
        case 5:
            return 1;
    }
    return 0;
}

Unk020079b0 *InitBillboardAnimator(Unk020079b0 *animator) {
    func_020079b0(animator);
    return animator;
}
