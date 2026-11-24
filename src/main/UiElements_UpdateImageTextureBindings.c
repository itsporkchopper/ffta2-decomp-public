#include "types.h"

typedef struct {
    u8 pad0[0x14];
    u8 b14;
} D;

typedef struct {
    D *d;
    u8 pad4[4];
    u32 lo : 19;
    u32 t : 3;
    u32 hi : 10;
    u8 padc[8];
    void *f14;
} El;

typedef struct {
    u32 f0;
    El **arr;
    s32 n;
    void *fc;
} O;

extern void *func_020a3b8c(void *a, u32 b);

void UiElements_UpdateImageTextureBindings(O *o, s32 a)
{
    El *e;
    s32 i;
    u32 z;

    if (o == 0 || o->fc == 0 || o->arr == 0) {
        return;
    }
    z = 0;
    i = o->n - 1;
    goto cond;
body:
    {
        e = o->arr[i];
        if (e->t == 2) {
            if (a == 0) {
                e->f14 = (void *)z;
            } else {
                e->f14 = func_020a3b8c(o->fc, e->d->b14);
            }
        }
        i--;
    }
cond:
    if (i >= 0) goto body;
}
