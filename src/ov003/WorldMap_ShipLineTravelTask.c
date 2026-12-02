#include "task.h"
#include "world_map_state.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off

typedef struct WorldMapShipSegmentAccess { s16 a, b, firstPointIndex, lastPointIndex; } WorldMapShipSegmentAccess;
typedef struct WorldMapPointAccess { s16 x, y; } WorldMapPointAccess;
typedef struct { u8 pad[0xc]; void (*yieldFrames)(s32); } WorldMapTaskContextView;

extern WorldMapState *gWorldMap;
extern void WorldMap_ComputeCubicSpline(s16 *pointCoordinates, s32 pointCount, void *solveWorkspace, void *coefficients);
extern float WorldMap_EvalCubicSpline(float splineParameter, s32 pointCount, void *coefficients);
extern float _fsqrt(float a);
extern void WorldMap_ClampScrollOffsetToCursorX(void);
extern void WorldMap_ClampScrollOffset(void);
extern void WorldMap_RunScreenFade(WorldMapTaskContextView *, s32);
extern void WorldMap_PlaySound(s32 soundId);
extern void SaveData_AdvanceCalendarDays(s32 dayCount);
extern void WorldMap_UpdateAuctionState(WorldMapTaskContextView *);
extern void Scene_SetTableEntryThirdWord(s32, s32);
extern s32 EventScript_QueueSceneEntry(s32);
extern void WorldMap_ExitAndRequestScene(WorldMapTaskContextView *, s32);

void WorldMap_ShipLineTravelTask(TaskRecord *task)
{
    s32 *routeData;
    WorldMapShipSegmentAccess *routeSegment;
    WorldMapPointAccess *routePoints;
    s32 k;
    s32 lastPointIndex;
    float accumulatedDistance;
    s32 firstUpdateHandled;
    float lastUpdateDistance;
    float px;
    float py;
    float splineSegmentCount;
    s32 movementUpdateCount;
    WorldMapState *worldMap;

    lastPointIndex = 0;
    routeData = gWorldMap->shipLineData;
    routeSegment = (WorldMapShipSegmentAccess *)((u8 *)(routeData + 2) + routeData[0] * 4);
    k = routeSegment->firstPointIndex;
    routePoints = (WorldMapPointAccess *)((u8 *)routeSegment + routeData[1] * 8);
    for (;;) {
        gWorldMap->splinePointX[lastPointIndex] = routePoints[k].x;
        gWorldMap->splinePointY[lastPointIndex] = routePoints[k].y;
        if (k == routeSegment->lastPointIndex) break;
        k++;
        lastPointIndex++;
    }
    WorldMap_ComputeCubicSpline(gWorldMap->splinePointX, lastPointIndex + 1, gWorldMap->splineSolveWorkspace, gWorldMap->xSplineCoefficients);
    WorldMap_ComputeCubicSpline(gWorldMap->splinePointY, lastPointIndex + 1, gWorldMap->splineSolveWorkspace, gWorldMap->ySplineCoefficients);
    worldMap = gWorldMap;
    accumulatedDistance = 0;
    lastUpdateDistance = 0;
    if (worldMap->cursorAreaId == 9) {
        px = 4096.0f * (float)worldMap->splinePointX[lastPointIndex];
        py = 4096.0f * (float)worldMap->splinePointY[lastPointIndex];
    } else {
        px = 4096.0f * (float)worldMap->splinePointX[0];
        py = 4096.0f * (float)worldMap->splinePointY[0];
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
        if (worldMap->cursorAreaId == 9) {
            u = splineSegmentCount - (float)k / 480.0f;
        } else {
            u = (float)k / 480.0f;
        }
        x = 4096.0f * WorldMap_EvalCubicSpline(u, lastPointIndex + 1, worldMap->xSplineCoefficients);
        y = 4096.0f * WorldMap_EvalCubicSpline(u, lastPointIndex + 1, gWorldMap->ySplineCoefficients);
        d = _fsqrt((x - px) * (x - px) + (y - py) * (y - py));
        accumulatedDistance = accumulatedDistance + d;
        px = x;
        py = y;
        if (!(accumulatedDistance - lastUpdateDistance < 4096.0f)) {
            lastUpdateDistance = accumulatedDistance;
            gWorldMap->markerEffectSlot->positionX = (s32)x;
            gWorldMap->cursorEffectSlot->positionX = gWorldMap->markerEffectSlot->positionX;
            gWorldMap->markerEffectSlot->positionY = (s32)y;
            gWorldMap->cursorEffectSlot->positionY = gWorldMap->markerEffectSlot->positionY;
            worldMap = gWorldMap;
            worldMap->airLineVisibleWidth = (worldMap->airLineFullWidth * k) / (lastPointIndex * 0x1e0);
            WorldMap_ClampScrollOffsetToCursorX();
            WorldMap_ClampScrollOffset();
            task->yieldCallback(1);
            if (firstUpdateHandled == 0) {
                firstUpdateHandled = 1;
                WorldMap_RunScreenFade((WorldMapTaskContextView *)task, 0);
                task->yieldCallback(0x78);
            }
            if (movementUpdateCount % 3 == 0) WorldMap_PlaySound(0x8005);
            movementUpdateCount++;
        }
    }
    k++;
cond:
    if (k < lastPointIndex * 0x1e0) goto body;
    task->yieldCallback(0x78);
    SaveData_AdvanceCalendarDays(1);
    WorldMap_UpdateAuctionState((WorldMapTaskContextView *)task);
    WorldMap_RunScreenFade((WorldMapTaskContextView *)task, 1);
    Scene_SetTableEntryThirdWord(4, 4);
    WorldMap_ExitAndRequestScene((WorldMapTaskContextView *)task, EventScript_QueueSceneEntry(5));
}
