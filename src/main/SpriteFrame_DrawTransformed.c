#include "types.h"

typedef struct { s16 x, y, w, h; } Ent;
typedef struct { s32 quadCount; u16 textureOffsetBlocks16; u16 pad; Ent e[1]; } Rec;
typedef struct { u16 frameId; u16 layoutOffset; } Te;
typedef struct { u16 textureKind; u16 frameCount; u8 *textureAddress; s32 paletteAddress; Te frames[1]; } Pk;
typedef struct {
    s32 f64; u8 alpha; u8 p68[3]; s32 f6c;
    s32 textureFormat;
    s32 f74;
    s32 textureWidthCode;
    s32 textureHeightCode;
    s32 f80;
    s32 f84;
    s32 f88;
    s32 textureAddress;
    s32 f90;
    s32 paletteAddress;
} D;
extern void Sprite_ApplyDrawTransform(s32 p, s32 b, s32 c, s32 d, s32 e, s32 f, u32 flags, u16 ang);
extern s32 Texture_GetWidthCode(s32 a);
extern s32 Texture_GetHeightCode(s32 a);
extern void Graphics_QueueTexturedQuadWithMatrix43(void *d, s32 a, void *pts, void *col, void *v, s32 h);
void SpriteFrame_DrawTransformed(Pk *frameSet, s32 frameId, s32 drawX, s32 drawY, s16 drawZ, s32 scaleX, s32 scaleY, u32 flags, s8 g, s32 polygonId, u8 alpha, s32 usePieceDepth, s16 *pieceDepths, u16 rotation, s16 verticalOffset, u16 color, s32 depthOffset)
{
    s32 textureByteOffset;
    s32 vertexZ;
    D drawParams;
    s32 texCoords[4][3];
    s16 vertices[12];
    u16 vertexColors[4];
    u8 *textureBase;
    s32 t;
    s32 left;
    s32 top;
    s32 frameCount;
    s32 zz;
    s16 right;
    s32 textureHeightFx12;
    vu32 *gx;
    Rec *frame;
    s32 idx;
    s32 textureWidthFx12;
    s32 w;
    s16 bottom;
    Ent *quad;
    s32 pieceDepthIndex;
    if ((flags & 1) == 0 || alpha == 0) return;
    frameCount = frameSet->frameCount;
    idx = 0;
    for (;;) {
        if (idx >= frameCount) return;
        if (frameId == ((Te *)((u8 *)frameSet + 0xc))[idx].frameId) break;
        idx++;
    }
    gx = (vu32 *)0x4000444;
    gx[0] = 0;
    gx[11] = 0;
    gx[11] = 0;
    gx[11] = (u32)depthOffset << 7;
    Sprite_ApplyDrawTransform(0, drawX, (s16)((u32)drawY + (u32)(s32)verticalOffset), drawZ, scaleX, scaleY, flags, rotation);
    vertexColors[0] = vertexColors[1] = vertexColors[2] = vertexColors[3] = color;
    switch (frameSet->textureKind) {
    case 0:
        drawParams.textureFormat = 1;
        drawParams.f88 = 0;
        break;
    case 1:
        drawParams.textureFormat = 6;
        drawParams.f88 = 0;
        break;
    case 2:
        drawParams.textureFormat = 4;
        drawParams.f88 = 1;
        break;
    }
    t = 0;
    drawParams.f64 = t;
    drawParams.alpha = alpha;
    if (flags & 0x40000) t = 1;
    drawParams.f74 = 1;
    drawParams.f80 = 3;
    drawParams.f90 = drawParams.textureFormat;
    textureByteOffset = 0;
    drawParams.f84 = textureByteOffset;
    drawParams.f6c = t;
    drawParams.paletteAddress = frameSet->paletteAddress;
    frame = (Rec *)((u8 *)frameSet + 0xc + ((Te *)((u8 *)frameSet + 0xc))[idx].layoutOffset);
    textureBase = frameSet->textureAddress + (frame->textureOffsetBlocks16 << 4);
    idx = textureByteOffset;
    vertexZ = *(volatile s16 *)&drawZ;
    if (frame->quadCount > 0) {
        quad = (Ent *)((u8 *)frame + 8);
        do {
            drawParams.textureAddress = (s32)(textureBase + textureByteOffset);
            textureByteOffset = (s32)((u32)textureByteOffset + (u32)(quad->w * quad->h));
            drawParams.textureWidthCode = Texture_GetWidthCode(quad->w);
            drawParams.textureHeightCode = Texture_GetHeightCode(quad->h);
            w = quad->w;
            textureWidthFx12 = (s32)((u32)w << 12);
            textureHeightFx12 = (s32)((u32)(s32)quad->h << 12);
            if (flags & 2) {
                left = 1 - (quad->x + w);
                texCoords[0][0] = textureWidthFx12 - 0x1000;
                texCoords[1][0] = textureWidthFx12 - 0x1000;
                texCoords[2][0] = -0x1000;
                texCoords[3][0] = -0x1000;
            } else {
                left = quad->x;
                texCoords[0][0] = 0;
                texCoords[1][0] = 0;
                texCoords[2][0] = textureWidthFx12;
                texCoords[3][0] = textureWidthFx12;
            }
            if (flags & 4) {
                top = 1 - (quad->y + quad->h);
                texCoords[0][1] = textureHeightFx12 - 0x1000;
                texCoords[3][1] = textureHeightFx12 - 0x1000;
                texCoords[1][1] = -0x1000;
                texCoords[2][1] = -0x1000;
            } else {
                top = quad->y;
                texCoords[0][1] = 0;
                texCoords[1][1] = textureHeightFx12;
                texCoords[2][1] = textureHeightFx12;
                texCoords[3][1] = 0;
            }
            right = left + quad->w;
            bottom = top + quad->h;
            if (usePieceDepth != 0 && idx > 0) {
                pieceDepthIndex = 0;
                switch (idx - 1) {
                case 0:
                    if (flags & 2) pieceDepthIndex = 1;
                    break;
                case 1:
                    if ((flags & 2) == 0) pieceDepthIndex = 1;
                    break;
                case 2:
                    pieceDepthIndex = (flags & 2) ? 3 : 2;
                    break;
                case 3:
                    pieceDepthIndex = (flags & 2) ? 2 : 3;
                    break;
                }
                vertexZ = pieceDepths[pieceDepthIndex];
            }
            vertices[11] = vertexZ;
            vertices[6] = right;
            vertices[9] = right;
            zz = vertices[11];
            vertices[0] = (s16)left;
            vertices[3] = (s16)left;
            vertices[1] = (s16)top;
            vertices[10] = (s16)top;
            vertices[4] = bottom;
            vertices[7] = bottom;
            vertices[8] = zz;
            vertices[5] = zz;
            vertices[2] = zz;
            Graphics_QueueTexturedQuadWithMatrix43(&drawParams, 0, vertices, vertexColors, texCoords, polygonId);
            idx++;
            quad++;
        } while (idx < frame->quadCount);
    }
    *(vu32 *)0x4000448 = 1;
}
