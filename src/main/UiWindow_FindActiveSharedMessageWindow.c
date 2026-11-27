#include "types.h"

typedef struct Obj {
    u8 pad0[0x7c];
    s32 f7c;
    u8 pad80[0x18];
    s32 f98_0 : 1;
    s32 f98_1 : 1;
    s32 f98_2 : 1;
    s32 f98_3 : 1;
    s32 f98_4 : 1;
    s32 f98_5 : 1;
    s32 f98_6 : 1;
    s32 f98_7 : 1;
} Obj;

extern Obj *gUiWindowSharedUnitFaceTextWindowsStorage[][2];

Obj *UiWindow_FindActiveSharedMessageWindow(s32 id)
{
    s32 i;
    Obj *o;
    s32 k;

    if (id >= 2) id = 0;
    switch (id) { default: k = 1; break; case 0: k = 0; }
    i = 0;
    goto cond;
body:
    o = gUiWindowSharedUnitFaceTextWindowsStorage[(u8)k][i];
    if (o != 0) {
        if (o->f98_7 == 0 && o->f7c == id) return o;
    }
    i++;
cond:
    if (i < 2) goto body;
    return 0;
}
