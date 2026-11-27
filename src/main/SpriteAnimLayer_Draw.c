#include "types.h"
typedef struct { s16 x, y, w, h; } SpritePieceRect;
typedef struct { s32 pieceCount; SpritePieceRect e[1]; } SpritePieceTableView;
typedef struct { s16 x, y, z; } V3;
typedef struct {
    s32 f64; u8 alpha; u8 p68[3]; s32 f6c, textureFormat, f74, textureWidthCode, textureHeightCode, f80, f84, f88, textureAddress, f90, paletteAddress;
} SpriteDrawDescriptorView;
typedef struct {
    struct { u8 pad[0x10]; u8 *commandData; } *animationEntry;
    SpritePieceTableView *pieceTable;
    u8 *currentCommand;
    u8 *graphicsRequest;
    u8 *textureAddress;
    u8 p0[0x36 - 0x14];
    u16 layerFlags;
} SpriteAnimLayerDrawView;
#define REG(a) (*(vu32 *)(a))
static inline void G3_PushMtx(void) { REG(0x4000444) = 0; }
static inline void G3_PopMtx(s32 n) { REG(0x4000448) = n; }
static inline void G3_Translate(s32 x, s32 y, s32 z) { REG(0x4000470) = x; REG(0x4000470) = y; REG(0x4000470) = z; }
static inline void G3_Scale(s32 x, s32 y, s32 z) { REG(0x400046c) = x; REG(0x400046c) = y; REG(0x400046c) = z; }
extern const s16 gFxSinCosFirstQuadrantView[8192];
extern void G3_RotZ(s32 a, s32 b);
extern s32 Texture_GetWidthCodeThunk(s32 a);
extern s32 Texture_GetHeightCodeThunk(s32 a);
extern void Graphics_QueueTexturedQuadWithMatrix43(void *d, s32 a, void *pts, void *col, void *v, s32 h);

s32 SpriteAnimLayer_Draw(SpriteAnimLayerDrawView *layer, s32 paletteAddress, s32 polygonId, V3 *projectedPosition, u32 flags, u16 color, u8 alpha, s32 pivotX, s32 pivotY,
                  s32 scx, s32 scy, u16 rot, s32 usePieceDepth, s16 *pieceDepths, s32 depthOffset, s32 scz)
{
    SpriteDrawDescriptorView descriptor;
    s32 textureCoordinates[4][3];
    s16 vertices[12];
    u16 vertexColors[4];
    s32 sx;
    s32 sy;
    s32 flipX;
    s32 ang;
    s32 tx;
    s16 z;
    u8 *commandData;
    s32 pieceIndex;
    s32 textureByteOffset;
    s32 effectiveAlpha;
    s32 ty;
    s32 flipY;
    s32 pieceCount;
    s32 i;
    SpritePieceRect *piece;
    s32 w;
    s32 h;
    s32 xo;
    s32 yo;
    s32 q;
    s32 effectiveDrawFlags;
    if (layer->layerFlags & 4) return polygonId;
    if (layer->pieceTable == 0 || layer->currentCommand == 0) return polygonId;
    if (layer->animationEntry == 0) return polygonId;
    commandData = layer->animationEntry->commandData;
    if (commandData == 0) return polygonId;
    if (layer->currentCommand[0] == 6) return polygonId;
    effectiveDrawFlags = (flags & layer->currentCommand[6] & 1) | ((flags ^ layer->currentCommand[6]) & 6);
    if ((effectiveDrawFlags & 1) == 0) return polygonId;
    effectiveAlpha = ((0x1f - commandData[2]) * alpha) / 0x1f;
    if (effectiveAlpha > 0x1f) effectiveAlpha = 0x1f;
    if (effectiveAlpha < 0) effectiveAlpha = 0;
    if (effectiveAlpha == 0) return polygonId;
    if (flags & 0x2000000) {
        s32 c = (s16)(*(volatile u16 *)&color & 0x1f);
        s32 c1 = c, c2 = c;
        if (c < 0) c = 0;
        if (c1 < 0) c1 = 0;
        if (c2 < 0) c2 = 0;
        vertexColors[3] = c | (c1 << 5) | (c2 << 10);
        vertexColors[2] = vertexColors[3];
        vertexColors[1] = vertexColors[3];
        vertexColors[0] = vertexColors[3];
    } else {
        {
            u16 cc = *(volatile u16 *)&color;
            vertexColors[3] = cc;
            vertexColors[2] = cc;
            vertexColors[1] = cc;
            vertexColors[0] = cc;
        }
    }
    sx = ((s16 *)layer->currentCommand)[5];
    sy = ((s16 *)layer->currentCommand)[6];
    flipX = flags & 2;
    if (flipX) { s32 m1 = -1; sx = sx * m1; }
    flipY = flags & 4;
    if (flipY) { s32 m1 = -1; sy = sy * m1; }
    if (flags & 0x200000) { s32 m1 = -1; sx = sx * m1; }
    if (flags & 0x400000) { s32 m1 = -1; sy = sy * m1; }
    if (flags & 0x800000) {
        s32 tmp = sx;
        sx = sy;
        sy = tmp;
    }
    G3_PushMtx();
    G3_Translate(projectedPosition->x + sx, projectedPosition->y + 8 + sy, depthOffset << 7);
    tx = pivotX;
    ty = pivotY;
    ang = rot;
    if (flipX) {
        { s32 m1 = -1; tx = tx * m1; }
        ang = (u16)(0x10000 - ang);
    }
    if (flipY) {
        s32 m2 = -1;
        ang = (u16)(0x10000 - ang);
        ty = ty * m2;
    }
    G3_Translate(tx, ty, 0);
    i = (ang >> 4) * 2;
    G3_RotZ(gFxSinCosFirstQuadrantView[i], gFxSinCosFirstQuadrantView[i + 1]);
    G3_Scale(scx, scy, scz);
    G3_Translate(-tx, -ty, 0);
    switch (layer->animationEntry->commandData[3]) {
    case 0:
        descriptor.textureFormat = 1;
        descriptor.f88 = 0;
        break;
    case 1:
        descriptor.textureFormat = 6;
        descriptor.f88 = 0;
        break;
    case 2:
        descriptor.textureFormat = 4;
        descriptor.f88 = 1;
        break;
    }
    q = 0;
    descriptor.f64 = q;
    if (flags & 0x40000) q = 1;
    descriptor.f6c = q;
    descriptor.alpha = effectiveAlpha;
    descriptor.f90 = descriptor.textureFormat;
    descriptor.f74 = 1;
    descriptor.paletteAddress = paletteAddress;
    descriptor.f80 = 3;
    textureByteOffset = 0;
    descriptor.f84 = textureByteOffset;
    pieceCount = layer->pieceTable->pieceCount;
    if (flags & 0x40) pieceCount = 1;
    pieceIndex = 0;
    z = (s16)(projectedPosition->z + ((s16 *)layer->currentCommand)[2]);
    textureCoordinates[3][2] = pieceIndex;
    textureCoordinates[2][2] = pieceIndex;
    textureCoordinates[1][2] = pieceIndex;
    textureCoordinates[0][2] = pieceIndex;
    if (pieceCount > 0) do {
        piece = (SpritePieceRect *)((u8 *)layer->pieceTable + 4 + pieceIndex * 8);
        descriptor.textureAddress = (s32)(layer->textureAddress + textureByteOffset);
        descriptor.textureWidthCode = Texture_GetWidthCodeThunk(piece->w);
        descriptor.textureHeightCode = Texture_GetHeightCodeThunk(piece->h);
        w = (s32)((u32)(s32)piece->w << 12);
        h = (s32)((u32)(s32)piece->h << 12);
        if (effectiveDrawFlags & 2) {
            w -= 0x1000;
            xo = 1 - (piece->x + piece->w);
            textureCoordinates[0][0] = w;
            textureCoordinates[1][0] = w;
            textureCoordinates[2][0] = -0x1000;
            textureCoordinates[3][0] = -0x1000;
        } else {
            xo = piece->x;
            textureCoordinates[0][0] = 0;
            textureCoordinates[1][0] = 0;
            textureCoordinates[2][0] = w;
            textureCoordinates[3][0] = w;
        }
        if (effectiveDrawFlags & 4) {
            h -= 0x1000;
            yo = 1 - (piece->y + piece->h);
            textureCoordinates[0][1] = h;
            textureCoordinates[3][1] = h;
            textureCoordinates[1][1] = -0x1000;
            textureCoordinates[2][1] = -0x1000;
        } else {
            yo = piece->y;
            textureCoordinates[0][1] = 0;
            textureCoordinates[1][1] = h;
            textureCoordinates[2][1] = h;
            textureCoordinates[3][1] = 0;
        }
        if (usePieceDepth != 0 && pieceIndex > 0) {
            s32 ix = 0;
            switch (pieceIndex - 1) {
            case 0:
                if (effectiveDrawFlags & 2) ix = 1;
                break;
            case 1:
                if ((effectiveDrawFlags & 2) == 0) ix = 1;
                break;
            case 2:
                ix = (effectiveDrawFlags & 2) ? 3 : 2;
                break;
            case 3:
                ix = (effectiveDrawFlags & 2) ? 2 : 3;
                break;
            }
            z = (s16)(((s16 *)layer->currentCommand)[2] + pieceDepths[ix]);
        }
        if (usePieceDepth == 0 && pieceIndex != 0) {
            descriptor.f84 = 2;
        }
        {
            s16 x1 = xo + piece->w;
            s16 y1 = yo + piece->h;
            s16 x0 = xo;
            s16 y0 = yo;
            vertices[1] = y0;
            vertices[10] = y0;
            vertices[4] = y1;
            vertices[7] = y1;
            vertices[6] = x1;
            vertices[9] = x1;
            vertices[0] = x0;
            vertices[3] = x0;
            vertices[11] = z;
            vertices[8] = vertices[11];
            vertices[5] = vertices[11];
            vertices[2] = vertices[11];
        }
        textureByteOffset = (s32)((u32)textureByteOffset + (u32)(piece->w * piece->h));
        Graphics_QueueTexturedQuadWithMatrix43(&descriptor, 0, vertices, vertexColors, textureCoordinates, polygonId);
        pieceIndex++;
    } while (pieceIndex < pieceCount);
    polygonId = (s32)((u32)polygonId + 1);
    G3_PopMtx(1);
    if (polygonId > 0x14) polygonId = 0x11;
    return polygonId;
}
