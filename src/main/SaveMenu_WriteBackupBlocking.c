#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*yield)(s32);
} O;

extern void Sleep_SetEnabled(s32 enabled);
extern void CARD_LockBackup(u32 a);
extern void CARD_UnlockBackup(u32 a);
extern void CARDi_RequestStreamCommand(void *sourceAddress, s32 destinationAddress, s32 byteCount, s32 completionCallbackAddress, s32 callbackArgument, s32 asynchronous, s32 commandId, s32 requestAttemptLimit, s32 i);
extern s32 CARD_TryWaitBackupAsync(void);
extern void CallbackQueue_WaitForVBlanks(s32 requestedVBlankCount);
extern s32 CARD_GetResultCode(void);

s32 SaveMenu_WriteBackupBlocking(O *task, u16 *backupLockIdAddress, void *sourceBuffer, s32 byteCount, s32 backupOffset)
{
    s32 failed;
    Sleep_SetEnabled(0);
    CARD_LockBackup(*backupLockIdAddress);
    CARDi_RequestStreamCommand(sourceBuffer, backupOffset, byteCount, 0, 0, 1, 8, 0xa, 2);
    for (;;) {
        if (CARD_TryWaitBackupAsync() == 1) break;
        if (task == 0) CallbackQueue_WaitForVBlanks(1);
        else task->yield(1);
    }
    if (CARD_GetResultCode() != 0) failed = 1; else failed = 0;
    CARD_UnlockBackup(*backupLockIdAddress);
    Sleep_SetEnabled(1);
    return failed;
}
