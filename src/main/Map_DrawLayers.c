#include "types.h"
typedef struct {
    u16 f0;
    u8 p2[0xa];
    struct { s32 layerDrawingEnabled : 1, b1 : 1, cursorTileDrawingEnabled : 1, tileHighlightDrawingEnabled : 1, b4 : 1, b5 : 1, b6 : 1, drawStateChanged : 1, rest : 24; } stateFlags;
    u8 p10[0xa];
    u16 highlightTileCount;
    u8 p1c[4];
    s16 viewX, viewY, layerOffsetX, layerOffsetY, viewportMinimumX, viewportMinimumY, viewportMaximumX, viewportMaximumY;
    s32 viewScaleFx12;
    u16 viewAngle;
    u8 p36[0x4a - 0x36];
    u16 f4a;
    u8 p4c[0xc8 - 0x4c];
    struct { s32 layerFogEnabled : 1, b1 : 1, rest : 30; } fc8;
    u8 pcc[0xf4 - 0xcc];
    void *tileDataSection;
} MapLayerDrawContextPrefixView;
extern MapLayerDrawContextPrefixView *gMapControl;
extern s32 Map_IsLoaded(void);
extern void Graphics_SetMapRelativeViewMatrix(s32, s32, s32, s32);
extern void Graphics_SetForcedPolygonFogEnabled(s32);
extern s32 Map_DrawBatchedLayerQuads(void *);
extern s32 Map_DrawLayerQuadsIndividually(void *);
extern void Map_DrawVisibleTileGeometry(void *, void *);
extern void Map_DrawTileGeometry(void *, void *);

void Map_DrawLayers(void)
{
    s32 drawTranslationZ;
    vu32 *matrixCommandRegisters;
    vu16 *renderControlRegister;
    if (Map_IsLoaded() == 0) return;
    if (gMapControl->stateFlags.layerDrawingEnabled == 0) return;
    Graphics_SetMapRelativeViewMatrix(gMapControl->layerOffsetX, gMapControl->layerOffsetY, gMapControl->viewAngle, 0);
    matrixCommandRegisters = (vu32 *)0x4000440;
    matrixCommandRegisters[0] = 3;
    matrixCommandRegisters[5] = 0;
    matrixCommandRegisters[0] = 2;
    Graphics_SetForcedPolygonFogEnabled(gMapControl->fc8.layerFogEnabled);
    renderControlRegister = (vu16 *)0x4000060;
    *renderControlRegister = (*renderControlRegister & ~0x3000) | 4;
    *(vu16 *)0x4000340 = 0;
    *renderControlRegister = (*renderControlRegister & ~0x3000) | 8;
    gMapControl->viewportMinimumX = gMapControl->viewX - gMapControl->layerOffsetX;
    gMapControl->viewportMaximumX = gMapControl->viewportMinimumX + 0x100;
    gMapControl->viewportMinimumY = gMapControl->viewY - gMapControl->layerOffsetY;
    gMapControl->viewportMaximumY = gMapControl->viewportMinimumY + 0xc0;
    gMapControl->fc8.b1 = 0;
    if (gMapControl->stateFlags.drawStateChanged == 0 && gMapControl->viewAngle == 0) {
        if (gMapControl->viewScaleFx12 >= 0x1000) gMapControl->fc8.b1 = 1;
    }
    drawTranslationZ = Map_DrawBatchedLayerQuads((u8 *)gMapControl + 0x20);
    if (gMapControl->f4a != 0) {
        s32 individualQuadMaximumTranslationZ = Map_DrawLayerQuadsIndividually((u8 *)gMapControl + 0x20);
        if (individualQuadMaximumTranslationZ > drawTranslationZ) drawTranslationZ = individualQuadMaximumTranslationZ;
    }
    drawTranslationZ++;
    Graphics_SetForcedPolygonFogEnabled(0);
    if (gMapControl->stateFlags.tileHighlightDrawingEnabled != 0 && gMapControl->highlightTileCount != 0) {
        matrixCommandRegisters = (vu32 *)0x4000444;
        matrixCommandRegisters[0] = 0;
        matrixCommandRegisters[10] = 0x1000;
        matrixCommandRegisters[10] = 0x1000;
        matrixCommandRegisters[10] = 0x80000;
        matrixCommandRegisters[11] = 0;
        matrixCommandRegisters[11] = 0;
        matrixCommandRegisters[11] = drawTranslationZ;
        drawTranslationZ++;
        Map_DrawVisibleTileGeometry((u8 *)gMapControl + 0x10, gMapControl->tileDataSection);
        *(vu32 *)0x4000448 = 1;
    }
    if (gMapControl->stateFlags.cursorTileDrawingEnabled != 0) {
        matrixCommandRegisters = (vu32 *)0x4000444;
        matrixCommandRegisters[0] = 0;
        matrixCommandRegisters[10] = 0x1000;
        matrixCommandRegisters[10] = 0x1000;
        matrixCommandRegisters[10] = 0x80000;
        matrixCommandRegisters[11] = 0;
        matrixCommandRegisters[11] = 0;
        matrixCommandRegisters[11] = drawTranslationZ;
        Map_DrawTileGeometry((u8 *)gMapControl + 7, gMapControl->tileDataSection);
        *(vu32 *)0x4000448 = 1;
    }
    gMapControl->stateFlags.drawStateChanged = 0;
}
