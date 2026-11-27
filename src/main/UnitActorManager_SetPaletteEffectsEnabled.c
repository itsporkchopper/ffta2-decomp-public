#include "types.h"
#pragma opt_common_subs off

extern void UnitActor_UpdatePaletteEffects(void *n, u32 a);

typedef struct N {
    struct N *next;
    u8 pad[0xda - 4];
    u16 da;
} N;

typedef struct {
    u8 pad[0x5a0+0x2000];
    N *head;
    u8 pad2[0x6ad - 0x5a4];
    u8 f0 : 1;
    u8 fa : 1;
    u8 f2 : 1;
    u8 fb : 1;
} S;

void UnitActorManager_SetPaletteEffectsEnabled(S *o, s32 v)
{
    u32 x;
    N *n;
    u8 f = (v == 0);
    o->fa = f;
    if (o->fa) {
        if (o->fb) {
            x = 0x1f;
        } else {
            x = 0;
        }
        x = (u8)x;
    } else {
        x = 0;
    }
    n = o->head;
    goto cond;
body:
    n->da &= ~0x200;
    UnitActor_UpdatePaletteEffects(n, x);
    n = n->next;
cond:
    if (n != 0) goto body;
}
