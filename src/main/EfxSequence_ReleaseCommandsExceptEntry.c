#include "types.h"
typedef struct { u8 pad[4]; s16 id; } C;
extern void EfxCommand_NoopCleanup(C *);
extern void Mem_FreeAny(C *);
extern void EfxNode_ReleaseExceptSerial(s32);
void EfxSequence_ReleaseCommandsExceptEntry(C **l, C *k) {
    s32 i;
    if (l == 0 || k == 0) return;
    i = 0;
    goto cond;
body:
    if (l[i] != 0 && l[i] != k) {
        EfxCommand_NoopCleanup(l[i]);
        Mem_FreeAny(l[i]);
        l[i] = 0;
    }
    i++;
cond:
    if (i < 0x18) goto body;
    EfxNode_ReleaseExceptSerial(k->id);
}
