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

BillboardAnimator *InitBillboardAnimator(BillboardAnimator *animator) {
    ResetBillboardAnimator(animator);
    return animator;
}
