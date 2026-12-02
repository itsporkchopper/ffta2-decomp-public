#include "world_map_state.h"
typedef struct { u8 pad0[4]; s32 x; s32 y; u8 pad1[0x30 - 0xc]; } WorldMapAreaNodeRuntimeView;
extern WorldMapState *gWorldMap;
extern s32 Touch_GetPos(u8 *x, u8 *y);
s32 WorldMap_HitTestSelectedNode(void)
{
    u8 touchX;
    u8 touchY;
    if (Touch_GetPos(&touchX, &touchY) != 0) {
        s32 selectedNodeIndex = gWorldMap->infoNodeIndex;
        s32 nodeLeft = gWorldMap->nodeEntries[selectedNodeIndex].x + gWorldMap->areaTranslationX / 4096 - 8;
        s32 nodeTop = gWorldMap->nodeEntries[selectedNodeIndex].y + gWorldMap->areaTranslationY / 4096 - 8;
        s32 nodeRight = nodeLeft + 16;
        s32 nodeBottom = nodeTop + 16;
        s32 xx = touchX;
        s32 yy = touchY;
        s32 touchInside;
        if (xx < nodeLeft || xx > nodeRight) {
            touchInside = 0;
        } else if (yy < nodeTop || yy > nodeBottom) {
            touchInside = 0;
        } else {
            touchInside = 1;
        }
        if (touchInside) {
            return selectedNodeIndex;
        }
    }
    return -1;
}
