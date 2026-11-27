#include "types.h"
typedef struct { s16 x, y, width, height; } SpritePieceRect;
typedef struct { s32 pieceCount; SpritePieceRect pieces[1]; } SpritePieceTableView;
typedef struct { s16 x, y, z; } SpriteProjectedPositionS16;
typedef struct {
    s32 polygonMode; u8 alpha; u8 p68[3]; s32 fogEnabled, textureFormat, textureCoordinateGenerationMode, textureWidthCode, textureHeightCode, textureRepeatAxes, textureFlipAxes, colorZeroTransparent, textureAddress, paletteFormat, paletteAddress;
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
static inline void G3_PopMtx(s32 matrixPopCount) { REG(0x4000448) = matrixPopCount; }
static inline void G3_Translate(s32 x, s32 y, s32 z) { REG(0x4000470) = x; REG(0x4000470) = y; REG(0x4000470) = z; }
static inline void G3_Scale(s32 x, s32 y, s32 z) { REG(0x400046c) = x; REG(0x400046c) = y; REG(0x400046c) = z; }
extern const s16 gFxSinCosFirstQuadrantView[8192];
extern void G3_RotZ(s32 sineFx12, s32 cosineFx12);
extern s32 Texture_GetWidthCodeThunk(s32 textureWidth);
extern s32 Texture_GetHeightCodeThunk(s32 textureHeight);
extern void Graphics_QueueTexturedQuadWithMatrix43(void *material, s32 transformMatrix43, void *vertexPositions, void *vertexColors, void *textureCoordinatesFx12, s32 polygonId);

s32 SpriteAnimLayer_Draw(SpriteAnimLayerDrawView *layer, s32 paletteAddress, s32 polygonId, SpriteProjectedPositionS16 *projectedPosition, u32 flags, u16 color, u8 alpha, s32 pivotX, s32 pivotY,
                  s32 scaleX, s32 scaleY, u16 rotationAngle, s32 usePieceDepth, s16 *pieceDepths, s32 depthOffset, s32 scaleZ)
{
    SpriteDrawDescriptorView descriptor;
    s32 textureCoordinates[4][3];
    s16 vertices[12];
    u16 vertexColors[4];
    s32 layerOffsetX;
    s32 layerOffsetY;
    s32 flipX;
    s32 adjustedRotation;
    s32 mirroredPivotX;
    s16 pieceVertexZ;
    u8 *commandData;
    s32 pieceIndex;
    s32 textureByteOffset;
    s32 effectiveAlpha;
    s32 mirroredPivotY;
    s32 flipY;
    s32 pieceCount;
    s32 sineCosineTableIndex;
    SpritePieceRect *piece;
    s32 textureUEndFx12;
    s32 textureVEndFx12;
    s32 pieceLeft;
    s32 pieceTop;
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
        s32 grayscaleRed = (s16)(*(volatile u16 *)&color & 0x1f);
        s32 grayscaleGreen = grayscaleRed, grayscaleBlue = grayscaleRed;
        if (grayscaleRed < 0) grayscaleRed = 0;
        if (grayscaleGreen < 0) grayscaleGreen = 0;
        if (grayscaleBlue < 0) grayscaleBlue = 0;
        vertexColors[3] = grayscaleRed | (grayscaleGreen << 5) | (grayscaleBlue << 10);
        vertexColors[2] = vertexColors[3];
        vertexColors[1] = vertexColors[3];
        vertexColors[0] = vertexColors[3];
    } else {
        {
            u16 inputVertexColor = *(volatile u16 *)&color;
            vertexColors[3] = inputVertexColor;
            vertexColors[2] = inputVertexColor;
            vertexColors[1] = inputVertexColor;
            vertexColors[0] = inputVertexColor;
        }
    }
    layerOffsetX = ((s16 *)layer->currentCommand)[5];
    layerOffsetY = ((s16 *)layer->currentCommand)[6];
    flipX = flags & 2;
    if (flipX) { s32 m1 = -1; layerOffsetX = layerOffsetX * m1; }
    flipY = flags & 4;
    if (flipY) { s32 m1 = -1; layerOffsetY = layerOffsetY * m1; }
    if (flags & 0x200000) { s32 m1 = -1; layerOffsetX = layerOffsetX * m1; }
    if (flags & 0x400000) { s32 m1 = -1; layerOffsetY = layerOffsetY * m1; }
    if (flags & 0x800000) {
        s32 savedLayerOffsetX = layerOffsetX;
        layerOffsetX = layerOffsetY;
        layerOffsetY = savedLayerOffsetX;
    }
    G3_PushMtx();
    G3_Translate(projectedPosition->x + layerOffsetX, projectedPosition->y + 8 + layerOffsetY, depthOffset << 7);
    mirroredPivotX = pivotX;
    mirroredPivotY = pivotY;
    adjustedRotation = rotationAngle;
    if (flipX) {
        { s32 m1 = -1; mirroredPivotX = mirroredPivotX * m1; }
        adjustedRotation = (u16)(0x10000 - adjustedRotation);
    }
    if (flipY) {
        s32 m2 = -1;
        adjustedRotation = (u16)(0x10000 - adjustedRotation);
        mirroredPivotY = mirroredPivotY * m2;
    }
    G3_Translate(mirroredPivotX, mirroredPivotY, 0);
    sineCosineTableIndex = (adjustedRotation >> 4) * 2;
    G3_RotZ(gFxSinCosFirstQuadrantView[sineCosineTableIndex], gFxSinCosFirstQuadrantView[sineCosineTableIndex + 1]);
    G3_Scale(scaleX, scaleY, scaleZ);
    G3_Translate(-mirroredPivotX, -mirroredPivotY, 0);
    switch (layer->animationEntry->commandData[3]) {
    case 0:
        descriptor.textureFormat = 1;
        descriptor.colorZeroTransparent = 0;
        break;
    case 1:
        descriptor.textureFormat = 6;
        descriptor.colorZeroTransparent = 0;
        break;
    case 2:
        descriptor.textureFormat = 4;
        descriptor.colorZeroTransparent = 1;
        break;
    }
    q = 0;
    descriptor.polygonMode = q;
    if (flags & 0x40000) q = 1;
    descriptor.fogEnabled = q;
    descriptor.alpha = effectiveAlpha;
    descriptor.paletteFormat = descriptor.textureFormat;
    descriptor.textureCoordinateGenerationMode = 1;
    descriptor.paletteAddress = paletteAddress;
    descriptor.textureRepeatAxes = 3;
    textureByteOffset = 0;
    descriptor.textureFlipAxes = textureByteOffset;
    pieceCount = layer->pieceTable->pieceCount;
    if (flags & 0x40) pieceCount = 1;
    pieceIndex = 0;
    pieceVertexZ = (s16)(projectedPosition->z + ((s16 *)layer->currentCommand)[2]);
    textureCoordinates[3][2] = pieceIndex;
    textureCoordinates[2][2] = pieceIndex;
    textureCoordinates[1][2] = pieceIndex;
    textureCoordinates[0][2] = pieceIndex;
    if (pieceCount > 0) do {
        piece = (SpritePieceRect *)((u8 *)layer->pieceTable + 4 + pieceIndex * 8);
        descriptor.textureAddress = (s32)(layer->textureAddress + textureByteOffset);
        descriptor.textureWidthCode = Texture_GetWidthCodeThunk(piece->width);
        descriptor.textureHeightCode = Texture_GetHeightCodeThunk(piece->height);
        textureUEndFx12 = (s32)((u32)(s32)piece->width << 12);
        textureVEndFx12 = (s32)((u32)(s32)piece->height << 12);
        if (effectiveDrawFlags & 2) {
            textureUEndFx12 -= 0x1000;
            pieceLeft = 1 - (piece->x + piece->width);
            textureCoordinates[0][0] = textureUEndFx12;
            textureCoordinates[1][0] = textureUEndFx12;
            textureCoordinates[2][0] = -0x1000;
            textureCoordinates[3][0] = -0x1000;
        } else {
            pieceLeft = piece->x;
            textureCoordinates[0][0] = 0;
            textureCoordinates[1][0] = 0;
            textureCoordinates[2][0] = textureUEndFx12;
            textureCoordinates[3][0] = textureUEndFx12;
        }
        if (effectiveDrawFlags & 4) {
            textureVEndFx12 -= 0x1000;
            pieceTop = 1 - (piece->y + piece->height);
            textureCoordinates[0][1] = textureVEndFx12;
            textureCoordinates[3][1] = textureVEndFx12;
            textureCoordinates[1][1] = -0x1000;
            textureCoordinates[2][1] = -0x1000;
        } else {
            pieceTop = piece->y;
            textureCoordinates[0][1] = 0;
            textureCoordinates[1][1] = textureVEndFx12;
            textureCoordinates[2][1] = textureVEndFx12;
            textureCoordinates[3][1] = 0;
        }
        if (usePieceDepth != 0 && pieceIndex > 0) {
            s32 pieceDepthIndex = 0;
            switch (pieceIndex - 1) {
            case 0:
                if (effectiveDrawFlags & 2) pieceDepthIndex = 1;
                break;
            case 1:
                if ((effectiveDrawFlags & 2) == 0) pieceDepthIndex = 1;
                break;
            case 2:
                pieceDepthIndex = (effectiveDrawFlags & 2) ? 3 : 2;
                break;
            case 3:
                pieceDepthIndex = (effectiveDrawFlags & 2) ? 2 : 3;
                break;
            }
            pieceVertexZ = (s16)(((s16 *)layer->currentCommand)[2] + pieceDepths[pieceDepthIndex]);
        }
        if (usePieceDepth == 0 && pieceIndex != 0) {
            descriptor.textureFlipAxes = 2;
        }
        {
            s16 rightVertexX = pieceLeft + piece->width;
            s16 bottomVertexY = pieceTop + piece->height;
            s16 leftVertexX = pieceLeft;
            s16 topVertexY = pieceTop;
            vertices[1] = topVertexY;
            vertices[10] = topVertexY;
            vertices[4] = bottomVertexY;
            vertices[7] = bottomVertexY;
            vertices[6] = rightVertexX;
            vertices[9] = rightVertexX;
            vertices[0] = leftVertexX;
            vertices[3] = leftVertexX;
            vertices[11] = pieceVertexZ;
            vertices[8] = vertices[11];
            vertices[5] = vertices[11];
            vertices[2] = vertices[11];
        }
        textureByteOffset = (s32)((u32)textureByteOffset + (u32)(piece->width * piece->height));
        Graphics_QueueTexturedQuadWithMatrix43(&descriptor, 0, vertices, vertexColors, textureCoordinates, polygonId);
        pieceIndex++;
    } while (pieceIndex < pieceCount);
    polygonId = (s32)((u32)polygonId + 1);
    G3_PopMtx(1);
    if (polygonId > 0x14) polygonId = 0x11;
    return polygonId;
}
