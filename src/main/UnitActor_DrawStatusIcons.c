#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_propagation off
typedef struct {
    u8 pad0[6];
    u8 textureFormat;
    u8 pad7[0x10 - 7];
    u8 textureWidthSizeCode;
    u8 textureHeightSizeCode;
    u16 paletteStrideBytes;
    u8 pad14[0x38 - 0x14];
    u32 textureAddress;
} StatusIconTextureRenderView;
typedef struct {
    u16 textureX;
    u16 textureY;
    u16 widthPixels;
    u16 heightPixels;
} StatusIconTextureRect;
typedef struct {
    u8 active;
    u8 pad1[3];
    u32 unit;
    u32 statusFlagBits0To31;
    u32 statusFlagBits32To63;
    u32 statusFlagBits64To95;
    u32 animationFrameCounter;
    u32 scaleFx12;
    u8 pad1c;
    u8 selectedStatusFlag;
    s8 iconYOffset;
    u8 pad1f;
    u8 pad20[4];
} UnitStatusIconEntryView;
typedef struct {
    UnitStatusIconEntryView statusEntries[12];
    u8 fadeMode;
    s8 polygonAlpha;
} UnitStatusIconStatePrefixView;
extern UnitStatusIconStatePrefixView gUnitActorFirstStatusIconEntryActive;
extern char gUnitActorStatusIconTextureKeyStorage[];
extern StatusIconTextureRenderView *UiTexture_FindByName(char *textureKey);
extern s32 UiTexture_GetPaletteAddress(StatusIconTextureRenderView *texture, s32 paletteSlotIndex);
extern StatusIconTextureRect *UiTexture_GetRect(StatusIconTextureRenderView *texture, s32 rectIndex);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 Map_IsInitialized(void);
extern s32 Map_GetViewPosition(s16 *viewXOut, s16 *viewYOut);
extern s32 UnitActor_GetStatusIconIndex(u32 statusFlag, u32 unit);
extern u8 UnitActor_GetStatusIconPaletteSelector(u32 statusFlag);
extern u32 UnitActor_GetRenderPositionByUnit(u32 unit, s16 *positionOut);


#define REG(a) (*(vu32 *)(a))
static inline void TC(s32 textureSFx12, s32 textureTFx12)
{
    REG(0x4000488) = (u32)(u16)(s16)(textureSFx12 >> 8) | ((u32)(u16)(s16)(textureTFx12 >> 8) << 16);
}
static inline void Vtx(s16 x, s16 y, s16 z)
{
    REG(0x400048c) = (u32)(u16)x | ((u32)(u16)y << 16);
    REG(0x400048c) = (u32)(u16)z;
}
static inline void Trans(s32 x, s32 y, s32 z)
{
    REG(0x4000470) = x;
    REG(0x4000470) = y;
    REG(0x4000470) = z;
}
static inline void Scale(s32 x, s32 y, s32 z)
{
    REG(0x400046c) = x;
    REG(0x400046c) = y;
    REG(0x400046c) = z;
}
void UnitActor_DrawStatusIcons(void)
{
    s16 actorRenderPosition[3];
    s16 mapViewX = 0;
    s16 mapViewY = 0;
    StatusIconTextureRenderView *iconTexture;
    u32 textureFormat;
    u32 alternatePaletteAddress;
    u32 textureSFx12;
    u32 textureTFx12;
    u16 halfWidth;
    u32 basePaletteAddress;
    u32 textureWidthSizeCode;
    u32 textureHeightSizeCode;
    u32 textureAddress;
    u32 paletteStrideBytes;
    u8 statusEntryIndex;
    UnitStatusIconEntryView *statusEntry;
    s32 iconRectIndex;
    StatusIconTextureRect *iconRect;
    u32 iconWidthPixels;
    u32 iconHeightPixels;
    u16 halfHeight;
    iconTexture = UiTexture_FindByName(gUnitActorStatusIconTextureKeyStorage);
    textureFormat = iconTexture->textureFormat;
    textureWidthSizeCode = iconTexture->textureWidthSizeCode;
    textureHeightSizeCode = iconTexture->textureHeightSizeCode;
    textureAddress = iconTexture->textureAddress;
    basePaletteAddress = UiTexture_GetPaletteAddress(iconTexture, 0);
    paletteStrideBytes = iconTexture->paletteStrideBytes;
    alternatePaletteAddress = UiTexture_GetPaletteAddress(iconTexture, 0);
    alternatePaletteAddress += paletteStrideBytes;
    if (DualScreen3D_IsEnabled() != 0) {
        return;
    }
    if (gUnitActorFirstStatusIconEntryActive.polygonAlpha <= 1) {
        return;
    }
    if (Map_IsInitialized() != 0) {
        Map_GetViewPosition(&mapViewX, &mapViewY);
    }
    REG(0x40004a8) = (textureAddress >> 3) | (textureFormat << 26) | 0x40000000 | (textureWidthSizeCode << 20) | (textureHeightSizeCode << 23) | 0x20000000;
    REG(0x40004a4) = 0x1f0000c0 | (gUnitActorFirstStatusIconEntryActive.polygonAlpha << 16);
    REG(0x4000500) = 1;
    REG(0x4000480) = 0x7fff;
    statusEntryIndex = 0;
    goto cond;
body:
    {
        statusEntry = &gUnitActorFirstStatusIconEntryActive.statusEntries[statusEntryIndex];
        if (statusEntry->active == 0) goto next;
        if (statusEntry->statusFlagBits0To31 == 0 && statusEntry->statusFlagBits32To63 == 0 && statusEntry->statusFlagBits64To95 == 0) goto next;
        iconRectIndex = UnitActor_GetStatusIconIndex(statusEntry->selectedStatusFlag, statusEntry->unit);
        if (iconRectIndex == -1) goto next;
        if (UnitActor_GetStatusIconPaletteSelector(statusEntry->selectedStatusFlag) == 0) {
            REG(0x40004ac) = basePaletteAddress >> (4 - (textureFormat == 2));
        } else {
            REG(0x40004ac) = alternatePaletteAddress >> (4 - (textureFormat == 2));
        }
        iconRect = UiTexture_GetRect(iconTexture, iconRectIndex);
        iconWidthPixels = iconRect ? iconRect->widthPixels : 0;
        iconHeightPixels = iconRect ? iconRect->heightPixels : 0;
        textureSFx12 = (iconRect ? iconRect->textureX : 0) << 12;
        textureTFx12 = (iconRect ? iconRect->textureY : 0) << 12;
        halfWidth = iconWidthPixels >> 1;
        halfHeight = iconHeightPixels >> 1;
        UnitActor_GetRenderPositionByUnit(statusEntry->unit, actorRenderPosition);
        REG(0x4000444) = 0;
        Trans(actorRenderPosition[0] - mapViewX, actorRenderPosition[1] + statusEntry->iconYOffset - mapViewY - 0x20, -(0xa000 - actorRenderPosition[2] * 10));
        Scale(statusEntry->scaleFx12, statusEntry->scaleFx12, 0x1000);
        TC(textureSFx12, textureTFx12);
        Vtx(-halfWidth, -halfHeight, 0);
        TC(textureSFx12, textureTFx12 + (iconHeightPixels << 12));
        Vtx(-halfWidth, halfHeight, 0);
        TC(textureSFx12 + (iconWidthPixels << 12), textureTFx12 + (iconHeightPixels << 12));
        Vtx(halfWidth, halfHeight, 0);
        TC(textureSFx12 + (iconWidthPixels << 12), textureTFx12);
        Vtx(halfWidth, -halfHeight, 0);
        REG(0x4000448) = 1;
    }
next:
    statusEntryIndex++;
cond:
    if (statusEntryIndex < 12) goto body;
    REG(0x4000504) = 0;
}
