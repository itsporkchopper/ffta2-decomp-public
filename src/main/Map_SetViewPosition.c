#include "types.h"
typedef struct { u32 p[3]; u32 f0c; u8 q[0x68 - 0x10]; u8 f68[0x5c]; s32 fc4; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized(void);
extern void MapView_SetPosition(void *, s32, s32);
extern void MapView_CancelMove(void *);
s32 Map_SetViewPosition(s32 a, s32 b)
{
    if (Map_IsInitialized() == 0) return 0;
    if (((gMapControl->fc4 << 29) >> 31) != 0) return 0;
    MapView_SetPosition(gMapControl, a, b);
    MapView_CancelMove(gMapControl->f68);
    gMapControl->f0c |= 0x80;
    return 1;
}
