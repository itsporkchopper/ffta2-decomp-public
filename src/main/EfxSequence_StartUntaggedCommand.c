#include "types.h"

typedef struct {
    void *a[0x18];
    void *f60;
    s32 f64;
    s32 f68;
    s8 b0 : 1;
    s8 b1 : 1;
    s8 b2 : 1;
    s8 pad6c : 5;
    s8 f6d;
    s8 f6e;
} O;
extern O *gEfxCurrentSequenceContext;
extern void *Mem_AllocTailByCategory(s32, s32);
extern void EfxCommand_Init(void *, void *, s32, s32);
extern s32 EfxCommand_StartPlayback(void *, s32);
extern void func_0203a24c(void *);
extern void Mem_FreeAny(void *);

void EfxSequence_StartUntaggedCommand(O *o, void *p, s32 r)
{
    s32 i;
    gEfxCurrentSequenceContext = o;
    if (p == 0) return;
    i = 0;
    goto cond;
body:
    if (o->a[i] == 0) {
        o->a[i] = Mem_AllocTailByCategory(0x10, 0);
        if (r == -1) {
            if (o->b0 == 0) r = 0;
        }
        EfxCommand_Init(o->a[i], p, o->f6e, r);
        ((u8 *)o->a[i])[0xd] = 0;
        if (EfxCommand_StartPlayback(o->a[i], i) == 0) {
            if (o->a[i] != 0) {
                func_0203a24c(o->a[i]);
                Mem_FreeAny(o->a[i]);
                o->a[i] = 0;
            }
            o->f6e++;
            return;
        }
        goto done;
    }
    i++;
cond:
    if (i < 0x18) goto body;
done:
    o->f6e++;
}
