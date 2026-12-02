#include "types.h"
typedef struct { s16 x, y, z; } V3;
typedef struct {
    u8 pad[0x10];
    s16 projectedX, projectedY, projectedZ;
    u8 pad16[0xc];
    s16 screenOffsetX, screenOffsetY, depthOffset;
    u8 alpha, flags;
    u16 pad2a;
    u32 rotation;
    s32 scaleX, scaleY;
} E;
typedef struct { u8 pad[0x10]; s32 textureAddress, paletteAddress, textureFormat; } P;
typedef struct {
    s32 f0;
    u8 alpha;
    s32 f8;
    s32 textureFormat;
    s32 one;
    s32 textureWidthCode;
    s32 textureHeightCode;
    s32 three;
    s32 f20;
    s32 flag;
    s32 textureAddress;
    s32 st2;
    s32 paletteAddress;
} Ob;
typedef struct {
    s16 vertexColors[4];
    V3 vertices[4];
    s32 texCoords[12];
    Ob drawParams;
    u8 transform[0x30];
} L;
extern void Sprite_ApplyDrawTransform(void *out, s32 screenX, s32 screenY, s32 drawZ, s32 scaleX, s32 scaleY, s32 flags, s32 rotation);
extern s32 Texture_GetWidthCode(s32 a);
extern s32 Texture_GetHeightCode(s32 height);
extern s32 Graphics_AdvancePolygonId(void);
extern void Graphics_QueueTexturedQuadWithMatrix43(void *material, void *transformMatrix43, void *vertexPositions, void *vertexColors, void *textureCoordinatesFx12, s32 polygonId);
void ItemIconRenderer_DrawInstance(P *resource, E *instance)
{
    L drawState;
    s16 vertexZ;
    V3 *vertices;
    s32 textureFormat;
    if ((instance->flags & 1) == 0 || instance->alpha == 0) return;
    Sprite_ApplyDrawTransform(drawState.transform, (s16)(instance->projectedX + instance->screenOffsetX), (s16)(instance->projectedY + 8 + instance->screenOffsetY), (s16)(instance->projectedZ + instance->depthOffset), instance->scaleX, instance->scaleY, instance->flags, (u16)instance->rotation);
    drawState.vertexColors[0] = 0x7fff;
    drawState.vertexColors[1] = 0x7fff;
    drawState.vertexColors[2] = 0x7fff;
    drawState.vertexColors[3] = 0x7fff;
    textureFormat = resource->textureFormat;
    drawState.drawParams.textureFormat = textureFormat;
    switch (textureFormat) {
    case 0:
        return;
    case 2:
    case 3:
    case 4:
    case 5:
        drawState.drawParams.flag = 1;
        break;
    case 1:
    case 6:
    case 7:
        drawState.drawParams.flag = 0;
        break;
    }
    drawState.drawParams.one = 1;
    drawState.drawParams.three = 3;
    drawState.drawParams.f20 = 0;
    drawState.drawParams.f0 = 0;
    drawState.drawParams.alpha = instance->alpha;
    drawState.drawParams.f8 = 0;
    drawState.drawParams.st2 = drawState.drawParams.textureFormat;
    drawState.drawParams.paletteAddress = resource->paletteAddress;
    drawState.drawParams.textureAddress = resource->textureAddress;
    drawState.drawParams.textureWidthCode = Texture_GetWidthCode(0x10);
    drawState.drawParams.textureHeightCode = Texture_GetHeightCode(0x10);
    vertexZ = instance->projectedZ + instance->depthOffset;
    if (instance->flags & 2) {
        drawState.texCoords[0] = 0xf000;
        drawState.texCoords[3] = 0xf000;
        drawState.texCoords[6] = 0xf000 - 0x10000;
        drawState.texCoords[9] = 0xf000 - 0x10000;
    } else {
        drawState.texCoords[0] = 0;
        drawState.texCoords[3] = 0;
        drawState.texCoords[6] = 0x10000;
        drawState.texCoords[9] = 0x10000;
    }
    if (instance->flags & 4) {
        drawState.texCoords[1] = 0xf000;
        drawState.texCoords[4] = 0xf000 - 0x10000;
        drawState.texCoords[7] = 0xf000 - 0x10000;
        drawState.texCoords[10] = 0xf000;
    } else {
        drawState.texCoords[1] = 0;
        drawState.texCoords[4] = 0x10000;
        drawState.texCoords[7] = 0x10000;
        drawState.texCoords[10] = 0;
    }
    vertices = drawState.vertices;
    drawState.vertices[0].x = -8;
    drawState.vertices[0].y = -8;
    drawState.vertices[0].z = vertexZ;
    vertices[1].x = -8;
    vertices[1].y = 8;
    vertices[1].z = vertexZ;
    vertices[2].x = 8;
    vertices[2].y = 8;
    vertices[2].z = vertexZ;
    vertices[3].x = 8;
    vertices[3].y = -8;
    vertices[3].z = vertexZ;
    Graphics_QueueTexturedQuadWithMatrix43(&drawState.drawParams, drawState.transform, drawState.vertices, drawState.vertexColors, drawState.texCoords, Graphics_AdvancePolygonId());
}
