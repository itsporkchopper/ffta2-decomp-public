#pragma opt_dead_code off
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#include "types.h"
typedef struct { u32 w[4]; } V16;
typedef struct { u32 w[16]; } M64;
typedef struct { s32 a, b; } P2;
typedef struct { u8 pad[0x254]; P2 componentTextureParameterOffsets[4]; } OView;
typedef struct { s32 a, b, c; } P3;
typedef struct { u32 f0; u32 f4; s64 f8; } GG;
typedef struct { u8 pad[0x14]; u16 h14; u8 pad2[0x1c - 0x16]; u16 h1c; u8 pad3[0x184 - 0x1e]; s32 *f184; } S;
typedef struct {
    u8 f0[0x10];
    u8 f10[0x24];
    u8 colorChannels[0x44];
    u8 f78[0x10];
    u8 type;
    u8 pad89[6];
    u8 f8f;
    u8 pad90;
    s8 f91;
    u16 h0 : 3; u16 h3 : 1; u16 h4 : 2; u16 h6 : 1; u16 h7 : 1; u16 h8 : 1;
    s32 f94;
    S *f98;
    u8 pad9c[0xd8 - 0x9c];
} E;
typedef struct {
    u8 pad0[0x30]; u8 f30[0x10];
    u8 pad40[0x49 - 0x40]; u8 p49 : 5; u8 f49 : 3;
    u8 f4a_a : 2; u8 f4a_m : 3; u8 pad4a : 3;
    u8 pad4b[0x50 - 0x4b];
    u8 f50[0xe0];
    u8 f130[0x20];
    E components[4];
    u8 pad4b0[1];
    u8 b4b1[0x1f];
    u8 f4d0_0 : 1; u8 skipVertexColorInterpolation : 1; u8 skipTextureCoordinateInterpolation : 1; u8 skipDirectionInterpolation : 1; u8 f4d0_4 : 1; u8 f4d0_5 : 1; u8 f4d0_6 : 1; u8 f4d0_7 : 1;
    u8 pad4d1[2];
    u8 f4d3_0 : 1; u8 f4d3_1 : 1; u8 pad4d3 : 6;
    u8 pad4d4[0x4e0 - 0x4d4];
    S *slot[0x20];
} Q;
typedef struct { u8 pad[0x4e4]; S *slot[0x20]; } QNext;
typedef struct { u16 h0:3; u16 swapTextureCoordinatePairs:1; u16 h4:2; u16 h6:1; u16 useConstantComponentColor:1; u16 h8:1; u8 pad[0xd8-2]; } H;
typedef struct { u8 pad[0x1e2]; H h[4]; } QH;
typedef struct {
    M64 transformMatrix;
    s32 elementColorModulationRgba;
    s32 interpolationMeshAddress;
    P2 componentTextureCoordinateParameters[4];
    P3 componentTextureDescriptors[4];
    u8 pad98[0xf8 - 0x98];
    u8 componentDrawTypes[4];
    u8 a_fc[4];
    s32 componentColorModulations[4];
    V16 a_110[4];
    s32 a_150[4];
    u8 a_160[4];
    u8 a_164[4];
    u8 useConstantComponentColors[4];
    u8 textureCoordinateTransformModes[4];
    u8 a_170[4];
    u8 a_174[4];
    P2 a_178[4];
    s32 a_198[4];
    s32 interpolateMeshAttributes;
    s32 f1ac;
    u8 componentCount;
    u8 b1_m : 3; u8 b1_3 : 1; u8 skipVertexColorInterpolation : 1; u8 skipTextureCoordinateInterpolation : 1; u8 skipDirectionInterpolation : 1; u8 useComponentTextureCoordinateScaling : 1;
    u8 b2_0 : 1;
    u8 pad1b3;
    s32 f1b4;
    u8 b3_0 : 1; u8 b3_1 : 1;
} T;
extern void EfxElement_InitColorModulation(void *o, void *x, u8 *out);
extern void Color_MultiplyRgbaBytes(void *a, void *b, void *c);
extern s32 Curve_EvaluateColorChannels(void *p, s32 n);
extern s32 Curve_EvaluateChannel(void *p, s32 n);
extern s32 Curve_EvaluateLinearIntegerChannel(void *p, s32 n);
extern u8 *EfxElementResource_GetComponentTextureData(void *a, void *b, void *c, s32 d);
extern s32 Efx_DrawTexturedMeshResource(S *s, T *t, Q *q);
extern GG data_02128b8c;

#define F(T, off) (*(T *)((u8 *)element + (off)))


void EfxElement_DrawMeshComponents(u8 *element)
{
    T drawParameters;
    u8 elementModulationColor[4];
    Q *elementResource;
    H *componentFlags;
    s32 sourceComponentIndex, packedComponentIndex, n;
    volatile s32 dead;
    s32 packedComponentColor;
    GG *g;
    if (element[0] == 0) return;
    elementResource = F(Q *, 0x10);
    if (elementResource->f4a_m == 3 && F(s32, 0x24) == 0) return;
    if (elementResource->slot[0] == 0) return;
    EfxElement_InitColorModulation(element, element + 0x1f8, elementModulationColor);
    Color_MultiplyRgbaBytes(&drawParameters.elementColorModulationRgba, element + 0x208, elementModulationColor);
    drawParameters.transformMatrix = F(M64, 0x20c);
    drawParameters.b1_m = elementResource->f4a_m;
    drawParameters.b1_3 = elementResource->f4d0_0 | elementResource->f4d0_5;
    drawParameters.skipVertexColorInterpolation = elementResource->skipVertexColorInterpolation;
    drawParameters.skipTextureCoordinateInterpolation = elementResource->skipTextureCoordinateInterpolation;
    drawParameters.skipDirectionInterpolation = elementResource->skipDirectionInterpolation;
    drawParameters.useComponentTextureCoordinateScaling = elementResource->f4d0_6;
    drawParameters.b2_0 = elementResource->f4d0_7;
    drawParameters.interpolateMeshAttributes = 0;
    sourceComponentIndex = 0;
    drawParameters.interpolationMeshAddress = 0;
    drawParameters.f1b4 = F(s32, 0x24c);
    drawParameters.b3_0 = elementResource->f4d3_0;
    drawParameters.b3_1 = elementResource->f4d3_1;
    packedComponentIndex = 0;
    drawParameters.componentCount = 0;
    goto cond;
body:
    {
        if (elementResource->components[sourceComponentIndex].type == 0) goto next;
        componentFlags = (H *)((u8 *)elementResource + 0x1e2);
        drawParameters.componentDrawTypes[packedComponentIndex] = elementResource->components[sourceComponentIndex].type;
        drawParameters.textureCoordinateTransformModes[packedComponentIndex] = componentFlags[sourceComponentIndex].swapTextureCoordinatePairs;
        drawParameters.a_170[packedComponentIndex] = elementResource->components[sourceComponentIndex].f8f;
        switch (elementResource->components[sourceComponentIndex].type) {
        case 0: goto next;
        case 1: {
            S *selectedComponentMesh;
            u16 k;
            k = elementResource->f4d0_4;
            if (k != 0) selectedComponentMesh = elementResource->slot[F(s32, 0x250)];
            else selectedComponentMesh = elementResource->components[sourceComponentIndex].f98;
            if (selectedComponentMesh == 0) goto next;
            k = selectedComponentMesh->h1c;
            if (k == 0) goto next;
            if (k == 1) {
                if (*selectedComponentMesh->f184 == 0) goto next;
                drawParameters.componentDrawTypes[packedComponentIndex] = 2;
            } else {
                s32 x;
                for (x = 0; x < k; x++) {
                }
            }
            break;
        }
        case 2:
        case 4:
            if (EfxElementResource_GetComponentTextureData(elementResource->components[sourceComponentIndex].f0, &drawParameters.componentTextureDescriptors[packedComponentIndex], 0, F(s32, 0x28)) == 0) goto next;
            break;
        case 3: {
            u8 *textureFrameRecord = EfxElementResource_GetComponentTextureData(elementResource->components[sourceComponentIndex].f0, &drawParameters.componentTextureDescriptors[packedComponentIndex], &drawParameters.a_110[packedComponentIndex], F(s32, 0x28));
            if (textureFrameRecord == 0) goto next;
            drawParameters.textureCoordinateTransformModes[packedComponentIndex] |= 2;
            *(s64 *)&drawParameters.a_178[packedComponentIndex] = *(s64 *)(textureFrameRecord + 0x64);
            break;
        }
        case 5:
            break;
        }
        componentFlags = (H *)((u8 *)elementResource + 0x1e2);
        drawParameters.a_174[packedComponentIndex] = componentFlags[sourceComponentIndex].h8;
        drawParameters.a_160[packedComponentIndex] = componentFlags[sourceComponentIndex].h4;
        drawParameters.a_164[packedComponentIndex] = elementResource->components[sourceComponentIndex].f91;
        drawParameters.a_150[packedComponentIndex] = elementResource->components[sourceComponentIndex].f94;
        drawParameters.a_fc[packedComponentIndex] = componentFlags[sourceComponentIndex].h0;
        drawParameters.useConstantComponentColors[packedComponentIndex] = componentFlags[sourceComponentIndex].useConstantComponentColor;
        packedComponentColor = Curve_EvaluateColorChannels(elementResource->components[sourceComponentIndex].colorChannels, F(s32, 0x28));
        drawParameters.componentColorModulations[packedComponentIndex] = packedComponentColor;
        dead = packedComponentColor;
        drawParameters.componentTextureCoordinateParameters[packedComponentIndex].a = Curve_EvaluateChannel(elementResource->components[sourceComponentIndex].f0, F(s32, 0x28));
        drawParameters.componentTextureCoordinateParameters[packedComponentIndex].b = Curve_EvaluateChannel(elementResource->components[sourceComponentIndex].f10, F(s32, 0x28));
        drawParameters.componentTextureCoordinateParameters[packedComponentIndex].a = drawParameters.componentTextureCoordinateParameters[packedComponentIndex].a + ((OView *)element)->componentTextureParameterOffsets[sourceComponentIndex].a;
        drawParameters.componentTextureCoordinateParameters[packedComponentIndex].b = drawParameters.componentTextureCoordinateParameters[packedComponentIndex].b + ((OView *)element)->componentTextureParameterOffsets[sourceComponentIndex].b;
        drawParameters.a_198[packedComponentIndex] = Curve_EvaluateChannel(elementResource->components[sourceComponentIndex].f78, F(s32, 0x28));
        drawParameters.componentCount++;
        packedComponentIndex++;
    }
next:
    sourceComponentIndex++;
cond:
    if (sourceComponentIndex < 4) goto body;
    if (drawParameters.componentCount == 0) return;
    if (elementResource->f4d0_4 != 0) goto flagged;
    F(s32, 0x250) = 0;
    n = Curve_EvaluateChannel(elementResource->f130, F(s32, 0x28));
    drawParameters.f1ac = n;
    if (n <= 0) goto nonpositive;
    F(s32, 0x250) = n;
    if (n >= 0x20) {
        F(s32, 0x250) = 0;
        drawParameters.f1ac = 0;
        goto finish;
    }
    if (elementResource->slot[n] == 0) goto noslot;
    if (((QNext *)elementResource)->slot[n] == 0) goto finish;
    if (elementResource->slot[n]->h14 <= ((QNext *)elementResource)->slot[n]->h14) {
        drawParameters.interpolateMeshAttributes = elementResource->b4b1[n];
        drawParameters.interpolationMeshAddress = (s32)((QNext *)elementResource)->slot[F(s32, 0x250)];
    }
    drawParameters.f1ac = drawParameters.f1ac - F(s32, 0x250);
    goto finish;
noslot:
    F(s32, 0x250) = 0;
    goto finish;
nonpositive:
    F(s32, 0x250) = 0;
    drawParameters.f1ac = 0;
    goto finish;
flagged:
    drawParameters.f1ac = 0;
finish:
    n = Curve_EvaluateLinearIntegerChannel(elementResource->f30, F(s32, 0x28));
    {
    s64 drawControlValue64 = n;
    u32 drawControlCode = elementResource->f49;
    g = &data_02128b8c;
    ((volatile GG *)g)->f0 = drawControlCode;
    ((volatile GG *)g)->f8 = drawControlValue64;
    }
    Efx_DrawTexturedMeshResource(elementResource->slot[F(s32, 0x250)], &drawParameters, elementResource);
}
