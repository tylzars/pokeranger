#include "code_020bf8c4.h"
#include "code_020bfaf0.h"
#include "code_020c6418.h"
#include "code_020c6e34.h"
#include "code_020c6ea4.h"

// Loader thread: waits to be woken and runs the queued load commands.
void StrmWorkerLoop(void *arg) {
    StrmThread *worker = arg;
    LoadCommand *command;

    for (;;) {
        SleepThread(&worker->mThreadQueue);
        for (;;) {
            LockMutex(&worker->mMutex);
            command = PopLoadCommand(&worker->mCommandList);
            if (command == 0) {
                UnlockMutex(&worker->mMutex);
                break;
            }
            ExecLoadCommand(command);
            FreeCommandBuffer(command);
            UnlockMutex(&worker->mMutex);
        }
    }
}
