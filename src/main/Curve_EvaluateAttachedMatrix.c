#include "map_projection.h"
#include "battle_context.h"
#include "efx_attachment_slots.h"
#include "efx_transform_attachment.h"
#include "dual_screen_3d_state.h"
typedef struct {
    u8 pad[0x1ef]; u8 attachmentScanCount; u8 pad2[0x2c]; u8 fallbackAttachmentTileX; u8 fallbackAttachmentTileY;
    s16 resourceOffsetWorldX, resourceOffsetWorldHeight, resourceOffsetWorldZ; u32 p224;
    u32 pad228 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1;
} EfxInstanceAttachmentView;
extern EfxInstanceAttachmentView *gEfxCurrentInstance;
extern const s16 gFxSinCosSecondQuadrantView[];
extern const s16 gFxSinCosThirdQuadrantPrefixView[];
extern const s16 gFxSinCosThirdQuadrantTailAndFourthQuadrantView[];
extern const s16 gFxSinCosTable[];
extern s32 Map_IsLoaded(void);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 Map_GetViewPosition(s16 *viewXOut, s16 *viewYOut);
extern s32 Unit_GetByBattleSlot(s32 battleSlot);
extern BattleContext *Battle_GetContext(void);
extern double _dflt(s32 a);
extern s32 _dfix(double d);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern s32 Unit_GetDirection(s32 unit);
extern void UnitActor_GetEffectAttachmentPosition(s32 unit, s16 *positionOut);
extern void UnitActor_GetEffectiveRenderPositionByUnit(s32 unit, s16 *projectedPositionOut);
extern s32 Unit_GetDataProperty(s32 unit, s32 propertyId);
extern void UnitActor_GetEffectiveTilePosition(u8 *actor, u8 *tileXOut, u8 *tileYOut);
extern void Efx_GetAttachmentTilePosition(s32 attachmentKey, u8 *tileXOut, u8 *tileYOut);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void MTX_Identity44_(void *p);
extern void MTX_Scale44_(void *p, s32 a, s32 b, s32 c);
extern void MTX_RotY44_(void *p, s16 a, s16 b);
extern void MTX_RotX44_(void *p, s16 a, s16 b);
extern void MTX_Concat44(void *a, void *b, void *c);

#pragma opt_lifetimes off
#define STORE_POSITION_AND_RETURN out->rows[3].x = position.x; out->rows[3].y = position.y; out->rows[3].z = position.z; return 1
#define ADD_POSITION_AND_RETURN out->rows[3].x = (s32)((u32)out->rows[3].x + (u32)position.x); out->rows[3].y = (s32)((u32)out->rows[3].y + (u32)position.y); out->rows[3].z = (s32)((u32)out->rows[3].z + (u32)position.z); return 1
s32 Curve_EvaluateAttachedMatrix(CurveAttachmentDescriptor *descriptor, EfxTransformAttachmentState *transform, EfxElementMatrix *attachmentMatrix, EfxElementMatrix *out)
{
    EfxElementVec4 position;
    EfxElementMatrix attachmentOrientationMatrix, xRotationMatrix, extraYRotationMatrix;
    s16 projectedAttachmentPosition[4];
    s32 attachmentUnit;
    position = Curve_EvaluateVector(&descriptor->offset, transform->positionWhole);
    switch (descriptor->attachmentKind) {
    default:
        if (Map_IsLoaded()) {
            s16 anchorScreenX, anchorScreenY, anchorDepth;
            Map_ProjectTileSurfacePosition(&anchorScreenX, &anchorScreenY, &anchorDepth, 7, 7);
            position.x = (s32)((u32)position.x + (u32)((anchorScreenX * 0x1000) / 100));
            position.y = (s32)((u32)position.y - (u32)((anchorScreenY * 0x1000) / 100));
            position.z = _dfix(_dflt(position.z) + 128.0 * (0.2 * _dflt(anchorDepth)));
        }
        MTX_Identity44_(out);
        STORE_POSITION_AND_RETURN;
    case 6:
    L_6:
        if (DualScreen3D_IsEnabled() == 0) {
            s16 mapViewX, mapViewY;
            Map_GetViewPosition(&mapViewX, &mapViewY);
            position.x = (s32)((u32)position.x + (u32)(((mapViewX + 0x80) * 0x1000) / 100));
            position.y = (s32)((u32)position.y - (u32)(((mapViewY + 0x60) * 0x1000) / 100));
            position.z = 0x14000;
        }
        STORE_POSITION_AND_RETURN;
    case 7: {
        s16 mapViewX, mapViewY;
        Map_GetViewPosition(&mapViewX, &mapViewY);
        if (DualScreen3D_IsEnabled() == 0) goto L_6;
        position.y = (s32)((u32)position.y + (u32)(0x1eb8));
        STORE_POSITION_AND_RETURN;
    }
    case 8:
        if (DualScreen3D_IsEnabled() == 0) goto L_6;
        {
            const DualScreen3DRenderState *dualScreenRenderState = DualScreen3D_GetRenderState();
            position.x = dualScreenRenderState->transform[3][0];
            position.y = dualScreenRenderState->transform[3][1];
            position.z = dualScreenRenderState->transform[3][2];
            return 1;
        }
    case 5:
    L_5:
        if (Map_IsLoaded()) {
            u32 resolvedTileX = transform->attachmentTileX, resolvedTileY;
            s16 tileScreenX, tileScreenY, tileDepth;
            if (resolvedTileX == 0 && transform->attachmentTileY == 0) {
                resolvedTileX = gEfxCurrentInstance->fallbackAttachmentTileX;
                resolvedTileY = gEfxCurrentInstance->fallbackAttachmentTileY;
            } else {
                resolvedTileY = transform->attachmentTileY;
            }
            Map_ProjectTileSurfacePosition(&tileScreenX, &tileScreenY, &tileDepth, (u8)resolvedTileX, (u8)resolvedTileY);
            position.x = (s32)((u32)position.x + (u32)((tileScreenX * 0x1000) / 100));
            position.y = (s32)((u32)position.y - (u32)((tileScreenY * 0x1000) / 100));
            position.z = _dfix(_dflt(position.z) + 0.2 * _dflt(tileDepth));
        }
        *out = *attachmentMatrix;
        ADD_POSITION_AND_RETURN;
    case 9: {
        u8 tileAttachmentKey = descriptor->attachmentSubselector + 1;
        if (Map_IsLoaded()) {
            u8 keyedAttachmentTileX, keyedAttachmentTileY;
            s16 keyedAttachmentScreenX, keyedAttachmentScreenY, keyedAttachmentDepth;
            Efx_GetAttachmentTilePosition(tileAttachmentKey, &keyedAttachmentTileX, &keyedAttachmentTileY);
            Map_ProjectTileSurfacePosition(&keyedAttachmentScreenX, &keyedAttachmentScreenY, &keyedAttachmentDepth, keyedAttachmentTileX, keyedAttachmentTileY);
            position.x = (s32)((u32)position.x + (u32)((keyedAttachmentScreenX * 0x1000) / 100));
            position.y = (s32)((u32)position.y - (u32)((keyedAttachmentScreenY * 0x1000) / 100));
            position.z = _dfix(_dflt(position.z) + 0.2 * _dflt(keyedAttachmentDepth));
        }
        *out = *attachmentMatrix;
        ADD_POSITION_AND_RETURN;
    }
    case 1: {
        s32 primaryAttachmentSlot = Efx_GetAttachmentBattleSlot(transform->contextIndex);
        if (primaryAttachmentSlot == -1) goto L_924;
        attachmentUnit = Unit_GetByBattleSlot(primaryAttachmentSlot);
    }
    L_15c:
        if (attachmentUnit == 0) goto L_924;
        if (Map_IsLoaded()) {
            u8 *attachmentActor = UnitActor_FindByUnit((u8 *)((u32)&Battle_GetContext()->actorManager), attachmentUnit);
            u8 unitAttachmentTileX, unitAttachmentTileY;
            s8 attachmentScreenOffsetX = 0, attachmentScreenOffsetY = 0;
            s32 attachmentDirection = Unit_GetDirection(attachmentUnit);
            if (attachmentActor == 0) goto L_5;
            switch (descriptor->attachmentSubselector) {
            case 0:
                UnitActor_GetEffectAttachmentPosition(attachmentUnit, projectedAttachmentPosition);
                attachmentScreenOffsetX = Unit_GetDataProperty(attachmentUnit, 0x83);
                if ((u8)(attachmentDirection + 0xfe) <= 1) attachmentScreenOffsetX = -attachmentScreenOffsetX;
                attachmentScreenOffsetY = Unit_GetDataProperty(attachmentUnit, 0x84);
                break;
            case 1:
                UnitActor_GetEffectiveTilePosition(attachmentActor, &unitAttachmentTileX, &unitAttachmentTileY);
                Map_ProjectTileSurfacePosition(&projectedAttachmentPosition[0], &projectedAttachmentPosition[1], &projectedAttachmentPosition[2], unitAttachmentTileX, unitAttachmentTileY);
                break;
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
                projectedAttachmentPosition[0] = attachmentXBeforeOffset - attachmentScreenOffsetX;
                projectedAttachmentPosition[1] = projectedAttachmentPosition[1] - attachmentScreenOffsetY;
                if (gEfxCurrentInstance->b3 || gEfxCurrentInstance->b4) {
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
            position.x = (s32)((u32)position.x + (u32)((projectedAttachmentPosition[0] * 0x1000) / 100));
            position.y = (s32)((u32)position.y - (u32)((projectedAttachmentPosition[1] * 0x1000) / 100));
            position.z = _dfix(_dflt(position.z) + 128.0 * (0.2 * _dflt(projectedAttachmentPosition[2])));
        }
        *out = *attachmentMatrix;
        if (descriptor->attachmentKind == 1) {
            u32 xRotationAngleIndex = 0;
            EfxInstanceAttachmentView *currentEffectInstance = gEfxCurrentInstance;
            u32 b1 = currentEffectInstance->b1;
            if (b1 == 0 && currentEffectInstance->b2 == 0) {
                MTX_Identity44_(&attachmentOrientationMatrix);
            } else if (b1 != 0 && gEfxCurrentInstance->b2 == 0) {
                if (transform->resource->mirrorAttachment == 1) {
                    MTX_Scale44_(&attachmentOrientationMatrix, -0x1000, 0x1000, 0x1000);
                } else {
                    { const volatile s16 *sinCosEntries = gFxSinCosSecondQuadrantView; s32 cosineValue = sinCosEntries[1]; s32 sineValue = sinCosEntries[0]; MTX_RotY44_(&attachmentOrientationMatrix, sineValue, cosineValue); }
                    xRotationAngleIndex = (u16)(transform->resource->attachmentXRotationDegrees[0] * 0xffff / 360);
                }
            } else if (b1 != 0 && gEfxCurrentInstance->b2 != 0) {
                if (transform->resource->mirrorAttachment == 1) {
                    MTX_Scale44_(&attachmentOrientationMatrix, -0x1000, 0x1000, 0x1000);
                    { const volatile s16 *sinCosEntries = gFxSinCosThirdQuadrantTailAndFourthQuadrantView; s32 cosineValue = sinCosEntries[0x7d]; s32 sineValue = sinCosEntries[0x7c]; MTX_RotY44_(&extraYRotationMatrix, sineValue, cosineValue); }
                    MTX_Concat44(&extraYRotationMatrix, &attachmentOrientationMatrix, &attachmentOrientationMatrix);
                    xRotationAngleIndex = (u16)(transform->resource->attachmentXRotationDegrees[2] * 0xffff / 360);
                } else {
                    { const volatile s16 *sinCosEntries = gFxSinCosThirdQuadrantPrefixView; s32 cosineValue = sinCosEntries[1]; s32 sineValue = sinCosEntries[0]; MTX_RotY44_(&attachmentOrientationMatrix, sineValue, cosineValue); }
                    xRotationAngleIndex = (u16)(transform->resource->attachmentXRotationDegrees[1] * 0xffff / 360);
                }
            } else {
                { const volatile s16 *sinCosEntries = gFxSinCosThirdQuadrantTailAndFourthQuadrantView; s32 cosineValue = sinCosEntries[0x7d]; s32 sineValue = sinCosEntries[0x7c]; MTX_RotY44_(&attachmentOrientationMatrix, sineValue, cosineValue); }
                xRotationAngleIndex = (u16)(transform->resource->attachmentXRotationDegrees[2] * 0xffff / 360);
            }
            {
                s32 rotationSinCosHalfwordIndex = ((u16)xRotationAngleIndex >> 4) * 2;
                { volatile s16 *sinCosEntries = gFxSinCosTable; s32 cosineValue = sinCosEntries[rotationSinCosHalfwordIndex + 1]; s32 sineValue = sinCosEntries[rotationSinCosHalfwordIndex]; MTX_RotX44_(&xRotationMatrix, sineValue, cosineValue); }
                MTX_Concat44(&attachmentOrientationMatrix, &xRotationMatrix, &attachmentOrientationMatrix);
                MTX_Concat44(out, &attachmentOrientationMatrix, out);
            }
        }
        ADD_POSITION_AND_RETURN;
    case 2: {
        s32 secondaryAttachmentSlot = Efx_GetIndexedAttachmentBattleSlot(transform->contextIndex);
        if (secondaryAttachmentSlot == -1) goto L_924;
        attachmentUnit = Unit_GetByBattleSlot(secondaryAttachmentSlot);
        goto L_15c;
    }
    case 3: {
        u8 resolvedActorCount = 0;
        s32 attachmentEntryIndex;
        u32 base;
        s32 minx;
        s16 maxx;
        s32 miny, maxy, maxz;
        s16 groupCenterScreenX, groupCenterScreenY, groupMaximumDepth;
        base = (u32)Battle_GetContext();
        base += 0x1b8;
        attachmentEntryIndex = resolvedActorCount;
        goto L3c;
    L3b:
        {
            u8 *scannedAttachmentActor = UnitActor_FindByUnit((u8 *)(base + 0x9c00), Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(attachmentEntryIndex)));
            if (scannedAttachmentActor != 0) {
                u8 scannedAttachmentTileX, scannedAttachmentTileY;
                UnitActor_GetEffectiveTilePosition(scannedAttachmentActor, &scannedAttachmentTileX, &scannedAttachmentTileY);
                Map_ProjectTileSurfacePosition(&groupCenterScreenX, &groupCenterScreenY, &groupMaximumDepth, scannedAttachmentTileX, scannedAttachmentTileY);
                if (resolvedActorCount++ == 0) {
                    minx = maxx = groupCenterScreenX;
                    miny = maxy = groupCenterScreenY;
                    maxz = groupMaximumDepth;
                } else {
                    if (groupCenterScreenX < minx) minx = groupCenterScreenX;
                    else if (groupCenterScreenX > maxx) maxx = groupCenterScreenX;
                    if (groupCenterScreenY < miny) miny = groupCenterScreenY;
                    else if (groupCenterScreenY > maxy) maxy = groupCenterScreenY;
                    if (groupMaximumDepth > maxz) maxz = groupMaximumDepth;
                }
            }
        }
        attachmentEntryIndex++;
    L3c:
        if ((u32)attachmentEntryIndex < gEfxCurrentInstance->attachmentScanCount) goto L3b;
        groupCenterScreenX = minx + (maxx - minx) / 2;
        groupCenterScreenY = miny + (maxy - miny) / 2;
        groupMaximumDepth = maxz;
        position.x = (s32)((u32)position.x + (u32)((groupCenterScreenX * 0x1000) / 100));
        position.y = (s32)((u32)position.y + (u32)(((-groupCenterScreenY) * 0x1000) / 100));
        position.z = (s32)((u32)position.z + (u32)(_dfix(0.2 * _dflt((s32)((u32)maxz << 7)))));
        *out = *attachmentMatrix;
        ADD_POSITION_AND_RETURN;
    }
    case 11:
    case 12:
    case 14:
    case 18:
        goto L_924;
    }
L_924:
    if (transform->positionWhole != 0) {
        *out = *attachmentMatrix;
        ADD_POSITION_AND_RETURN;
    }
    MI_CpuFill8(attachmentMatrix, 0, 0x40);
    MI_CpuFill8(out, 0, 0x40);
    return 0;
}
