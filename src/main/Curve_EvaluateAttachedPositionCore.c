#include "map_projection.h"
#include "battle_context.h"
#include "efx_attachment_slots.h"
#include "efx_transform_attachment.h"
#include "dual_screen_3d_state.h"
typedef struct { s32 columns[4]; } Row;
typedef struct {
    u8 pad[0x1ef]; u8 attachmentScanCount; u8 pad2[0x2c]; u8 fallbackAttachmentTileX; u8 fallbackAttachmentTileY;
    s16 resourceOffsetWorldX, resourceOffsetWorldHeight, resourceOffsetWorldZ; u32 p224;
    u32 pad228 : 3; u32 b3 : 1; u32 b4 : 1; u32 mirrorDrawX : 1;
} EfxInstanceAttachmentView;
extern EfxInstanceAttachmentView *gEfxCurrentInstance;
extern s32 Map_IsLoaded(void);
extern s32 DualScreen3D_IsEnabled(void);
extern void Map_GetViewPosition(s16 *viewXOut, s16 *viewYOut);
extern s32 Unit_GetByBattleSlot(s32 battleSlot);
extern BattleContext *Battle_GetContext(void);
extern double _dflt(s32 a);
extern s32 _dfix(double d);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern s32 Unit_GetDirection(s32 unit);
extern void UnitActor_GetEffectAttachmentPosition(s32 unit, s16 *positionOut);
extern void UnitActor_GetEffectiveRenderPositionByUnit(s32 unit, s16 *projectedPositionOut);
extern s8 Unit_GetDataProperty(s32 unit, s32 propertyId);
extern void UnitActor_GetEffectiveTilePosition(u8 *actor, u8 *tileXOut, u8 *tileYOut);
extern void Efx_GetAttachmentTilePosition(s32 attachmentKey, u8 *tileXOut, u8 *tileYOut);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void MTX_Identity44_(void *p);

#pragma opt_lifetimes off
static inline void InitializeAttachmentBasis(EfxElementMatrix *matrix)
{
    matrix->rows[0].x = 0x1000;
    matrix->rows[0].y = 0;
    matrix->rows[0].z = 0;
    matrix->rows[0].w = 0;
    matrix->rows[1].x = 0;
    matrix->rows[1].y = 0x1000;
    matrix->rows[1].z = 0;
    matrix->rows[1].w = 0;
    matrix->rows[2].x = 0;
    matrix->rows[2].y = 0;
    matrix->rows[2].z = 0x1000;
    matrix->rows[2].w = 0;
}

static inline void AddAttachmentTranslation(EfxElementVec4 *position, const EfxElementVec4 *translation)
{
    position->x += translation->x;
    position->y += translation->y;
    position->z += translation->z;
}

s32 Curve_EvaluateAttachedPositionCore(CurveAttachmentDescriptor *descriptor, EfxTransformAttachmentState *transform, EfxAttachmentPositionCache *cache, EfxElementVec4 *out)
{
    s16 projectedAttachmentPosition[4];
    s32 attachmentUnit;
    s32 contextIndex;
    s32 curvePosition;
    curvePosition = transform->positionWhole;
    contextIndex = transform->contextIndex;
    *out = Curve_EvaluateVector(&descriptor->offset, curvePosition);
    switch (descriptor->attachmentKind) {
    default:
        if (Map_IsLoaded()) {
            s16 anchorScreenX, anchorScreenY, anchorDepth;
            Map_ProjectTileSurfacePosition(&anchorScreenX, &anchorScreenY, &anchorDepth, 7, 7);
            out->x += (anchorScreenX * 0x1000) / 100;
            out->y -= (anchorScreenY * 0x1000) / 100;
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
            out->x += ((mapViewX + 0x80) * 0x1000) / 100;
            out->y -= ((mapViewY + 0x60) * 0x1000) / 100;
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
            const DualScreen3DRenderState *dualScreenRenderState = DualScreen3D_GetRenderState();
            s32 matrixColumnIndex;
            s32 matrixRowIndex = 0;
            s32 z = 0;
            goto C1;
        B1:
            matrixColumnIndex = z;
            goto C2;
        B2:
            ((Row *)&cache->matrix)[matrixRowIndex].columns[matrixColumnIndex] = dualScreenRenderState->transform[matrixRowIndex][matrixColumnIndex];
            matrixColumnIndex++;
        C2:
            if (matrixColumnIndex < 4) goto B2;
            matrixRowIndex++;
        C1:
            if (matrixRowIndex < 4) goto B1;
            AddAttachmentTranslation(out, &cache->matrix.rows[3]);
            return 1;
        }
    case 5:
    L_5:
        if (cache->cacheValid == 0 || gEfxCurrentInstance->b3 == 1) {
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
                    Map_GetTileSurfaceWorldPosition(&offsetTileWorldX, &offsetTileWorldHeight, &offsetTileWorldZ, (u8)resolvedTileX, (u8)resolvedTileY);
                    offsetTileWorldX += gEfxCurrentInstance->resourceOffsetWorldX;
                    offsetTileWorldHeight += gEfxCurrentInstance->resourceOffsetWorldHeight;
                    offsetTileWorldZ += gEfxCurrentInstance->resourceOffsetWorldZ;
                    Map_ProjectWorldPosition(&tileScreenX, &tileScreenY, &tileDepth, offsetTileWorldX, offsetTileWorldHeight, offsetTileWorldZ);
                } else {
                    Map_ProjectTileSurfacePosition(&tileScreenX, &tileScreenY, &tileDepth, (u8)resolvedTileX, (u8)resolvedTileY);
                }
                InitializeAttachmentBasis(&cache->matrix);
                cache->matrix.rows[3].x = (tileScreenX * 0x1000) / 100;
                cache->matrix.rows[3].y = (-tileScreenY * 0x1000) / 100;
                cache->matrix.rows[3].z = _dfix(0.2 * _dflt(tileDepth << 7));
                cache->matrix.rows[3].w = 0x1000;
                cache->cacheValid = 1;
            }
        }
        AddAttachmentTranslation(out, &cache->matrix.rows[3]);
        return 1;
    case 9:
        if (cache->cacheValid == 0 || gEfxCurrentInstance->b3 == 1) {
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
                InitializeAttachmentBasis(&cache->matrix);
                cache->matrix.rows[3].x = (keyedAttachmentScreenX * 0x1000) / 100;
                cache->matrix.rows[3].y = (-keyedAttachmentScreenY * 0x1000) / 100;
                cache->matrix.rows[3].z = _dfix(0.2 * _dflt(keyedAttachmentDepth << 7));
                cache->matrix.rows[3].w = 0x1000;
                cache->cacheValid = 1;
            }
        }
        AddAttachmentTranslation(out, &cache->matrix.rows[3]);
        return 1;
    case 1: {
        s32 primaryAttachmentSlot = Efx_GetAttachmentBattleSlot(contextIndex);
        if (primaryAttachmentSlot == -1) goto L_bd8;
        attachmentUnit = Unit_GetByBattleSlot(primaryAttachmentSlot);
    }
    L_5a8:
        if (cache->cacheValid == 0 || gEfxCurrentInstance->b3 == 1 || descriptor->refreshUnitAttachment == 1) {
            if (Map_IsLoaded()) {
                u8 *attachmentActor = UnitActor_FindByUnit((u8 *)((s32)&Battle_GetContext()->actorManager), attachmentUnit);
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
                    EfxInstanceAttachmentView *currentEffectInstance = gEfxCurrentInstance;
                    if (currentEffectInstance->mirrorDrawX == 1) attachmentScreenOffsetX = -attachmentScreenOffsetX;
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
                InitializeAttachmentBasis(&cache->matrix);
                cache->matrix.rows[3].x = (projectedAttachmentPosition[0] * 0x1000) / 100;
                cache->matrix.rows[3].y = (-projectedAttachmentPosition[1] * 0x1000) / 100;
                cache->matrix.rows[3].z = _dfix(128.0 * (0.2 * _dflt(projectedAttachmentPosition[2])));
                cache->matrix.rows[3].w = 0x1000;
            }
            cache->cacheValid = 1;
        }
        AddAttachmentTranslation(out, &cache->matrix.rows[3]);
        return 1;
    case 2: {
        s32 secondaryAttachmentSlot = Efx_GetIndexedAttachmentBattleSlot(contextIndex);
        if (secondaryAttachmentSlot == -1) goto L_bd8;
        attachmentUnit = Unit_GetByBattleSlot(secondaryAttachmentSlot);
        goto L_5a8;
    }
    case 3:
        if (cache->cacheValid == 0) {
            u8 resolvedActorCount = 0;
            s32 attachmentEntryIndex;
            s32 base;
            s32 minProjectedX; s16 maxProjectedX; s32 minProjectedY, maxProjectedY, maxProjectedDepth;
            s16 projectedX, projectedY, projectedDepth;
            base = (s32)Battle_GetContext();
            base += 0x1b8;
            attachmentEntryIndex = 0;
            goto L3c;
        L3b:
            {
                u8 *scannedAttachmentActor = UnitActor_FindByUnit((u8 *)(base + 0x9c00), Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(attachmentEntryIndex)));
                if (scannedAttachmentActor != 0) {
                    u8 scannedAttachmentTileX, scannedAttachmentTileY;
                    UnitActor_GetEffectiveTilePosition(scannedAttachmentActor, &scannedAttachmentTileX, &scannedAttachmentTileY);
                    Map_ProjectTileSurfacePosition(&projectedX, &projectedY, &projectedDepth, scannedAttachmentTileX, scannedAttachmentTileY);
                    if (resolvedActorCount++ == 0) {
                        minProjectedX = maxProjectedX = projectedX;
                        minProjectedY = maxProjectedY = projectedY;
                        maxProjectedDepth = projectedDepth;
                    } else {
                        if (projectedX < minProjectedX) minProjectedX = projectedX;
                        else if (projectedX > maxProjectedX) maxProjectedX = projectedX;
                        if (projectedY < minProjectedY) minProjectedY = projectedY;
                        else if (projectedY > maxProjectedY) maxProjectedY = projectedY;
                        if (projectedDepth > maxProjectedDepth) maxProjectedDepth = projectedDepth;
                    }
                }
            }
            attachmentEntryIndex++;
        L3c:
            if ((u32)attachmentEntryIndex < gEfxCurrentInstance->attachmentScanCount) goto L3b;
            projectedX = minProjectedX + (maxProjectedX - minProjectedX) / 2;
            projectedY = minProjectedY + (maxProjectedY - minProjectedY) / 2;
            projectedDepth = maxProjectedDepth;
            InitializeAttachmentBasis(&cache->matrix);
            cache->matrix.rows[3].x = (projectedX * 0x1000) / 100;
            cache->matrix.rows[3].y = (-projectedY * 0x1000) / 100;
            cache->matrix.rows[3].z = _dfix(0.2 * _dflt(maxProjectedDepth << 7));
            cache->matrix.rows[3].w = 0x1000;
            cache->cacheValid = 1;
        }
        AddAttachmentTranslation(out, &cache->matrix.rows[3]);
        return 1;
    case 11:
        return 0;
    }
L_bd8:
    if (curvePosition != 0) {
        AddAttachmentTranslation(out, &cache->matrix.rows[3]);
        return 1;
    }
    MI_CpuFill8(&cache->matrix, 0, sizeof(cache->matrix));
    return 0;
}
