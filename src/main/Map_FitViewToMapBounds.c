#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "map_projection.h"
typedef struct { u8 valid; u8 tileHeight; u8 pad[2]; u32 flags; u32 x; } TileInfo;
typedef struct { u8 pad[0xa8]; u8 viewScaleStepper[0x18]; u32 viewScaleSineAmplitude; s32 linearViewScaleInterpolation : 1; s32 viewScaleStepDeferred : 1; s32 viewFitActive : 1; s32 viewScaleInterpolationActive : 1; } MapViewFitContextPrefixView;
typedef struct { u8 pad[0xc4]; u32 viewFitFlags; } MapViewFitFlagsView;
#include "save_data.h"
extern MapViewFitContextPrefixView *gMapControl;
extern s32 Map_IsLoaded();
extern void Map_GetViewBounds(s16 *);
extern s32 Map_GetTileBounds(u8 *);
extern s32 Map_GetTileInfo(TileInfo *, u32, u32);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk();
extern u32 _u32_div_f(u32, u32);
extern s32 _s32_div_f(s32, s32);
extern void Map_SetViewPosition(s32, s32);
extern void Map_SetViewScale(u32);
extern void MI_CpuFill8();
extern void Map_MoveViewPosition();
extern void LineStepper_Init();

void Map_FitViewToMapBounds(u32 stepCount)
{
    struct { s16 depth, screenY, screenX; s16 viewBounds[4]; u8 tileBounds[4]; u8 pad[2]; TileInfo tileInfo; } fitWorkspace;
    s16 minimumScreenY;
    u32 x, y;
    u32 viewScaleFx12;
    s32 t;

    if (Map_IsLoaded() == 0) return;
    Map_GetViewBounds(fitWorkspace.viewBounds);
    minimumScreenY = 0x300;
    if (Map_GetTileBounds(fitWorkspace.tileBounds) != 0) {
        y = fitWorkspace.tileBounds[1];
        goto ycond;
ybody:
        x = fitWorkspace.tileBounds[0];
        goto xcond;
xbody:
        if (Map_GetTileInfo(&fitWorkspace.tileInfo, x & 0xff, y & 0xff) != 0) {
            if ((fitWorkspace.tileInfo.flags & 0xd) == 0) {
                Map_ProjectTilePosition(&fitWorkspace.screenX, &fitWorkspace.screenY, &fitWorkspace.depth, (s16)x, fitWorkspace.tileInfo.tileHeight, (s16)y);
                if (fitWorkspace.screenY < minimumScreenY) minimumScreenY = fitWorkspace.screenY;
            }
        }
        x++;
xcond:
        if (x < (u32)(fitWorkspace.tileBounds[0] + fitWorkspace.tileBounds[2])) goto xbody;
        y++;
ycond:
        if (y < (u32)(fitWorkspace.tileBounds[1] + fitWorkspace.tileBounds[3])) goto ybody;
    }
    if (minimumScreenY != 0x300) {
        if (SaveData_GetSecondaryBlockThunk()->controlFlags.bit10 != 0) minimumScreenY -= 0x40;
        else minimumScreenY -= 0x20;
        if (minimumScreenY < fitWorkspace.viewBounds[1]) fitWorkspace.viewBounds[1] = minimumScreenY;
    }
    fitWorkspace.viewBounds[3] += 4;
    x = fitWorkspace.viewBounds[2] - fitWorkspace.viewBounds[0];
    y = fitWorkspace.viewBounds[3] - fitWorkspace.viewBounds[1];
    viewScaleFx12 = _u32_div_f(0x100000, x);
    t = _u32_div_f(0xc0000, y);
    if (viewScaleFx12 >= (u32)t) viewScaleFx12 = t;
    t = 0x100 - ((x * viewScaleFx12) >> 12);
    fitWorkspace.viewBounds[0] = fitWorkspace.viewBounds[0] - _s32_div_f((t / 2) << 12, viewScaleFx12);
    t = 0xc0 - ((y * viewScaleFx12) >> 12);
    fitWorkspace.viewBounds[1] = fitWorkspace.viewBounds[1] - _s32_div_f((t / 2) << 12, viewScaleFx12);
    ((MapViewFitFlagsView *)gMapControl)->viewFitFlags = 0;
    if (stepCount <= 1) {
        Map_SetViewPosition(fitWorkspace.viewBounds[0], fitWorkspace.viewBounds[1]);
        Map_SetViewScale(viewScaleFx12);
        MI_CpuFill8(gMapControl->viewScaleStepper, 0, 0x16);
    } else {
        gMapControl->linearViewScaleInterpolation = 1;
        if (gMapControl->linearViewScaleInterpolation != 0) {
            Map_MoveViewPosition(fitWorkspace.viewBounds[0], fitWorkspace.viewBounds[1], stepCount, 0, 1);
            LineStepper_Init(gMapControl->viewScaleStepper, 0x1000, 0, (s16)viewScaleFx12, (s16)stepCount);
            gMapControl->viewScaleSineAmplitude = 0;
        } else {
            Map_MoveViewPosition(fitWorkspace.viewBounds[0], fitWorkspace.viewBounds[1], stepCount, 0, 0);
            LineStepper_Init(gMapControl->viewScaleStepper, 0, 0, 0x4000, (s16)stepCount);
            gMapControl->viewScaleSineAmplitude = 0x1000 - viewScaleFx12;
        }
        gMapControl->viewScaleInterpolationActive = 1;
        gMapControl->viewScaleStepDeferred = 1;
    }
    gMapControl->viewFitActive = 1;
}
