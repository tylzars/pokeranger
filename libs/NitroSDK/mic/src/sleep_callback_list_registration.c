#include "sleep_callback_list_registration.h"

extern PMSleepCallbackInfo *PMi_PreSleepCallbackList;
extern PMSleepCallbackInfo *PMi_PostSleepCallbackList;

void PrependPreSleepCallback(PMSleepCallbackInfo *info) {
    PMi_PrependList(&PMi_PreSleepCallbackList, info);
}

void AppendPostSleepCallback(PMSleepCallbackInfo *info) {
    PMi_AppendList(&PMi_PostSleepCallbackList, info);
}

void DeletePreSleepCallback(PMSleepCallbackInfo *info) {
    PMi_DeleteList(&PMi_PreSleepCallbackList, info);
}

void DeletePostSleepCallback(PMSleepCallbackInfo *info) {
    PMi_DeleteList(&PMi_PostSleepCallbackList, info);
}
