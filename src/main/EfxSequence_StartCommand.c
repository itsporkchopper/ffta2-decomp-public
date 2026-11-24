#include "types.h"

typedef struct { u8 pad0[4]; s16 id; u8 pad6[7]; u8 f0d, f0e, f0f; } C;
typedef struct { C *c[0x18]; u8 pad[0xe]; s8 n; } L;
extern L *data_02128f3c;
extern C *Mem_AllocTailByCategory(s32, s32);
extern void EfxCommand_Init(C *, s32, s32, s32);
extern s32 func_0203a254(C *, s32);
extern void func_0203a24c(C *);
extern void Mem_FreeAny(C *);

s32 EfxSequence_StartCommand(L *l, s32 a, u8 b, u8 c, u8 d) {
    s32 i;
    data_02128f3c = l;
    if (a == 0) return 0;
    i = 0;
    goto cond;
body:
    if (l->c[i] == 0) {
        l->c[i] = Mem_AllocTailByCategory(0x10, 0);
        EfxCommand_Init(l->c[i], a, l->n, -1);
        l->c[i]->f0d = b;
        l->c[i]->f0e = c;
        l->c[i]->f0f = d;
        if (func_0203a254(l->c[i], i) == 0) {
            if (l->c[i] != 0) {
                func_0203a24c(l->c[i]);
                Mem_FreeAny(l->c[i]);
                l->c[i] = 0;
            }
            l->n++;
            return 0;
        }
        goto done;
    }
    i++;
cond:
    if (i < 0x18) goto body;
done:
    l->n++;
    return l->c[i]->id;
}
