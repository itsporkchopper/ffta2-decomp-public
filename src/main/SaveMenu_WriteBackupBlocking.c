#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*cb)(s32);
} O;

extern void Sleep_SetEnabled(s32 a);
extern void CARD_LockBackup(u32 a);
extern void CARD_UnlockBackup(u32 a);
extern void CARDi_RequestStreamCommand(void *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern s32 CARD_TryWaitBackupAsync(void);
extern void CallbackQueue_WaitForVBlanks(s32 a);
extern s32 CARD_GetResultCode(void);

s32 SaveMenu_WriteBackupBlocking(O *o, u16 *h, void *a, s32 b, s32 c)
{
    s32 r;
    Sleep_SetEnabled(0);
    CARD_LockBackup(*h);
    CARDi_RequestStreamCommand(a, c, b, 0, 0, 1, 8, 0xa, 2);
    for (;;) {
        if (CARD_TryWaitBackupAsync() == 1) break;
        if (o == 0) CallbackQueue_WaitForVBlanks(1);
        else o->cb(1);
    }
    if (CARD_GetResultCode() != 0) r = 1; else r = 0;
    CARD_UnlockBackup(*h);
    Sleep_SetEnabled(1);
    return r;
}
