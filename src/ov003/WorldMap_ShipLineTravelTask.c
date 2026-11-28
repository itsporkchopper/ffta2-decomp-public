#include "types.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off

typedef struct WorldMapShipSegmentAccess { s16 a, b, firstPointIndex, lastPointIndex; } WorldMapShipSegmentAccess;
typedef struct WorldMapPointAccess { s16 x, y; } WorldMapPointAccess;
typedef struct WorldMapTravelSlotAccess { u32 w0; s32 x; s32 y; } WorldMapTravelSlotAccess;
typedef struct WorldMapShipTravelAccess {
    u8 p0[0xe4]; s32 *routeData;
    u8 p1[0x100 - 0xe8]; s16 s100;
    u8 p2[0x1bc - 0x102]; WorldMapTravelSlotAccess *cursorSlot; WorldMapTravelSlotAccess *markerSlot;
    u8 p3[0x7e38 - 0x1c4];
    s16 sx[32]; s16 sy[32]; u8 tmp[0x7f3c - 0x7eb8]; u8 tabA[0x814c - 0x7f3c];
    u8 tabB[0x8884 - 0x814c]; s16 s8884; u8 p4[2]; s16 s8888;
} WorldMapShipTravelAccess;
typedef struct { u8 pad[0xc]; void (*fn)(s32); } Self;

extern WorldMapShipTravelAccess *gWorldMap;
extern void WorldMap_ComputeCubicSpline(s16 *a, s32 n, void *c, void *d);
extern float WorldMap_EvalCubicSpline(float a, s32 n, void *c);
extern float _fsqrt(float a);
extern void WorldMap_ClampScrollOffsetToCursorX(void);
extern void WorldMap_ClampScrollOffset(void);
extern void WorldMap_RunScreenFade(Self *, s32);
extern void WorldMap_PlaySound(s32 x);
extern void SaveData_AdvanceCalendarDays(s32 a);
extern void WorldMap_UpdateAuctionState(Self *);
extern void Scene_SetTableEntryThirdWord(s32, s32);
extern s32 EventScript_QueueSceneEntry(s32);
extern void WorldMap_ExitAndRequestScene(Self *, s32);

void WorldMap_ShipLineTravelTask(Self *self)
{
    s32 *routeData;
    WorldMapShipSegmentAccess *routeSegment;
    WorldMapPointAccess *pts;
    s32 k;
    s32 lastPointIndex;
    float accumulatedDistance;
    s32 firstUpdateHandled;
    float lastUpdateDistance;
    float px;
    float py;
    float splineSegmentCount;
    s32 movementUpdateCount;
    WorldMapShipTravelAccess *worldMap;

    lastPointIndex = 0;
    routeData = gWorldMap->routeData;
    routeSegment = (WorldMapShipSegmentAccess *)((u8 *)(routeData + 2) + routeData[0] * 4);
    k = routeSegment->firstPointIndex;
    pts = (WorldMapPointAccess *)((u8 *)routeSegment + routeData[1] * 8);
    for (;;) {
        gWorldMap->sx[lastPointIndex] = pts[k].x;
        gWorldMap->sy[lastPointIndex] = pts[k].y;
        if (k == routeSegment->lastPointIndex) break;
        k++;
        lastPointIndex++;
    }
    WorldMap_ComputeCubicSpline(gWorldMap->sx, lastPointIndex + 1, gWorldMap->tmp, gWorldMap->tabA);
    WorldMap_ComputeCubicSpline(gWorldMap->sy, lastPointIndex + 1, gWorldMap->tmp, gWorldMap->tabB);
    worldMap = gWorldMap;
    accumulatedDistance = 0;
    lastUpdateDistance = 0;
    if (worldMap->s100 == 9) {
        px = 4096.0f * (float)worldMap->sx[lastPointIndex];
        py = 4096.0f * (float)worldMap->sy[lastPointIndex];
    } else {
        px = 4096.0f * (float)worldMap->sx[0];
        py = 4096.0f * (float)worldMap->sy[0];
    }
    movementUpdateCount = 0;
    firstUpdateHandled = 0;
    splineSegmentCount = (float)lastPointIndex;
    k = 1;
    goto cond;
body:
    {
        float u, x, y, d;
        worldMap = gWorldMap;
        if (worldMap->s100 == 9) {
            u = splineSegmentCount - (float)k / 480.0f;
        } else {
            u = (float)k / 480.0f;
        }
        x = 4096.0f * WorldMap_EvalCubicSpline(u, lastPointIndex + 1, worldMap->tabA);
        y = 4096.0f * WorldMap_EvalCubicSpline(u, lastPointIndex + 1, gWorldMap->tabB);
        d = _fsqrt((x - px) * (x - px) + (y - py) * (y - py));
        accumulatedDistance = accumulatedDistance + d;
        px = x;
        py = y;
        if (!(accumulatedDistance - lastUpdateDistance < 4096.0f)) {
            lastUpdateDistance = accumulatedDistance;
            gWorldMap->markerSlot->x = (s32)x;
            gWorldMap->cursorSlot->x = gWorldMap->markerSlot->x;
            gWorldMap->markerSlot->y = (s32)y;
            gWorldMap->cursorSlot->y = gWorldMap->markerSlot->y;
            worldMap = gWorldMap;
            worldMap->s8888 = (worldMap->s8884 * k) / (lastPointIndex * 0x1e0);
            WorldMap_ClampScrollOffsetToCursorX();
            WorldMap_ClampScrollOffset();
            self->fn(1);
            if (firstUpdateHandled == 0) {
                firstUpdateHandled = 1;
                WorldMap_RunScreenFade(self, 0);
                self->fn(0x78);
            }
            if (movementUpdateCount % 3 == 0) WorldMap_PlaySound(0x8005);
            movementUpdateCount++;
        }
    }
    k++;
cond:
    if (k < lastPointIndex * 0x1e0) goto body;
    self->fn(0x78);
    SaveData_AdvanceCalendarDays(1);
    WorldMap_UpdateAuctionState(self);
    WorldMap_RunScreenFade(self, 1);
    Scene_SetTableEntryThirdWord(4, 4);
    WorldMap_ExitAndRequestScene(self, EventScript_QueueSceneEntry(5));
}
