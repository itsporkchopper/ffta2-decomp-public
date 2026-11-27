#include "types.h"
typedef struct { s32 x, y, z, w; } V;
typedef struct { s32 a[12]; s32 translationX, translationY, translationZ, w; } Mt;
typedef struct { u8 pad[0x3c]; u8 attachmentKind; u8 attachmentSubselector; } A;
typedef struct { u8 pad[0xa7]; u8 a7; u8 pad2; s8 a9; s8 aa; s8 ab; } P;
typedef struct { u8 pad[0xe0]; P *resource; u8 pad1[0xc]; s32 positionWhole; u8 pad2[2]; s8 contextIndex; u8 attachmentTileX; u8 attachmentTileY; } S;
typedef struct {
    u8 pad[0x1ef]; u8 attachmentScanCount; u8 pad2[0x2c]; u8 fallbackAttachmentTileX; u8 fallbackAttachmentTileY;
    s16 resourceOffsetWorldX, resourceOffsetWorldHeight, resourceOffsetWorldZ; u32 p224;
    u32 pad228 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1;
} G;
typedef struct { s16 sineValue, cosineValue; } SP;
extern G *gEfxCurrentInstance;
extern SP gFxSinCosSecondQuadrantView;
extern SP gFxSinCosThirdQuadrantPrefixView;
extern s16 gFxSinCosThirdQuadrantTailAndFourthQuadrantView[];
extern s16 gFxSinCosFirstQuadrantView[];
extern V Curve_EvaluateVector(A *a, s32 b);
extern s32 Map_IsLoaded(void);
extern void Map_ProjectTileSurfacePosition(s16 *a, s16 *b, s16 *c, u8 d, u8 e);
extern s32 Map_GetTileSurfaceWorldPosition(s16 *a, s16 *b, s16 *c, s32 d, u8 e);
extern void Map_ProjectWorldPosition(s16 *a, s16 *b, s16 *c, s16 d, s16 e, s16 f);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 Map_GetViewPosition(s16 *a, s16 *b);
extern Mt *DualScreen3D_GetRenderState(void);
extern s32 Efx_GetAttachmentBattleSlot(s32 a);
extern s32 Efx_GetIndexedAttachmentBattleSlot(s32 a);
extern s32 Unit_GetByBattleSlot(s32 a);
extern u32 Battle_GetContext(void);
extern double _dflt(s32 a);
extern s32 _dfix(double d);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern s32 Unit_GetDirection(s32 a);
extern void UnitActor_GetEffectAttachmentPosition(s32 a, s16 *v);
extern void UnitActor_GetEffectiveRenderPositionByUnit(s32 a, s16 *v);
extern s32 Unit_GetDataProperty(s32 a, s32 b);
extern void UnitActor_GetEffectiveTilePosition(u8 *h, u8 *a, u8 *b);
extern void Curve_GetSharedAttachmentOffset(s32 i, s8 *a, s8 *b);
extern void Efx_GetAttachmentTilePosition(s32 a, u8 *b, u8 *c);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void MTX_Identity44_(void *p);
extern void MTX_Scale44_(void *p, s32 a, s32 b, s32 c);
extern void MTX_RotY44_(void *p, s16 a, s16 b);
extern void MTX_RotX44_(void *p, s16 a, s16 b);
extern void MTX_Concat44(void *a, void *b, void *c);

#pragma opt_lifetimes off
#define FIN out->translationX = loc.x; out->translationY = loc.y; out->translationZ = loc.z; return 1
#define ADD out->translationX = (s32)((u32)out->translationX + (u32)loc.x); out->translationY = (s32)((u32)out->translationY + (u32)loc.y); out->translationZ = (s32)((u32)out->translationZ + (u32)loc.z); return 1
s32 Curve_EvaluateAttachedMatrix(A *descriptor, S *transform, Mt *attachmentMatrix, Mt *out)
{
    V loc;
    Mt attachmentOrientationMatrix, xRotationMatrix, extraYRotationMatrix;
    s16 projectedAttachmentPosition[4];
    s32 attachmentUnit;
    loc = Curve_EvaluateVector(descriptor, transform->positionWhole);
    switch (descriptor->attachmentKind) {
    default:
        if (Map_IsLoaded()) {
            s16 anchorScreenX, anchorScreenY, anchorDepth;
            Map_ProjectTileSurfacePosition(&anchorScreenX, &anchorScreenY, &anchorDepth, 7, 7);
            loc.x = (s32)((u32)loc.x + (u32)((anchorScreenX * 0x1000) / 100));
            loc.y = (s32)((u32)loc.y - (u32)((anchorScreenY * 0x1000) / 100));
            loc.z = _dfix(_dflt(loc.z) + 128.0 * (0.2 * _dflt(anchorDepth)));
        }
        MTX_Identity44_(out);
        FIN;
    case 6:
    L_6:
        if (DualScreen3D_IsEnabled() == 0) {
            s16 mapViewX, mapViewY;
            Map_GetViewPosition(&mapViewX, &mapViewY);
            loc.x = (s32)((u32)loc.x + (u32)(((mapViewX + 0x80) * 0x1000) / 100));
            loc.y = (s32)((u32)loc.y - (u32)(((mapViewY + 0x60) * 0x1000) / 100));
            loc.z = 0x14000;
        }
        FIN;
    case 7: {
        s16 sx, sy;
        Map_GetViewPosition(&sx, &sy);
        if (DualScreen3D_IsEnabled() == 0) goto L_6;
        loc.y = (s32)((u32)loc.y + (u32)(0x1eb8));
        FIN;
    }
    case 8:
        if (DualScreen3D_IsEnabled() == 0) goto L_6;
        {
            Mt *dualScreenRenderState = DualScreen3D_GetRenderState();
            loc.x = dualScreenRenderState->translationX;
            loc.y = dualScreenRenderState->translationY;
            loc.z = dualScreenRenderState->translationZ;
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
            Map_ProjectTileSurfacePosition(&tileScreenX, &tileScreenY, &tileDepth, resolvedTileX, resolvedTileY);
            loc.x = (s32)((u32)loc.x + (u32)((tileScreenX * 0x1000) / 100));
            loc.y = (s32)((u32)loc.y - (u32)((tileScreenY * 0x1000) / 100));
            loc.z = _dfix(_dflt(loc.z) + 0.2 * _dflt(tileDepth));
        }
        *out = *attachmentMatrix;
        ADD;
    case 9: {
        u8 tileAttachmentKey = descriptor->attachmentSubselector + 1;
        if (Map_IsLoaded()) {
            u8 keyedAttachmentTileX, keyedAttachmentTileY;
            s16 keyedAttachmentScreenX, keyedAttachmentScreenY, keyedAttachmentDepth;
            Efx_GetAttachmentTilePosition(tileAttachmentKey, &keyedAttachmentTileX, &keyedAttachmentTileY);
            Map_ProjectTileSurfacePosition(&keyedAttachmentScreenX, &keyedAttachmentScreenY, &keyedAttachmentDepth, keyedAttachmentTileX, keyedAttachmentTileY);
            loc.x = (s32)((u32)loc.x + (u32)((keyedAttachmentScreenX * 0x1000) / 100));
            loc.y = (s32)((u32)loc.y - (u32)((keyedAttachmentScreenY * 0x1000) / 100));
            loc.z = _dfix(_dflt(loc.z) + 0.2 * _dflt(keyedAttachmentDepth));
        }
        *out = *attachmentMatrix;
        ADD;
    }
    case 1: {
        s32 primaryAttachmentSlot = Efx_GetAttachmentBattleSlot(transform->contextIndex);
        if (primaryAttachmentSlot == -1) goto L_924;
        attachmentUnit = Unit_GetByBattleSlot(primaryAttachmentSlot);
    }
    L_15c:
        if (attachmentUnit == 0) goto L_924;
        if (Map_IsLoaded()) {
            u8 *attachmentActor = UnitActor_FindByUnit((u8 *)(Battle_GetContext() + 0x1b8 + 0x9c00), attachmentUnit);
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
            loc.x = (s32)((u32)loc.x + (u32)((projectedAttachmentPosition[0] * 0x1000) / 100));
            loc.y = (s32)((u32)loc.y - (u32)((projectedAttachmentPosition[1] * 0x1000) / 100));
            loc.z = _dfix(_dflt(loc.z) + 128.0 * (0.2 * _dflt(projectedAttachmentPosition[2])));
        }
        *out = *attachmentMatrix;
        if (descriptor->attachmentKind == 1) {
            u32 xRotationAngleIndex = 0;
            G *currentEffectInstance = gEfxCurrentInstance;
            u32 b1 = currentEffectInstance->b1;
            if (b1 == 0 && currentEffectInstance->b2 == 0) {
                MTX_Identity44_(&attachmentOrientationMatrix);
            } else if (b1 != 0 && gEfxCurrentInstance->b2 == 0) {
                if (transform->resource->a7 == 1) {
                    MTX_Scale44_(&attachmentOrientationMatrix, -0x1000, 0x1000, 0x1000);
                } else {
                    { volatile SP *p = &gFxSinCosSecondQuadrantView; s32 v1 = p->cosineValue; s32 v0 = p->sineValue; MTX_RotY44_(&attachmentOrientationMatrix, v0, v1); }
                    xRotationAngleIndex = (u16)(transform->resource->a9 * 0xffff / 360);
                }
            } else if (b1 != 0 && gEfxCurrentInstance->b2 != 0) {
                if (transform->resource->a7 == 1) {
                    MTX_Scale44_(&attachmentOrientationMatrix, -0x1000, 0x1000, 0x1000);
                    { volatile s16 *p = gFxSinCosThirdQuadrantTailAndFourthQuadrantView; s32 v1 = p[0x7d]; s32 v0 = p[0x7c]; MTX_RotY44_(&extraYRotationMatrix, v0, v1); }
                    MTX_Concat44(&extraYRotationMatrix, &attachmentOrientationMatrix, &attachmentOrientationMatrix);
                    xRotationAngleIndex = (u16)(transform->resource->ab * 0xffff / 360);
                } else {
                    { volatile SP *p = &gFxSinCosThirdQuadrantPrefixView; s32 v1 = p->cosineValue; s32 v0 = p->sineValue; MTX_RotY44_(&attachmentOrientationMatrix, v0, v1); }
                    xRotationAngleIndex = (u16)(transform->resource->aa * 0xffff / 360);
                }
            } else {
                { volatile s16 *p = gFxSinCosThirdQuadrantTailAndFourthQuadrantView; s32 v1 = p[0x7d]; s32 v0 = p[0x7c]; MTX_RotY44_(&attachmentOrientationMatrix, v0, v1); }
                xRotationAngleIndex = (u16)(transform->resource->ab * 0xffff / 360);
            }
            {
                s32 rotationSinCosHalfwordIndex = ((u16)xRotationAngleIndex >> 4) * 2;
                { volatile s16 *p = gFxSinCosFirstQuadrantView; s32 v1 = p[rotationSinCosHalfwordIndex + 1]; s32 v0 = p[rotationSinCosHalfwordIndex]; MTX_RotX44_(&xRotationMatrix, v0, v1); }
                MTX_Concat44(&attachmentOrientationMatrix, &xRotationMatrix, &attachmentOrientationMatrix);
                MTX_Concat44(out, &attachmentOrientationMatrix, out);
            }
        }
        ADD;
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
        base = Battle_GetContext();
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
        loc.x = (s32)((u32)loc.x + (u32)((groupCenterScreenX * 0x1000) / 100));
        loc.y = (s32)((u32)loc.y + (u32)(((-groupCenterScreenY) * 0x1000) / 100));
        loc.z = (s32)((u32)loc.z + (u32)(_dfix(0.2 * _dflt((s32)((u32)maxz << 7)))));
        *out = *attachmentMatrix;
        ADD;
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
        ADD;
    }
    MI_CpuFill8(attachmentMatrix, 0, 0x40);
    MI_CpuFill8(out, 0, 0x40);
    return 0;
}
