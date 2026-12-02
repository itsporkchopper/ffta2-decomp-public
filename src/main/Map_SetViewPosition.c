#include "types.h"
typedef struct {
    u32 pad0[3];
    u32 runtimeFlags;
    u8 pad10[0x68 - 0x10];
    u8 viewMoveState[0x5c];
    u32 viewFitFlags;
} MapViewPositionControlView;
extern MapViewPositionControlView *gMapControl;
extern s32 Map_IsInitialized(void);
extern void MapView_SetPosition(void *, s32, s32);
extern void MapView_CancelMove(void *);
s32 Map_SetViewPosition(s32 viewX, s32 viewY)
{
    if (Map_IsInitialized() == 0) return 0;
    if (((s32)(gMapControl->viewFitFlags << 29) >> 31) != 0) return 0;
    MapView_SetPosition(gMapControl, viewX, viewY);
    MapView_CancelMove(gMapControl->viewMoveState);
    gMapControl->runtimeFlags |= 0x80;
    return 1;
}
