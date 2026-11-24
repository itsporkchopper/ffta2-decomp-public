#include "types.h"
typedef struct { u8 pad[4]; s16 id; } C;
extern void func_0203a24c(C *);
extern void Mem_FreeAny(C *);
extern void EfxNode_ReleaseBySerial(s32);
void EfxSequence_ReleaseCommandBySerial(C **l, s32 v) {
    s32 i;
    if (l == 0) return;
    i = 0;
    goto cond;
body:
    if (l[i] != 0 && v == l[i]->id) {
        func_0203a24c(l[i]);
        Mem_FreeAny(l[i]);
        l[i] = 0;
        goto out;
    }
    i++;
cond:
    if (i < 0x18) goto body;
out:
    EfxNode_ReleaseBySerial(v);
}
