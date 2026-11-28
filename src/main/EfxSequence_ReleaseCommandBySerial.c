#include "types.h"
typedef struct { u8 pad[4]; s16 serial; } C;
extern void EfxCommand_NoopCleanup(C *);
extern void Mem_FreeAny(C *);
extern void EfxNode_ReleaseBySerial(s32);
void EfxSequence_ReleaseCommandBySerial(C **commands, s32 serial) {
    s32 i;
    if (commands == 0) return;
    i = 0;
    goto cond;
body:
    if (commands[i] != 0 && serial == commands[i]->serial) {
        EfxCommand_NoopCleanup(commands[i]);
        Mem_FreeAny(commands[i]);
        commands[i] = 0;
        goto out;
    }
    i++;
cond:
    if (i < 0x18) goto body;
out:
    EfxNode_ReleaseBySerial(serial);
}
