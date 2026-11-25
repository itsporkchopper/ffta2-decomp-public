#include "types.h"
typedef struct { u32 id : 8; u32 p1 : 11; u32 kind : 3; u32 b22 : 1; u32 p2 : 4; u32 b27 : 1; } Fl;
typedef struct { u16 f0; u16 f2; u8 f4; } D;
typedef struct C { D *d; u32 pad; Fl fl; } Ch;
typedef struct { u32 pad; Ch **arr; } X;
typedef struct { D *d; X *x; Fl fl; u8 pad[0x11]; u8 f1d; } O;
extern s32 UiElement_GetAssociatedRecordSpan(Ch *);

s32 UiElement_GetAssociatedRecordSpan(Ch *c)
{
    O *o = (O *)c;
    D *d;
    X *x;
    s32 cnt;
    s32 n;
    s32 base;
    u32 id;
    s32 i;
    d = o->d;
    cnt = o->f1d;
    id = d->f0;
    x = o->x;
    base = d->f4 + 1;
    i = base;
    n = 0;
    goto c;
b:
    {
        Ch *ch = x->arr[i];
        if (id == ch->d->f2) {
            n++;
            if (ch->fl.kind == 1) {
                i += UiElement_GetAssociatedRecordSpan(ch);
            }
        }
    }
    i++;
c:
    if (n < cnt) goto b;
    return i - base;
}
