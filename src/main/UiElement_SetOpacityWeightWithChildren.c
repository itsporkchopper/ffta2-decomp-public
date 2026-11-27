#include "types.h"
typedef struct { u32 id : 8; u32 p1 : 11; u32 kind : 3; u32 b22 : 1; u32 p2 : 4; u32 b27 : 1; } Fl;
typedef struct { u32 pad[2]; Fl fl; } Ch;
typedef struct { u8 pad[4]; u8 f4; } D;
typedef struct { u32 pad; Ch **arr; } X;
typedef struct { D *d; X *x; Fl fl; u8 pad[0x12]; u16 f1e; } O;
void UiElement_SetOpacityWeightWithChildren(O *o, u32 v)
{
    u8 n = v & 0x1f;
    X *x;
    s32 i;
    s32 base;
    o->fl.id = n;
    x = o->x;
    base = o->d->f4 + 1;
    i = base;
    goto c;
b:
    x->arr[i]->fl.id = n;
    i++;
c:
    if (i < base + o->f1e) goto b;
}
