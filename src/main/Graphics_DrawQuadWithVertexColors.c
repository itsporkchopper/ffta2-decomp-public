#include "types.h"

typedef struct {
    s16 drawOffsetX;
    s16 drawOffsetY;
    s32 depthOffset;
    s32 depthBias;
    s32 drawWidthFx12;
    s32 drawHeightFx12;
    u16 vertex0Color;
    u16 vertex1Color;
    u16 vertex2Color;
    u16 vertex3Color;
    u8 polygonAlpha;
    u8 polygonId;
    u8 pad1e[2];
    u32 textureFormat;
    u32 textureWidthSizeCode;
    u32 textureHeightSizeCode;
    u32 textureBaseByteOffset;
    u32 paletteBaseByteOffset;
    s32 vertex0TextureUFx12;
    s32 vertex1TextureUFx12;
    s32 vertex2TextureUFx12;
    s32 vertex3TextureUFx12;
    s32 vertex0TextureVFx12;
    s32 vertex1TextureVFx12;
    s32 vertex2TextureVFx12;
    s32 vertex3TextureVFx12;
} GraphicsVertexColorQuadParametersView;

static inline u32 tex(s32 textureVFx12, s32 textureUFx12)
{
    s16 textureVFx4 = textureVFx12 >> 8;
    s16 textureUFx4 = textureUFx12 >> 8;
    return (u16)textureUFx4 | ((u16)textureVFx4 << 16);
}

static inline u32 vtx(s32 yFx12, s32 xFx12)
{
    s16 vertexY = yFx12 >> 12;
    s16 vertexX = xFx12 >> 12;
    return (u16)vertexX | ((u16)vertexY << 16);
}

#define W(a) (*(vu32 *)(a))

static inline void tr(s32 translateX, s32 translateY, s32 translateZ) { W(0x04000470) = translateX; W(0x04000470) = translateY; W(0x04000470) = translateZ; }
void Graphics_DrawQuadWithVertexColors(GraphicsVertexColorQuadParametersView *quad)
{
    if (quad->textureFormat == 0) {
        W(0x040004a8) = 0x20000000;
    } else {
        W(0x040004a8) = (quad->textureBaseByteOffset >> 3) | (quad->textureFormat << 26) | (quad->textureWidthSizeCode << 20) | (quad->textureHeightSizeCode << 23) | 0x30000 | 0x20000000;
        W(0x040004ac) = quad->paletteBaseByteOffset >> (4 - (quad->textureFormat == 2));
    }
    if (quad->polygonId == 0) {
        quad->polygonId = 0x1c;
    }
    W(0x040004a4) = (quad->polygonAlpha << 16) | ((quad->polygonId << 24) | 0xc0);
    W(0x04000440) = 1;
    W(0x04000444) = 0;
    { s32 translateDepth = -quad->depthOffset; translateDepth += quad->depthBias; tr(quad->drawOffsetX, quad->drawOffsetY, translateDepth); }
    W(0x04000500) = 1;
    W(0x04000480) = quad->vertex0Color;
    if (quad->textureFormat != 0) {
        W(0x04000488) = tex(quad->vertex0TextureVFx12, quad->vertex0TextureUFx12);
    }
    W(0x0400048c) = 0;
    W(0x0400048c) = 0;
    W(0x04000480) = quad->vertex1Color;
    if (quad->textureFormat != 0) {
        W(0x04000488) = tex(quad->vertex1TextureVFx12, quad->vertex1TextureUFx12);
    }
    W(0x0400048c) = vtx(quad->drawHeightFx12, 0);
    W(0x0400048c) = 0;
    W(0x04000480) = quad->vertex2Color;
    if (quad->textureFormat != 0) {
        W(0x04000488) = tex(quad->vertex2TextureVFx12, quad->vertex2TextureUFx12);
    }
    W(0x0400048c) = vtx(quad->drawHeightFx12, quad->drawWidthFx12);
    W(0x0400048c) = 0;
    W(0x04000480) = quad->vertex3Color;
    if (quad->textureFormat != 0) {
        W(0x04000488) = tex(quad->vertex3TextureVFx12, quad->vertex3TextureUFx12);
    }
    W(0x0400048c) = vtx(0, quad->drawWidthFx12);
    W(0x0400048c) = 0;
    W(0x04000504) = 0;
    W(0x04000448) = 1;
}
