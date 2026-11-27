#pragma opt_dead_code off
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#include "types.h"
typedef struct { u32 w[4]; } EfxComponentUvTransformView;
typedef struct { u32 elements[16]; } EfxMeshTransformMatrix4x4;
typedef struct { s32 a, b; } P2;
typedef struct { u8 pad[0x254]; P2 componentTextureParameterOffsets[4]; } EfxMeshElementTextureOffsetView;
typedef struct { s32 textureByteOffset, paletteByteOffset, c; } EfxMeshTextureDescriptorView;
typedef struct { u32 drawControlCode; u32 f4; s64 drawControlValue64; } EfxMeshDrawControlPrefix;
typedef struct { u8 pad[0x14]; u16 vertexCount; u8 pad2[0x1c - 0x16]; u16 referencedResourceCount; u8 pad3[0x184 - 0x1e]; s32 *referencedResourceNodes; } EfxMeshResourceReferenceView;
typedef struct {
    u8 textureUParameterChannel[0x10];
    u8 f10[0x24];
    u8 colorChannels[0x44];
    u8 f78[0x10];
    u8 componentKind;
    u8 pad89[6];
    u8 f8f;
    u8 pad90;
    s8 vertexColorMode;
    u16 drawControlCode : 3; u16 swapTextureCoordinatePairs : 1; u16 h4 : 2; u16 loopSpritePlayback : 1; u16 useConstantComponentColor : 1; u16 h8 : 1;
    s32 f94;
    EfxMeshResourceReferenceView *meshResource;
    u8 pad9c[0xd8 - 0x9c];
} EfxMeshComponentResourceView;
typedef struct {
    u8 pad0[0x30]; u8 drawControlCurve[0x10];
    u8 pad40[0x49 - 0x40]; u8 p49 : 5; u8 drawControlCode : 3;
    u8 f4a_a : 2; u8 meshTransformMode : 3; u8 pad4a : 3;
    u8 pad4b[0x50 - 0x4b];
    u8 f50[0xe0];
    u8 f130[0x20];
    EfxMeshComponentResourceView components[4];
    u8 pad4b0[1];
    u8 b4b1[0x1f];
    u8 f4d0_0 : 1; u8 skipVertexColorInterpolation : 1; u8 skipTextureCoordinateInterpolation : 1; u8 skipDirectionInterpolation : 1; u8 useSelectedMeshForComponents : 1; u8 f4d0_5 : 1; u8 useComponentTextureCoordinateScaling : 1; u8 useInterpolationWeightUvScaling : 1;
    u8 pad4d1[2];
    u8 advancePolygonIdPerComponent : 1; u8 useFixedMeshTranslationZ : 1; u8 pad4d3 : 6;
    u8 pad4d4[0x4e0 - 0x4d4];
    EfxMeshResourceReferenceView *meshResources[0x20];
} EfxMeshElementResourceView;
typedef struct { u8 pad[0x4e4]; EfxMeshResourceReferenceView *adjacentMeshResources[0x20]; } EfxAdjacentMeshSlotView;
typedef struct { u16 drawControlCode:3; u16 swapTextureCoordinatePairs:1; u16 h4:2; u16 loopSpritePlayback:1; u16 useConstantComponentColor:1; u16 h8:1; u8 pad[0xd8-2]; } EfxMeshComponentFlagsView;
typedef struct { u8 pad[0x1e2]; EfxMeshComponentFlagsView h[4]; } QH;
typedef struct {
    EfxMeshTransformMatrix4x4 transformMatrix;
    s32 elementColorModulationRgba;
    s32 interpolationMeshAddress;
    P2 componentTextureCoordinateParameters[4];
    EfxMeshTextureDescriptorView componentTextureDescriptors[4];
    u8 pad98[0xf8 - 0x98];
    u8 componentDrawTypes[4];
    u8 componentDrawControlCodes[4];
    s32 componentColorModulations[4];
    EfxComponentUvTransformView componentUvTransformViews[4];
    s32 a_150[4];
    u8 a_160[4];
    u8 componentVertexColorModes[4];
    u8 useConstantComponentColors[4];
    u8 textureCoordinateTransformModes[4];
    u8 a_170[4];
    u8 a_174[4];
    P2 componentDrawControlWordPairs[4];
    s32 a_198[4];
    s32 interpolateMeshAttributes;
    s32 meshInterpolationWeightFx12;
    u8 componentCount;
    u8 meshTransformMode : 3; u8 b1_3 : 1; u8 skipVertexColorInterpolation : 1; u8 skipTextureCoordinateInterpolation : 1; u8 skipDirectionInterpolation : 1; u8 useComponentTextureCoordinateScaling : 1;
    u8 useInterpolationWeightUvScaling : 1;
    u8 pad1b3;
    s32 drawSortDepthBias;
    u8 advancePolygonIdPerComponent : 1; u8 useFixedMeshTranslationZ : 1;
} EfxMeshDrawParametersView;
extern void EfxElement_InitColorModulation(void *element, void *x, u8 *rgbaModulationOut);
extern void Color_MultiplyRgbaBytes(void *rgbaOut, void *leftRgba, void *rightRgba);
extern s32 Curve_EvaluateColorChannels(void *colorChannels, s32 playbackPosition);
extern s32 Curve_EvaluateChannel(void *channel, s32 playbackPosition);
extern s32 Curve_EvaluateLinearIntegerChannel(void *channel, s32 playbackPosition);
extern u8 *EfxElementResource_GetComponentTextureData(void *componentResource, void *textureDescriptorOut, void *uvMappingOut, s32 playbackPosition);
extern s32 Efx_DrawTexturedMeshResource(EfxMeshResourceReferenceView *meshResource, EfxMeshDrawParametersView *drawParameters, EfxMeshElementResourceView *elementResource);
extern EfxMeshDrawControlPrefix gEfxDrawControlCode;

#define F(EfxMeshDrawParametersView, off) (*(EfxMeshDrawParametersView *)((u8 *)element + (off)))


void EfxElement_DrawMeshComponents(u8 *element)
{
    EfxMeshDrawParametersView drawParameters;
    u8 elementModulationColor[4];
    EfxMeshElementResourceView *elementResource;
    EfxMeshComponentFlagsView *componentFlags;
    s32 sourceComponentIndex, packedComponentIndex, n;
    volatile s32 dead;
    s32 packedComponentColor;
    EfxMeshDrawControlPrefix *drawControlStorage;
    if (element[0] == 0) return;
    elementResource = F(EfxMeshElementResourceView *, 0x10);
    if (elementResource->meshTransformMode == 3 && F(s32, 0x24) == 0) return;
    if (elementResource->meshResources[0] == 0) return;
    EfxElement_InitColorModulation(element, element + 0x1f8, elementModulationColor);
    Color_MultiplyRgbaBytes(&drawParameters.elementColorModulationRgba, element + 0x208, elementModulationColor);
    drawParameters.transformMatrix = F(EfxMeshTransformMatrix4x4, 0x20c);
    drawParameters.meshTransformMode = elementResource->meshTransformMode;
    drawParameters.b1_3 = elementResource->f4d0_0 | elementResource->f4d0_5;
    drawParameters.skipVertexColorInterpolation = elementResource->skipVertexColorInterpolation;
    drawParameters.skipTextureCoordinateInterpolation = elementResource->skipTextureCoordinateInterpolation;
    drawParameters.skipDirectionInterpolation = elementResource->skipDirectionInterpolation;
    drawParameters.useComponentTextureCoordinateScaling = elementResource->useComponentTextureCoordinateScaling;
    drawParameters.useInterpolationWeightUvScaling = elementResource->useInterpolationWeightUvScaling;
    drawParameters.interpolateMeshAttributes = 0;
    sourceComponentIndex = 0;
    drawParameters.interpolationMeshAddress = 0;
    drawParameters.drawSortDepthBias = F(s32, 0x24c);
    drawParameters.advancePolygonIdPerComponent = elementResource->advancePolygonIdPerComponent;
    drawParameters.useFixedMeshTranslationZ = elementResource->useFixedMeshTranslationZ;
    packedComponentIndex = 0;
    drawParameters.componentCount = 0;
    goto cond;
body:
    {
        if (elementResource->components[sourceComponentIndex].componentKind == 0) goto next;
        componentFlags = (EfxMeshComponentFlagsView *)((u8 *)elementResource + 0x1e2);
        drawParameters.componentDrawTypes[packedComponentIndex] = elementResource->components[sourceComponentIndex].componentKind;
        drawParameters.textureCoordinateTransformModes[packedComponentIndex] = componentFlags[sourceComponentIndex].swapTextureCoordinatePairs;
        drawParameters.a_170[packedComponentIndex] = elementResource->components[sourceComponentIndex].f8f;
        switch (elementResource->components[sourceComponentIndex].componentKind) {
        case 0: goto next;
        case 1: {
            EfxMeshResourceReferenceView *selectedComponentMesh;
            u16 k;
            k = elementResource->useSelectedMeshForComponents;
            if (k != 0) selectedComponentMesh = elementResource->meshResources[F(s32, 0x250)];
            else selectedComponentMesh = elementResource->components[sourceComponentIndex].meshResource;
            if (selectedComponentMesh == 0) goto next;
            k = selectedComponentMesh->referencedResourceCount;
            if (k == 0) goto next;
            if (k == 1) {
                if (*selectedComponentMesh->referencedResourceNodes == 0) goto next;
                drawParameters.componentDrawTypes[packedComponentIndex] = 2;
            } else {
                s32 resourceReferenceIndex;
                for (resourceReferenceIndex = 0; resourceReferenceIndex < k; resourceReferenceIndex++) {
                }
            }
            break;
        }
        case 2:
        case 4:
            if (EfxElementResource_GetComponentTextureData(elementResource->components[sourceComponentIndex].textureUParameterChannel, &drawParameters.componentTextureDescriptors[packedComponentIndex], 0, F(s32, 0x28)) == 0) goto next;
            break;
        case 3: {
            u8 *textureFrameRecord = EfxElementResource_GetComponentTextureData(elementResource->components[sourceComponentIndex].textureUParameterChannel, &drawParameters.componentTextureDescriptors[packedComponentIndex], &drawParameters.componentUvTransformViews[packedComponentIndex], F(s32, 0x28));
            if (textureFrameRecord == 0) goto next;
            drawParameters.textureCoordinateTransformModes[packedComponentIndex] |= 2;
            *(s64 *)&drawParameters.componentDrawControlWordPairs[packedComponentIndex] = *(s64 *)(textureFrameRecord + 0x64);
            break;
        }
        case 5:
            break;
        }
        componentFlags = (EfxMeshComponentFlagsView *)((u8 *)elementResource + 0x1e2);
        drawParameters.a_174[packedComponentIndex] = componentFlags[sourceComponentIndex].h8;
        drawParameters.a_160[packedComponentIndex] = componentFlags[sourceComponentIndex].h4;
        drawParameters.componentVertexColorModes[packedComponentIndex] = elementResource->components[sourceComponentIndex].vertexColorMode;
        drawParameters.a_150[packedComponentIndex] = elementResource->components[sourceComponentIndex].f94;
        drawParameters.componentDrawControlCodes[packedComponentIndex] = componentFlags[sourceComponentIndex].drawControlCode;
        drawParameters.useConstantComponentColors[packedComponentIndex] = componentFlags[sourceComponentIndex].useConstantComponentColor;
        packedComponentColor = Curve_EvaluateColorChannels(elementResource->components[sourceComponentIndex].colorChannels, F(s32, 0x28));
        drawParameters.componentColorModulations[packedComponentIndex] = packedComponentColor;
        dead = packedComponentColor;
        drawParameters.componentTextureCoordinateParameters[packedComponentIndex].a = Curve_EvaluateChannel(elementResource->components[sourceComponentIndex].textureUParameterChannel, F(s32, 0x28));
        drawParameters.componentTextureCoordinateParameters[packedComponentIndex].b = Curve_EvaluateChannel(elementResource->components[sourceComponentIndex].f10, F(s32, 0x28));
        drawParameters.componentTextureCoordinateParameters[packedComponentIndex].a = drawParameters.componentTextureCoordinateParameters[packedComponentIndex].a + ((EfxMeshElementTextureOffsetView *)element)->componentTextureParameterOffsets[sourceComponentIndex].a;
        drawParameters.componentTextureCoordinateParameters[packedComponentIndex].b = drawParameters.componentTextureCoordinateParameters[packedComponentIndex].b + ((EfxMeshElementTextureOffsetView *)element)->componentTextureParameterOffsets[sourceComponentIndex].b;
        drawParameters.a_198[packedComponentIndex] = Curve_EvaluateChannel(elementResource->components[sourceComponentIndex].f78, F(s32, 0x28));
        drawParameters.componentCount++;
        packedComponentIndex++;
    }
next:
    sourceComponentIndex++;
cond:
    if (sourceComponentIndex < 4) goto body;
    if (drawParameters.componentCount == 0) return;
    if (elementResource->useSelectedMeshForComponents != 0) goto flagged;
    F(s32, 0x250) = 0;
    n = Curve_EvaluateChannel(elementResource->f130, F(s32, 0x28));
    drawParameters.meshInterpolationWeightFx12 = n;
    if (n <= 0) goto nonpositive;
    F(s32, 0x250) = n;
    if (n >= 0x20) {
        F(s32, 0x250) = 0;
        drawParameters.meshInterpolationWeightFx12 = 0;
        goto finish;
    }
    if (elementResource->meshResources[n] == 0) goto noslot;
    if (((EfxAdjacentMeshSlotView *)elementResource)->adjacentMeshResources[n] == 0) goto finish;
    if (elementResource->meshResources[n]->vertexCount <= ((EfxAdjacentMeshSlotView *)elementResource)->adjacentMeshResources[n]->vertexCount) {
        drawParameters.interpolateMeshAttributes = elementResource->b4b1[n];
        drawParameters.interpolationMeshAddress = (s32)((EfxAdjacentMeshSlotView *)elementResource)->adjacentMeshResources[F(s32, 0x250)];
    }
    drawParameters.meshInterpolationWeightFx12 = drawParameters.meshInterpolationWeightFx12 - F(s32, 0x250);
    goto finish;
noslot:
    F(s32, 0x250) = 0;
    goto finish;
nonpositive:
    F(s32, 0x250) = 0;
    drawParameters.meshInterpolationWeightFx12 = 0;
    goto finish;
flagged:
    drawParameters.meshInterpolationWeightFx12 = 0;
finish:
    n = Curve_EvaluateLinearIntegerChannel(elementResource->drawControlCurve, F(s32, 0x28));
    {
    s64 drawControlValue64 = n;
    u32 drawControlCode = elementResource->drawControlCode;
    drawControlStorage = &gEfxDrawControlCode;
    ((volatile EfxMeshDrawControlPrefix *)drawControlStorage)->drawControlCode = drawControlCode;
    ((volatile EfxMeshDrawControlPrefix *)drawControlStorage)->drawControlValue64 = drawControlValue64;
    }
    Efx_DrawTexturedMeshResource(elementResource->meshResources[F(s32, 0x250)], &drawParameters, elementResource);
}
