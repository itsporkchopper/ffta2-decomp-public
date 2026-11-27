#include "types.h"
#define MINIT cachedAttachmentMatrix->a[0] = 0x1000; cachedAttachmentMatrix->a[1] = 0; cachedAttachmentMatrix->a[2] = 0; cachedAttachmentMatrix->a[3] = 0; cachedAttachmentMatrix->a[4] = 0; cachedAttachmentMatrix->a[5] = 0x1000; cachedAttachmentMatrix->a[6] = 0; cachedAttachmentMatrix->a[7] = 0; cachedAttachmentMatrix->a[8] = 0; cachedAttachmentMatrix->a[9] = 0; cachedAttachmentMatrix->a[10] = 0x1000; cachedAttachmentMatrix->a[11] = 0;
typedef struct { s32 x, y, z, w; } V;
typedef struct { s32 c[4]; } Row;
typedef struct { s32 a[12]; s32 translationX, translationY, translationZ, w; s32 p0, p1; u8 cacheValid : 1; } M;
typedef struct { u8 pad[0x3c]; u8 attachmentKind; u8 attachmentSubselector; u8 refreshUnitAttachment : 1; } A;
typedef struct { u8 pad[0xf0]; s32 positionWhole; u8 pad2[2]; s8 contextIndex; u8 attachmentTileX; u8 attachmentTileY; } S;
typedef struct {
    u8 pad[0x1ef]; u8 attachmentScanCount; u8 pad2[0x2c]; u8 fallbackAttachmentTileX; u8 fallbackAttachmentTileY;
    s16 resourceOffsetWorldX, resourceOffsetWorldHeight, resourceOffsetWorldZ; u32 p224;
    u32 pad228 : 3; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1;
} G;
extern G *gEfxCurrentInstance;
extern V Curve_EvaluateVector(A *a, s32 b);
extern s32 Map_IsLoaded(void);
extern void Map_ProjectTileSurfacePosition(s16 *a, s16 *b, s16 *c, u8 d, u8 e);
extern void Map_GetTileSurfaceWorldPosition(s16 *a, s16 *b, s16 *c, u8 d, u8 e);
extern void Map_ProjectWorldPosition(s16 *a, s16 *b, s16 *c, s32 d, s32 e, s32 f);
extern s32 DualScreen3D_IsEnabled(void);
extern void Map_GetViewPosition(s16 *a, s16 *b);
extern M *DualScreen3D_GetRenderState(void);
extern s32 Efx_GetAttachmentBattleSlot(s32 a);
extern s32 Efx_GetIndexedAttachmentBattleSlot(s32 a);
extern s32 Unit_GetByBattleSlot(s32 a);
extern s32 Battle_GetContext(void);
extern double _dflt(s32 a);
extern s32 _dfix(double d);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern s32 Unit_GetDirection(s32 a);
extern void UnitActor_GetEffectAttachmentPosition(s32 a, s16 *v);
extern void UnitActor_GetEffectiveRenderPositionByUnit(s32 a, s16 *v);
extern s8 Unit_GetDataProperty(s32 a, s32 b);
extern void UnitActor_GetEffectiveTilePosition(u8 *h, u8 *a, u8 *b);
extern void Curve_GetSharedAttachmentOffset(s32 i, s8 *a, s8 *b);
extern void Efx_GetAttachmentTilePosition(s32 a, u8 *b, u8 *c);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void MTX_Identity44_(void *p);

#pragma opt_lifetimes off
#define TAIL out->x += cachedAttachmentMatrix->translationX; out->y += cachedAttachmentMatrix->translationY; out->z += cachedAttachmentMatrix->translationZ; return 1
s32 Curve_EvaluateAttachedPositionCore(A *descriptor, S *transform, M *cachedAttachmentMatrix, V *out)
{
    s16 projectedAttachmentPosition[4];
    s32 attachmentUnit;
    s32 contextIndex;
    s32 curvePosition;
    curvePosition = transform->positionWhole;
    contextIndex = transform->contextIndex;
    *out = Curve_EvaluateVector(descriptor, curvePosition);
    switch (descriptor->attachmentKind) {
    default:
        if (Map_IsLoaded()) {
            s16 anchorScreenX, anchorScreenY, anchorDepth;
            Map_ProjectTileSurfacePosition(&anchorScreenX, &anchorScreenY, &anchorDepth, 7, 7);
            out->x += (anchorScreenX << 12) / 100;
            out->y -= (anchorScreenY << 12) / 100;
            out->z = _dfix(_dflt(out->z) + 128.0 * (0.2 * _dflt(anchorDepth)));
        }
        return 1;
    case 4:
        return 1;
    case 10:
        return 1;
    case 6:
    L_6:
        if (DualScreen3D_IsEnabled() == 0) {
            s16 mapViewX, mapViewY;
            Map_GetViewPosition(&mapViewX, &mapViewY);
            out->x += ((mapViewX + 0x80) << 12) / 100;
            out->y -= ((mapViewY + 0x60) << 12) / 100;
            out->z = 0x14000;
        }
        return 1;
    case 7:
        if (DualScreen3D_IsEnabled() == 0) goto L_6;
        out->y += 0x1eb8;
        return 1;
    case 8:
        if (DualScreen3D_IsEnabled() == 0) goto L_6;
        {
            M *dualScreenRenderState = DualScreen3D_GetRenderState();
            s32 matrixColumnIndex;
            s32 matrixRowIndex = 0;
            s32 z = 0;
            goto C1;
        B1:
            matrixColumnIndex = z;
            goto C2;
        B2:
            ((Row *)cachedAttachmentMatrix)[matrixRowIndex].c[matrixColumnIndex] = ((Row *)dualScreenRenderState)[matrixRowIndex].c[matrixColumnIndex];
            matrixColumnIndex++;
        C2:
            if (matrixColumnIndex < 4) goto B2;
            matrixRowIndex++;
        C1:
            if (matrixRowIndex < 4) goto B1;
            TAIL;
        }
    case 5:
    L_5:
        if (cachedAttachmentMatrix->cacheValid == 0 || gEfxCurrentInstance->b3 == 1) {
            if (Map_IsLoaded()) {
                u32 resolvedTileX = transform->attachmentTileX, resolvedTileY;
                s16 tileScreenX, tileScreenY, tileDepth, offsetTileWorldX, offsetTileWorldHeight, offsetTileWorldZ;
                if (resolvedTileX == 0 && transform->attachmentTileY == 0) {
                    resolvedTileX = gEfxCurrentInstance->fallbackAttachmentTileX;
                    resolvedTileY = gEfxCurrentInstance->fallbackAttachmentTileY;
                } else {
                    resolvedTileY = transform->attachmentTileY;
                }
                if (gEfxCurrentInstance->b3 || gEfxCurrentInstance->b4) {
                    Map_GetTileSurfaceWorldPosition(&offsetTileWorldX, &offsetTileWorldHeight, &offsetTileWorldZ, resolvedTileX, resolvedTileY);
                    offsetTileWorldX += gEfxCurrentInstance->resourceOffsetWorldX;
                    offsetTileWorldHeight += gEfxCurrentInstance->resourceOffsetWorldHeight;
                    offsetTileWorldZ += gEfxCurrentInstance->resourceOffsetWorldZ;
                    Map_ProjectWorldPosition(&tileScreenX, &tileScreenY, &tileDepth, offsetTileWorldX, offsetTileWorldHeight, offsetTileWorldZ);
                } else {
                    Map_ProjectTileSurfacePosition(&tileScreenX, &tileScreenY, &tileDepth, resolvedTileX, resolvedTileY);
                }
                MINIT;
                cachedAttachmentMatrix->translationX = (tileScreenX << 12) / 100;
                cachedAttachmentMatrix->translationY = ((-tileScreenY) << 12) / 100;
                cachedAttachmentMatrix->translationZ = _dfix(0.2 * _dflt(tileDepth << 7));
                cachedAttachmentMatrix->w = 0x1000;
                cachedAttachmentMatrix->cacheValid = 1;
            }
        }
        TAIL;
    case 9:
        if (cachedAttachmentMatrix->cacheValid == 0 || gEfxCurrentInstance->b3 == 1) {
            u8 tileAttachmentKey = descriptor->attachmentSubselector + 1;
            if (Map_IsLoaded()) {
                u8 keyedAttachmentTileX, keyedAttachmentTileY;
                s16 keyedAttachmentScreenX, keyedAttachmentScreenY, keyedAttachmentDepth, offsetKeyedTileWorldX, offsetKeyedTileWorldHeight, offsetKeyedTileWorldZ;
                Efx_GetAttachmentTilePosition(tileAttachmentKey, &keyedAttachmentTileX, &keyedAttachmentTileY);
                if (gEfxCurrentInstance->b3 || gEfxCurrentInstance->b4) {
                    Map_GetTileSurfaceWorldPosition(&offsetKeyedTileWorldX, &offsetKeyedTileWorldHeight, &offsetKeyedTileWorldZ, keyedAttachmentTileX, keyedAttachmentTileY);
                    offsetKeyedTileWorldX += gEfxCurrentInstance->resourceOffsetWorldX;
                    offsetKeyedTileWorldHeight += gEfxCurrentInstance->resourceOffsetWorldHeight;
                    offsetKeyedTileWorldZ += gEfxCurrentInstance->resourceOffsetWorldZ;
                    Map_ProjectWorldPosition(&keyedAttachmentScreenX, &keyedAttachmentScreenY, &keyedAttachmentDepth, offsetKeyedTileWorldX, offsetKeyedTileWorldHeight, offsetKeyedTileWorldZ);
                } else {
                    Map_ProjectTileSurfacePosition(&keyedAttachmentScreenX, &keyedAttachmentScreenY, &keyedAttachmentDepth, keyedAttachmentTileX, keyedAttachmentTileY);
                }
                MINIT;
                cachedAttachmentMatrix->translationX = (keyedAttachmentScreenX << 12) / 100;
                cachedAttachmentMatrix->translationY = ((-keyedAttachmentScreenY) << 12) / 100;
                cachedAttachmentMatrix->translationZ = _dfix(0.2 * _dflt(keyedAttachmentDepth << 7));
                cachedAttachmentMatrix->w = 0x1000;
                cachedAttachmentMatrix->cacheValid = 1;
            }
        }
        TAIL;
    case 1: {
        s32 primaryAttachmentSlot = Efx_GetAttachmentBattleSlot(contextIndex);
        if (primaryAttachmentSlot == -1) goto L_bd8;
        attachmentUnit = Unit_GetByBattleSlot(primaryAttachmentSlot);
    }
    L_5a8:
        if (cachedAttachmentMatrix->cacheValid == 0 || gEfxCurrentInstance->b3 == 1 || descriptor->refreshUnitAttachment == 1) {
            if (Map_IsLoaded()) {
                u8 *attachmentActor = UnitActor_FindByUnit((u8 *)(Battle_GetContext() + 0x1b8 + 0x9c00), attachmentUnit);
                u8 unitAttachmentTileX, unitAttachmentTileY;
                s8 attachmentScreenOffsetX = 0, attachmentScreenOffsetY = 0;
                s32 neg = -1;
                s32 attachmentDirection = Unit_GetDirection(attachmentUnit);
                if (attachmentActor == 0) goto L_5;
                switch (descriptor->attachmentSubselector) {
                case 0:
                    UnitActor_GetEffectAttachmentPosition(attachmentUnit, projectedAttachmentPosition);
                    attachmentScreenOffsetX = Unit_GetDataProperty(attachmentUnit, 0x83);
                    if ((u8)(attachmentDirection + 0xfe) <= 1) attachmentScreenOffsetX = -attachmentScreenOffsetX;
                    attachmentScreenOffsetY = Unit_GetDataProperty(attachmentUnit, 0x84);
                    break;
                case 1: {
                    UnitActor_GetEffectiveTilePosition(attachmentActor, &unitAttachmentTileX, &unitAttachmentTileY);
                    Map_ProjectTileSurfacePosition(&projectedAttachmentPosition[0], &projectedAttachmentPosition[1], &projectedAttachmentPosition[2], unitAttachmentTileX, unitAttachmentTileY);
                    break;
                }
                case 2:
                    UnitActor_GetEffectiveRenderPositionByUnit(attachmentUnit, projectedAttachmentPosition);
                    attachmentScreenOffsetX = Unit_GetDataProperty(attachmentUnit, 0x85);
                    if ((u8)(attachmentDirection + 0xfe) <= 1) attachmentScreenOffsetX = -attachmentScreenOffsetX;
                    attachmentScreenOffsetY = Unit_GetDataProperty(attachmentUnit, 0x86);
                    break;
                case 3:
                    UnitActor_GetEffectiveRenderPositionByUnit(attachmentUnit, projectedAttachmentPosition);
                    attachmentScreenOffsetX = Unit_GetDataProperty(attachmentUnit, 0x81);
                    if ((u8)(attachmentDirection + 0xfe) <= 1) attachmentScreenOffsetX = -attachmentScreenOffsetX;
                    attachmentScreenOffsetY = Unit_GetDataProperty(attachmentUnit, 0x82);
                    if (attachmentDirection == 1 || attachmentDirection == 3) attachmentScreenOffsetY += 8;
                    break;
                case 4:
                    UnitActor_GetEffectiveRenderPositionByUnit(attachmentUnit, projectedAttachmentPosition);
                    Curve_GetSharedAttachmentOffset(0, &attachmentScreenOffsetX, &attachmentScreenOffsetY);
                    attachmentScreenOffsetX *= -1;
                    break;
                }
                {
                    s16 attachmentXBeforeOffset = projectedAttachmentPosition[0];
                    G *currentEffectInstance = gEfxCurrentInstance;
                    if (currentEffectInstance->b5 == 1) attachmentScreenOffsetX = -attachmentScreenOffsetX;
                    projectedAttachmentPosition[0] = attachmentXBeforeOffset - attachmentScreenOffsetX;
                    projectedAttachmentPosition[1] = projectedAttachmentPosition[1] - attachmentScreenOffsetY;
                    if (currentEffectInstance->b3 || currentEffectInstance->b4) {
                        s16 projectedResourceOffsetX, projectedResourceOffsetY, projectedResourceOffsetDepth, projectedOriginX, projectedOriginY, projectedOriginDepth;
                        Map_ProjectWorldPosition(&projectedResourceOffsetX, &projectedResourceOffsetY, &projectedResourceOffsetDepth, gEfxCurrentInstance->resourceOffsetWorldX, gEfxCurrentInstance->resourceOffsetWorldHeight, gEfxCurrentInstance->resourceOffsetWorldZ);
                        Map_ProjectWorldPosition(&projectedOriginX, &projectedOriginY, &projectedOriginDepth, 0, 0, 0);
                        projectedResourceOffsetX -= projectedOriginX;
                        projectedResourceOffsetY -= projectedOriginY;
                        projectedResourceOffsetDepth -= projectedOriginDepth;
                        projectedAttachmentPosition[0] += projectedResourceOffsetX;
                        projectedAttachmentPosition[1] += projectedResourceOffsetY;
                        projectedAttachmentPosition[2] += projectedResourceOffsetDepth;
                    }
                }
                MINIT;
                cachedAttachmentMatrix->translationX = (projectedAttachmentPosition[0] << 12) / 100;
                cachedAttachmentMatrix->translationY = ((-projectedAttachmentPosition[1]) << 12) / 100;
                cachedAttachmentMatrix->translationZ = _dfix(128.0 * (0.2 * _dflt(projectedAttachmentPosition[2])));
                cachedAttachmentMatrix->w = 0x1000;
            }
            cachedAttachmentMatrix->cacheValid = 1;
        }
        TAIL;
    case 2: {
        s32 secondaryAttachmentSlot = Efx_GetIndexedAttachmentBattleSlot(contextIndex);
        if (secondaryAttachmentSlot == -1) goto L_bd8;
        attachmentUnit = Unit_GetByBattleSlot(secondaryAttachmentSlot);
        goto L_5a8;
    }
    case 3:
        if (cachedAttachmentMatrix->cacheValid == 0) {
            u8 resolvedActorCount = 0;
            s32 attachmentEntryIndex;
            s32 base;
            s32 minx; s16 maxx; s32 miny, maxy, maxz;
            s16 sx, sy, sz;
            base = Battle_GetContext();
            base += 0x1b8;
            attachmentEntryIndex = 0;
            goto L3c;
        L3b:
            {
                u8 *scannedAttachmentActor = UnitActor_FindByUnit((u8 *)(base + 0x9c00), Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(attachmentEntryIndex)));
                if (scannedAttachmentActor != 0) {
                    u8 scannedAttachmentTileX, scannedAttachmentTileY;
                    UnitActor_GetEffectiveTilePosition(scannedAttachmentActor, &scannedAttachmentTileX, &scannedAttachmentTileY);
                    Map_ProjectTileSurfacePosition(&sx, &sy, &sz, scannedAttachmentTileX, scannedAttachmentTileY);
                    if (resolvedActorCount++ == 0) {
                        minx = maxx = sx;
                        miny = maxy = sy;
                        maxz = sz;
                    } else {
                        if (sx < minx) minx = sx;
                        else if (sx > maxx) maxx = sx;
                        if (sy < miny) miny = sy;
                        else if (sy > maxy) maxy = sy;
                        if (sz > maxz) maxz = sz;
                    }
                }
            }
            attachmentEntryIndex++;
        L3c:
            if ((u32)attachmentEntryIndex < gEfxCurrentInstance->attachmentScanCount) goto L3b;
            sx = minx + (maxx - minx) / 2;
            sy = miny + (maxy - miny) / 2;
            sz = maxz;
            MINIT;
            cachedAttachmentMatrix->translationX = (sx << 12) / 100;
            cachedAttachmentMatrix->translationY = ((-sy) << 12) / 100;
            cachedAttachmentMatrix->translationZ = _dfix(0.2 * _dflt(maxz << 7));
            cachedAttachmentMatrix->w = 0x1000;
            cachedAttachmentMatrix->cacheValid = 1;
        }
        TAIL;
    case 11:
        return 0;
    }
L_bd8:
    if (curvePosition != 0) {
        TAIL;
    }
    MI_CpuFill8(cachedAttachmentMatrix, 0, 0x40);
    return 0;
}
