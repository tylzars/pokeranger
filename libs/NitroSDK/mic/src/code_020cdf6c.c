#include "code_020cdf6c.h"

extern PMSleepCallbackInfo *PMi_PreSleepCallbackList;
extern PMSleepCallbackInfo *PMi_PostSleepCallbackList;

void func_020cdfb4(PMSleepCallbackInfo *a) {
    PMi_PrependList(&PMi_PreSleepCallbackList, a);
}

void func_020cdf9c(PMSleepCallbackInfo *a) {
    PMi_AppendList(&PMi_PostSleepCallbackList, a);
}

void func_020cdf84(PMSleepCallbackInfo *a) {
    PMi_DeleteList(&PMi_PreSleepCallbackList, a);
}

void func_020cdf6c(PMSleepCallbackInfo *a) {
    PMi_DeleteList(&PMi_PostSleepCallbackList, a);
}
