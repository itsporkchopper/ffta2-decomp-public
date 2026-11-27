#include "types.h"

typedef struct {
    u8 pad0[6];
    u8 textureFormat;
    u8 pad7[9];
    u8 textureWidthCode;
    u8 textureHeightCode;
} UiTextureRenderAccess;

typedef struct {
    u8 pad0[0x13];
    u8 b13;
} UiImageDrawDescriptorAccess;

typedef struct {
    u16 x, y, width, height;
} UiTextureRectAccess;

typedef struct {
    UiImageDrawDescriptorAccess *descriptor;
    u8 pad4[4];
    u32 lo : 28;
    u32 colorZeroOpaque : 1;
    u32 widthOverride : 1;
    u32 hi : 2;
    u16 x;
    u16 y;
    u16 width;
    u16 height;
    UiTextureRenderAccess *texture;
    u8 pad18[2];
    u8 rectIndex;
    u8 polygonId;
    u8 pad1c[2];
    u16 tintColor;
} UiImageDrawAccess;

typedef struct {
    u8 pad0[0x32];
    s16 yOffset;
    s32 drawDepth;
    u8 pad38[6];
    u8 opacity;
    u8 intensity;
} UiQuadRenderContextAccess;

typedef struct {
    s32 u0;
    s32 v0;
    u16 x0;
    u16 y0;
    s32 u1;
    s32 v1;
    u16 x1;
    u16 y1;
    s32 u2;
    s32 v2;
    u16 x2;
    u16 y2;
    s32 u3;
    s32 v3;
    u16 x3;
    u16 y3;
} UiQuadVertices;

extern UiTextureRectAccess *UiTexture_GetRect(UiTextureRenderAccess *texture, u32 rectIndex);
extern u32 UiImage_GetTextureAddress(UiImageDrawAccess *image);
extern u32 UiImage_GetPaletteAddress(UiImageDrawAccess *image);
extern u16 UiColor_Get(s32 colorIndex);
extern u16 UiColor_ModulateRgb15(u16 baseColor, u8 intensity, u16 tintColor);

static inline void Tr(s32 x, s32 y, s32 z)
{
    *(vu32 *)0x04000470 = x;
    *(vu32 *)0x04000470 = y;
    *(vu32 *)0x04000470 = z;
}

void UiImage_DrawQuad(UiImageDrawAccess *image, UiQuadRenderContextAccess *renderContext, UiQuadVertices *vertices)
{
    u8 intensity = renderContext->intensity;
    UiImageDrawDescriptorAccess *descriptor = image->descriptor;
    UiTextureRenderAccess *texture = image->texture;
    u16 vertex3Color, vertex1Color, vertex0Color;
    u16 vertex2Color;
    u16 tintColor;

    vertices->y1 = image->height;
    vertices->x2 = image->width;
    vertices->y2 = image->height;
    vertices->x3 = image->width;
    if (texture != 0) {
        UiTextureRectAccess *textureRect = UiTexture_GetRect(texture, image->rectIndex);
        u32 texX = textureRect != 0 ? textureRect->x : 0;
        u32 texY = textureRect != 0 ? textureRect->y : 0;
        u32 texWidth = textureRect != 0 ? textureRect->width : 0;
        u32 texHeight;
        if (image->widthOverride) {
            texWidth = image->width;
        }
        texHeight = textureRect != 0 ? textureRect->height : 0;
        vertices->u0 = texX << 12;
        vertices->v0 = texY << 12;
        vertices->u1 = vertices->u0;
        vertices->v1 = (texY + texHeight) << 12;
        vertices->u2 = (texX + texWidth) << 12;
        vertices->v2 = vertices->v1;
        vertices->u3 = vertices->u2;
        vertices->v3 = vertices->v0;
        if (descriptor->b13 & 1) {
            s32 rightTextureUFx12 = vertices->u3;
            s32 leftTextureUFx12 = vertices->u0;
            vertices->u0 = rightTextureUFx12 - 0x800;
            vertices->u3 = leftTextureUFx12 - 0x800;
            rightTextureUFx12 = vertices->u2;
            leftTextureUFx12 = vertices->u1;
            vertices->u1 = rightTextureUFx12 - 0x800;
            vertices->u2 = leftTextureUFx12 - 0x800;
        }
        if (descriptor->b13 & 2) {
            s32 t0 = vertices->v1;
            s32 t1 = vertices->v0;
            vertices->v0 = t0 - 0x800;
            vertices->v1 = t1 - 0x800;
            t0 = vertices->v3;
            t1 = vertices->v2;
            vertices->v2 = t0 - 0x800;
            vertices->v3 = t1 - 0x800;
        }
        {
            u32 textureAddress = UiImage_GetTextureAddress(image);
            u32 colorZeroTransparent;
            switch (image->colorZeroOpaque) {
            default:
                colorZeroTransparent = 0;
                break;
            case 0:
                colorZeroTransparent = 1;
            }
            *(vu32 *)0x040004a8 = (textureAddress >> 3) | (texture->textureFormat << 26) | (texture->textureWidthCode << 20) | (texture->textureHeightCode << 23) | (colorZeroTransparent << 29);
        }
        {
            u32 textureFormat = texture->textureFormat;
            *(vu32 *)0x040004ac = UiImage_GetPaletteAddress(image) >> (4 - (textureFormat == 2));
        }
    } else {
        vertices->u0 = 0;
        vertices->v0 = 0;
        vertices->u1 = 0;
        vertices->v1 = 0;
        vertices->u2 = 0;
        vertices->v2 = 0;
        vertices->u3 = 0;
        vertices->v3 = 0;
        *(vu32 *)0x040004a8 = 0x20000000;
    }
    *(vu32 *)0x040004a4 = (renderContext->opacity << 16) | ((image->polygonId << 24) | 0xc0);
    *(vu32 *)0x04000440 = 1;
    *(vu32 *)0x04000444 = 0;
    Tr((s16)image->x, renderContext->yOffset + (s16)image->y, -renderContext->drawDepth);
    *(vu32 *)0x0400046c = 0x1000;
    *(vu32 *)0x0400046c = 0x1000;
    *(vu32 *)0x0400046c = 0x1000;
    tintColor = image->tintColor;
    vertex3Color = UiColor_ModulateRgb15(UiColor_Get(((u8 *)image)[0x18]), intensity, tintColor);
    switch (((u8 *)image)[0x20]) {
    case 0:
    default:
        vertex2Color = vertex3Color;
        vertex1Color = vertex3Color;
        vertex0Color = vertex3Color;
        break;
    case 1:
        vertex0Color = vertex3Color;
        vertex1Color = vertex2Color = UiColor_ModulateRgb15(UiColor_Get(((u8 *)image)[0x19]), intensity, tintColor);
        break;
    case 2:
        vertex1Color = vertex3Color;
        vertex0Color = vertex3Color;
        vertex3Color = vertex2Color = UiColor_ModulateRgb15(UiColor_Get(((u8 *)image)[0x19]), intensity, tintColor);
        break;
    }
    *(vu32 *)0x04000500 = 1;
    *(vu32 *)0x04000480 = vertex0Color;
    *(vu32 *)0x04000488 = (u16)(s16)(vertices->u0 >> 8) | ((u16)(s16)(vertices->v0 >> 8) << 16);
    *(vu32 *)0x0400048c = vertices->x0 | (vertices->y0 << 16);
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000480 = vertex1Color;
    *(vu32 *)0x04000488 = (u16)(s16)(vertices->u1 >> 8) | ((u16)(s16)(vertices->v1 >> 8) << 16);
    *(vu32 *)0x0400048c = vertices->x1 | (vertices->y1 << 16);
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000480 = vertex2Color;
    *(vu32 *)0x04000488 = (u16)(s16)(vertices->u2 >> 8) | ((u16)(s16)(vertices->v2 >> 8) << 16);
    *(vu32 *)0x0400048c = vertices->x2 | (vertices->y2 << 16);
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000480 = vertex3Color;
    *(vu32 *)0x04000488 = (u16)(s16)(vertices->u3 >> 8) | ((u16)(s16)(vertices->v3 >> 8) << 16);
    *(vu32 *)0x0400048c = vertices->x3 | (vertices->y3 << 16);
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000504 = 0;
    *(vu32 *)0x04000448 = 1;
}
