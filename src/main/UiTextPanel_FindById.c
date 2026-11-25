#include "types.h"

typedef struct Obj {
    u8 pad0[0x7c];
    s32 f7c;
} Obj;

typedef struct Gl {
    u8 pad[0x14];
    u8 *f14;
} Gl;

extern Gl gUiWindows;
extern s32 UiTextPanel_IsInUse(Obj *o);

Obj *UiTextPanel_FindById(s32 a)
{
    s32 i;
    Obj *o;

    if (gUiWindows.f14 == 0) return 0;
    i = 0;
    goto cond;
body:
    o = ((Obj **)(gUiWindows.f14 + 0x8c))[i];
    if (UiTextPanel_IsInUse(o) != 0) {
        if (o->f7c == a) return o;
    }
    i++;
cond:
    if (i < 6) goto body;
    return 0;
}
