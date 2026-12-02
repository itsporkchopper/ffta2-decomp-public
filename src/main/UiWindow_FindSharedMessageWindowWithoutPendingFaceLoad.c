#include "types.h"

typedef struct Obj {
    u8 pad0[0x98];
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

Obj *UiWindow_FindSharedMessageWindowWithoutPendingFaceLoad(s32 sharedWindowId)
{
    s32 i;
    s32 k;

    if (sharedWindowId >= 2) sharedWindowId = 0;
    switch (sharedWindowId) { default: k = 1; break; case 0: k = 0; }
    i = 0;
    goto cond;
body:
    if (gUiWindowSharedUnitFaceTextWindowsStorage[(u8)k][i]->f98_6 == 0) return (Obj *)gUiWindowSharedUnitFaceTextWindowsStorage[(u8)k][i];
    i++;
cond:
    if (i < 2) goto body;
    return 0;
}
