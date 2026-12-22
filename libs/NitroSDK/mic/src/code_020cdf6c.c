#include "code_020cdf6c.h"

extern PMSleepCallbackInfo *PMi_PreSleepCallbackList;
extern PMSleepCallbackInfo *PMi_PostSleepCallbackList;

void PrependPreSleepCallback(PMSleepCallbackInfo *a) {
    PMi_PrependList(&PMi_PreSleepCallbackList, a);
}

void AppendPostSleepCallback(PMSleepCallbackInfo *a) {
    PMi_AppendList(&PMi_PostSleepCallbackList, a);
}

void DeletePreSleepCallback(PMSleepCallbackInfo *a) {
    PMi_DeleteList(&PMi_PreSleepCallbackList, a);
}

void DeletePostSleepCallback(PMSleepCallbackInfo *a) {
    PMi_DeleteList(&PMi_PostSleepCallbackList, a);
}
