#pragma opt_dead_code off
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#include "types.h"
typedef struct { s32 a, b; } P2;
#include "efx_element.h"
/* EfxElementComponentResource seen from its 0x92 flags at the 0xd8 stride: the first
 * swapTextureCoordinatePairs read indexes a base at components[0] + 0x92 (resource
 * + 0x1e2), which components[i].swapTextureCoordinatePairs does not produce. */
typedef struct { u16 drawControlCode : 3; u16 swapTextureCoordinatePairs : 1; u8 pad[0xd8 - 2]; } EfxMeshComponentFlagsView;
typedef struct { u32 drawControlCode; u32 f4; s64 drawControlValue64; } EfxMeshDrawControlPrefix;
typedef struct { u8 pad[0x14]; u16 vertexCount; u8 pad2[0x1c - 0x16]; u16 referencedResourceCount; u8 pad3[0x184 - 0x1e]; s32 *referencedResourceNodes; } EfxMeshResourceReferenceView;
typedef struct {
    EfxElementMatrix transformMatrix;
    s32 elementColorModulationRgba;
    s32 interpolationMeshAddress;
    P2 componentTextureCoordinateParameters[4];
    EfxComponentTextureDescriptor componentTextureDescriptors[4];
    u8 pad98[0xf8 - 0x98];
    u8 componentDrawTypes[4];
    u8 componentDrawControlCodes[4];
    s32 componentColorModulations[4];
    EfxComponentUvMappingSlot componentUvMappings[4];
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
extern void EfxElement_InitColorModulation(EfxElement *element, void *x, u8 *rgbaModulationOut);
extern void Color_MultiplyRgbaBytes(void *rgbaOut, void *leftRgba, void *rightRgba);
extern s32 Curve_EvaluateColorChannels(void *colorChannels, s32 playbackPosition);
extern s32 Curve_EvaluateChannel(void *channel, s32 playbackPosition);
extern s32 Curve_EvaluateLinearIntegerChannel(void *channel, s32 playbackPosition);
extern s32 Efx_DrawTexturedMeshResource(EfxMeshResourceReferenceView *meshResource, EfxMeshDrawParametersView *drawParameters, EfxMeshElementResource *elementResource);
extern EfxMeshDrawControlPrefix gEfxDrawControlCode;

void EfxElement_DrawMeshComponents(EfxMeshElement *element)
{
    EfxMeshDrawParametersView drawParameters;
    u8 elementModulationColor[4];
    EfxMeshElementResource *elementResource;
    EfxMeshComponentFlagsView *componentFlags;
    s32 sourceComponentIndex, packedComponentIndex, n;
    volatile s32 dead;
    s32 packedComponentColor;
    EfxMeshDrawControlPrefix *drawControlStorage;
    if (element->base.kind == 0) return;
    elementResource = (EfxMeshElementResource *)element->base.elementResource;
    if (elementResource->base.transformMode == 3 && element->base.wholeEvaluationAccumulator == 0) return;
    if (elementResource->meshResources[0] == 0) return;
    EfxElement_InitColorModulation(&element->base, &element->drawPosition, elementModulationColor);
    Color_MultiplyRgbaBytes(&drawParameters.elementColorModulationRgba, &element->color, elementModulationColor);
    drawParameters.transformMatrix = element->drawMatrix;
    drawParameters.meshTransformMode = elementResource->base.transformMode;
    drawParameters.b1_3 = elementResource->unk_4d0_0 | elementResource->unk_4d0_5;
    drawParameters.skipVertexColorInterpolation = elementResource->skipVertexColorInterpolation;
    drawParameters.skipTextureCoordinateInterpolation = elementResource->skipTextureCoordinateInterpolation;
    drawParameters.skipDirectionInterpolation = elementResource->skipDirectionInterpolation;
    drawParameters.useComponentTextureCoordinateScaling = elementResource->useComponentTextureCoordinateScaling;
    drawParameters.useInterpolationWeightUvScaling = elementResource->useInterpolationWeightUvScaling;
    drawParameters.interpolateMeshAttributes = 0;
    sourceComponentIndex = 0;
    drawParameters.interpolationMeshAddress = 0;
    drawParameters.drawSortDepthBias = element->drawSortDepthBias;
    drawParameters.advancePolygonIdPerComponent = elementResource->advancePolygonIdPerComponent;
    drawParameters.useFixedMeshTranslationZ = elementResource->fixedMeshTranslationZ;
    packedComponentIndex = 0;
    drawParameters.componentCount = 0;
    goto cond;
body:
    {
        if (elementResource->components[sourceComponentIndex].kind == 0) goto next;
        componentFlags = (EfxMeshComponentFlagsView *)((u8 *)elementResource + ((u32)((EfxMeshElementResource *)0)->components + 0x92));
        drawParameters.componentDrawTypes[packedComponentIndex] = elementResource->components[sourceComponentIndex].kind;
        drawParameters.textureCoordinateTransformModes[packedComponentIndex] = componentFlags[sourceComponentIndex].swapTextureCoordinatePairs;
        drawParameters.a_170[packedComponentIndex] = elementResource->components[sourceComponentIndex].unk_8f;
        switch (elementResource->components[sourceComponentIndex].kind) {
        case 0: goto next;
        case 1: {
            EfxMeshResourceReferenceView *selectedComponentMesh;
            u16 k;
            k = elementResource->randomMesh;
            if (k != 0) selectedComponentMesh = (EfxMeshResourceReferenceView *)elementResource->meshResources[element->meshResourceIndex];
            else selectedComponentMesh = (EfxMeshResourceReferenceView *)elementResource->components[sourceComponentIndex].meshResource;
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
            if (EfxElementResource_GetComponentTextureData(&elementResource->components[sourceComponentIndex], &drawParameters.componentTextureDescriptors[packedComponentIndex], 0, element->base.evaluationIndex) == 0) goto next;
            break;
        case 3: {
            u8 *textureFrameRecord = EfxElementResource_GetComponentTextureData(&elementResource->components[sourceComponentIndex], &drawParameters.componentTextureDescriptors[packedComponentIndex], &drawParameters.componentUvMappings[packedComponentIndex].mapping, element->base.evaluationIndex);
            if (textureFrameRecord == 0) goto next;
            drawParameters.textureCoordinateTransformModes[packedComponentIndex] |= 2;
            *(s64 *)&drawParameters.componentDrawControlWordPairs[packedComponentIndex] = *(s64 *)(textureFrameRecord + 0x64);
            break;
        }
        case 5:
            break;
        }
        drawParameters.a_174[packedComponentIndex] = elementResource->components[sourceComponentIndex].unk_92_8;
        drawParameters.a_160[packedComponentIndex] = elementResource->components[sourceComponentIndex].unk_92_4;
        drawParameters.componentVertexColorModes[packedComponentIndex] = elementResource->components[sourceComponentIndex].vertexColorMode;
        drawParameters.a_150[packedComponentIndex] = elementResource->components[sourceComponentIndex].unk_94;
        drawParameters.componentDrawControlCodes[packedComponentIndex] = elementResource->components[sourceComponentIndex].drawControlCode;
        drawParameters.useConstantComponentColors[packedComponentIndex] = elementResource->components[sourceComponentIndex].constantColor;
        packedComponentColor = Curve_EvaluateColorChannels(&elementResource->components[sourceComponentIndex].color, element->base.evaluationIndex);
        drawParameters.componentColorModulations[packedComponentIndex] = packedComponentColor;
        dead = packedComponentColor;
        drawParameters.componentTextureCoordinateParameters[packedComponentIndex].a = Curve_EvaluateChannel(&elementResource->components[sourceComponentIndex].textureCoordinates.components[0], element->base.evaluationIndex);
        drawParameters.componentTextureCoordinateParameters[packedComponentIndex].b = Curve_EvaluateChannel(&elementResource->components[sourceComponentIndex].textureCoordinates.components[1], element->base.evaluationIndex);
        drawParameters.componentTextureCoordinateParameters[packedComponentIndex].a = drawParameters.componentTextureCoordinateParameters[packedComponentIndex].a + element->componentTextureOffsets[sourceComponentIndex].u;
        drawParameters.componentTextureCoordinateParameters[packedComponentIndex].b = drawParameters.componentTextureCoordinateParameters[packedComponentIndex].b + element->componentTextureOffsets[sourceComponentIndex].v;
        drawParameters.a_198[packedComponentIndex] = Curve_EvaluateChannel(&elementResource->components[sourceComponentIndex].value, element->base.evaluationIndex);
        drawParameters.componentCount++;
        packedComponentIndex++;
    }
next:
    sourceComponentIndex++;
cond:
    if (sourceComponentIndex < 4) goto body;
    if (drawParameters.componentCount == 0) return;
    if (elementResource->randomMesh != 0) goto flagged;
    element->meshResourceIndex = 0;
    n = Curve_EvaluateChannel(&elementResource->meshSelector, element->base.evaluationIndex);
    drawParameters.meshInterpolationWeightFx12 = n;
    if (n <= 0) goto nonpositive;
    element->meshResourceIndex = n;
    if (n >= 0x20) {
        element->meshResourceIndex = 0;
        drawParameters.meshInterpolationWeightFx12 = 0;
        goto finish;
    }
    if (elementResource->meshResources[n] == 0) goto noslot;
    if ((elementResource->meshResources + 1)[n] == 0) goto finish;
    if (((EfxMeshResourceReferenceView *)elementResource->meshResources[n])->vertexCount <= ((EfxMeshResourceReferenceView *)(elementResource->meshResources + 1)[n])->vertexCount) {
        drawParameters.interpolateMeshAttributes = (elementResource->meshNumbers + 1)[n];
        drawParameters.interpolationMeshAddress = (s32)(elementResource->meshResources + 1)[element->meshResourceIndex];
    }
    drawParameters.meshInterpolationWeightFx12 = drawParameters.meshInterpolationWeightFx12 - element->meshResourceIndex;
    goto finish;
noslot:
    element->meshResourceIndex = 0;
    goto finish;
nonpositive:
    element->meshResourceIndex = 0;
    drawParameters.meshInterpolationWeightFx12 = 0;
    goto finish;
flagged:
    drawParameters.meshInterpolationWeightFx12 = 0;
finish:
    n = Curve_EvaluateLinearIntegerChannel(&elementResource->base.drawControlValue, element->base.evaluationIndex);
    {
    s64 drawControlValue64 = n;
    u32 drawControlCode = elementResource->base.drawControlCode;
    drawControlStorage = &gEfxDrawControlCode;
    ((volatile EfxMeshDrawControlPrefix *)drawControlStorage)->drawControlCode = drawControlCode;
    ((volatile EfxMeshDrawControlPrefix *)drawControlStorage)->drawControlValue64 = drawControlValue64;
    }
    Efx_DrawTexturedMeshResource((EfxMeshResourceReferenceView *)elementResource->meshResources[element->meshResourceIndex], &drawParameters, elementResource);
}
