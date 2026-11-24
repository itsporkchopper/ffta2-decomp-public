#include "types.h"
typedef struct { u32 id : 8; u32 p1 : 11; u32 kind : 3; u32 b22 : 1; u32 p2 : 3; u32 b26 : 1; u32 b27 : 1; } Fl;
typedef struct { u32 pad[2]; Fl fl; } Ch;
typedef struct { u8 pad[4]; u8 f4; u8 pad2[0xc]; u8 f11; s16 f12; } D;
typedef struct { u32 pad; Ch **arr; } X;
typedef struct { D *d; X *x; Fl fl; u8 pad[0x11]; u8 f1d; } O;
extern void UiNumber_UpdateDigitImages(Ch *, s32, u32, u32, u32);
void UiNumber_SetValue(O *o, u32 a, u32 b)
{
    D *d = o->d;
    u32 base;
    X *x;
    if (d->f11 != 1) {
        return;
    }
    base = d->f4 + 1;
    x = o->x;
    if (a == 0) {
        if (o->fl.b26) {
            a |= 1;
        }
    }
    UiNumber_UpdateDigitImages(x->arr[base], d->f12, o->f1d, a, b);
}
