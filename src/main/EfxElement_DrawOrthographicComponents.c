#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_propagation off

typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x, y, z, w; } V16;
typedef struct { s32 m[9]; } M33;
typedef union { u32 w; u8 b[4]; } W4;
typedef struct { s16 x0, y0, x1, y1; } EfxOrthographicExclusionRect;
typedef struct {
    u32 polygonMode;
    u8 b4[4];
    u32 w8;
    u32 textureFormat, w10, textureWidthCode, textureHeightCode, w1c, w20, w24, textureBaseByteOffset, paletteFormat, paletteBaseByteOffset;
} EfxOrthographicMaterialView;
typedef struct {
    s32 textureByteOffset, paletteByteOffset;
    u8 b[4];
} EfxOrthographicTextureDescriptorView;
typedef struct {
    V3 rotatedTextureCoordinateVectors[4];
    V3 textureCoordinateWorkVectors[4];
    M33 componentRotationMatrix;
    M33 inverseTextureRotationMatrix;
    M33 textureRotationMatrix;
    V3 quadTextureCoordinateTriples[4];
    V3 quadTranslation;
    M33 quadTransformMatrix;
    EfxOrthographicMaterialView material;
    u8 t19c[0x10];
    EfxOrthographicTextureDescriptorView textureDescriptor;
    V16 curveVectorValues;
} EfxOrthographicDrawWorkspace;
typedef struct {
    u8 pad[0x228];
    u32 lo : 5;
    u32 b5 : 1;
    u32 b6 : 1;
} G;

extern G *gEfxCurrentInstance;
extern s16 gFxSinCosFirstQuadrantView[8192];

extern W4 Curve_EvaluateColorChannels(void *, s32);
extern void Color_MultiplyRgbaBytes(void *, void *, void *);
extern void EfxElement_InitColorModulation(void *, void *, void *);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Map_HasActiveRectangleCutouts(void);
extern s32 EfxMapController_GetRectangleCutoutBuffer(void);
extern EfxOrthographicExclusionRect *ObjBounds_GetRectangles(void *);
extern EfxOrthographicExclusionRect *ObjBounds_GetCenteredRectangleBuffer(void);
extern u8 *EfxElementResource_GetComponentTextureData(void *, void *, void *, s32);
extern void Curve_EvaluateVector(V16 *, void *, s32);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 FX_Div(s32, s32);
extern s32 Curve_EvaluateChannel(void *, s32);
extern void MTX_RotZ33_(void *, s32, s32);
extern void MTX_Scale33_(void *, s32, s32, s32);
extern void MTX_ScaleApply33(void *, void *, s32, s32, s32);
extern void MTX_Concat33(void *, void *, void *);
extern s32 MTX_Inverse33(void *, void *);
extern void VEC_Subtract(void *, void *, void *);
extern void VEC_Add(void *, void *, void *);
extern void MTX_MultVec33(void *, void *, void *);
extern void Graphics_QueueOrthographicTexturedQuad(void *, void *, void *, s32, s32, u32, void *, u32);
extern void Graphics_QueueOrthographicTexturedQuadWithRectExclusions(void *, void *, void *, s32, s32, u32, void *, u32, void *, u32);

static inline s16 SinIdx(s32 i) { return gFxSinCosFirstQuadrantView[i * 2]; }
static inline s16 CosIdx(s32 i) { return gFxSinCosFirstQuadrantView[i * 2 + 1]; }
static inline s32 AngIdx(u16 a) { return a >> 4; }
#define fxm(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))

void EfxElement_DrawOrthographicComponents(u8 *self0)
{
    EfxOrthographicDrawWorkspace l;
    W4 baseColorModulation;
    W4 workingColorChannels;
    u8 exclusionRectCount;
    u32 vertexColorRgb555;
    u32 projectionLayerIndex;
    s32 useRectangleExclusions;
    s32 componentRecordByteOffset;
    u8 *self = self0;
    EfxOrthographicExclusionRect *p;
    u8 *componentResourceData;
    s32 j;
    EfxOrthographicExclusionRect *q;
    s32 componentVectorCurveByteOffset;
    s32 componentIndex;
    u8 *r;
    s32 ang;
    s32 angleTableIndex;
    s32 curveTime;
    W4 *color;
    s32 vx;
    s32 vy;
    s32 cs;
    s32 sn;
    s32 pp;

    if (self[0] == 0) return;
    componentResourceData = *(u8 **)(self + 0x10);
    curveTime = *(s32 *)(self + 0x28);
    projectionLayerIndex = componentResourceData[0x3ac];
    baseColorModulation = Curve_EvaluateColorChannels(componentResourceData + 0x50, curveTime);
    color = &baseColorModulation;
    if (*(u32 *)(self + 0x1d0) != 0x10101010) {
        Color_MultiplyRgbaBytes(color, color, self + 0x1d0);
    }
    if (baseColorModulation.b[3] == 0) return;
    EfxElement_InitColorModulation(self, self + 0x50, &workingColorChannels);
    if (workingColorChannels.w != 0x10101010) {
        Color_MultiplyRgbaBytes(&baseColorModulation, &baseColorModulation, &workingColorChannels);
    }
    if (baseColorModulation.b[3] == 0) return;
    MI_CpuFill8(&l.material, 0, 0x34);
    MI_CpuFill8(l.quadTextureCoordinateTriples, 0, 0x30);
    if (Map_HasActiveRectangleCutouts() != 0 && EfxMapController_GetRectangleCutoutBuffer() != 0) {
        useRectangleExclusions = 1;
    } else {
        useRectangleExclusions = 0;
    }
    componentIndex = 0;
    goto cond;
body:
    if (useRectangleExclusions != 0) {
        if (projectionLayerIndex - 2 <= 1) {
            useRectangleExclusions = 0;
        } else {
            p = ObjBounds_GetRectangles(&exclusionRectCount);
            q = ObjBounds_GetCenteredRectangleBuffer();
            j = 0;
            goto c1;
        b1:
            {
                s32 a = p[j].x0;
                EfxOrthographicExclusionRect *to = &q[j];
                EfxOrthographicExclusionRect *from = &p[j];
                q[j].x0 = a - 0x80;
                to->y0 = from->y0 - 0x60;
                to->x1 = from->x1 - 0x80;
                to->y1 = from->y1 - 0x60;
            }
            j++;
        c1:
            if (j < exclusionRectCount) goto b1;
            if (exclusionRectCount == 0) useRectangleExclusions = 0;
        }
    }
    componentRecordByteOffset = componentIndex * 0xd8;
    switch ((componentResourceData + componentRecordByteOffset)[0x274]) {
    case 0:
        goto next;
    case 5:
        l.material.polygonMode = 0;
        l.material.textureFormat = 0;
        break;
    case 1:
        return;
    case 2: {
        u32 fmt;
        r = EfxElementResource_GetComponentTextureData(componentResourceData + 0x1ec + componentRecordByteOffset, &l.textureDescriptor, 0, *(s32 *)(self + 0x28));
        if (r == 0) goto next;
        l.material.polygonMode = 0;
        fmt = l.textureDescriptor.b[0];
        l.material.textureFormat = fmt;
        l.material.w10 = 0;
        l.material.textureWidthCode = l.textureDescriptor.b[1] - 3;
        l.material.textureHeightCode = l.textureDescriptor.b[2] - 3;
        {
            s32 sel = *(s32 *)((s32)componentResourceData + 0x2a0 + componentRecordByteOffset);
            if (sel == 0) l.material.w1c = 3;
            else if (sel == 1) l.material.w1c = 2;
            else if (sel == 4) l.material.w1c = 1;
            else if (sel == 5) l.material.w1c = 0;
        }
        {
            u32 a;
            u32 b;
            l.material.w20 = 0;
            l.material.w24 = 0;
            l.material.textureBaseByteOffset = l.textureDescriptor.textureByteOffset;
            l.material.paletteFormat = fmt;
            l.material.paletteBaseByteOffset = l.textureDescriptor.paletteByteOffset;
            a = l.textureDescriptor.b[2] + 12;
            a = 1 << a;
            b = l.textureDescriptor.b[1] + 12;
            b = 1 << b;
            l.quadTextureCoordinateTriples[0].x = 0;
            l.quadTextureCoordinateTriples[0].y = 0;
            l.quadTextureCoordinateTriples[1].x = 0;
            l.quadTextureCoordinateTriples[1].y = a;
            l.quadTextureCoordinateTriples[2].x = b;
            l.quadTextureCoordinateTriples[2].y = a;
            l.quadTextureCoordinateTriples[3].x = b;
            l.quadTextureCoordinateTriples[3].y = 0;
        }
        break;
    }
    case 3: {
        u32 fmt;
        r = EfxElementResource_GetComponentTextureData(componentResourceData + 0x1ec + componentRecordByteOffset, &l.textureDescriptor, l.t19c + 0, *(s32 *)(self + 0x28));
        if (r == 0) goto next;
        l.material.polygonMode = 0;
        fmt = l.textureDescriptor.b[0];
        l.material.textureFormat = fmt;
        l.material.w10 = 0;
        l.material.textureWidthCode = l.textureDescriptor.b[1] - 3;
        l.material.textureHeightCode = l.textureDescriptor.b[2] - 3;
        {
            s32 sel = *(s32 *)((s32)componentResourceData + 0x2a0 + componentRecordByteOffset);
            if (sel == 0) l.material.w1c = 3;
            else if (sel == 1) l.material.w1c = 2;
            else if (sel == 4) l.material.w1c = 1;
            else if (sel == 5) l.material.w1c = 0;
        }
        {
            s32 a;
            s32 b;
            l.material.w20 = 0;
            l.material.w24 = 0;
            l.material.textureBaseByteOffset = l.textureDescriptor.textureByteOffset;
            l.material.paletteFormat = fmt;
            l.material.paletteBaseByteOffset = l.textureDescriptor.paletteByteOffset;
            a = l.textureDescriptor.b[1] + 12;
            a = 1 << a;
            l.quadTextureCoordinateTriples[0].x = fxm(*(s32 *)(r + 0x40), a);
            b = l.textureDescriptor.b[2] + 12;
            b = 1 << b;
            l.quadTextureCoordinateTriples[0].y = fxm(*(s32 *)(r + 0x44), b);
            l.quadTextureCoordinateTriples[1].x = fxm(*(s32 *)(r + 0x48), a);
            l.quadTextureCoordinateTriples[1].y = fxm(*(s32 *)(r + 0x4c), b);
            l.quadTextureCoordinateTriples[2].x = fxm(*(s32 *)(r + 0x50), a);
            l.quadTextureCoordinateTriples[2].y = fxm(*(s32 *)(r + 0x54), b);
            l.quadTextureCoordinateTriples[3].x = fxm(*(s32 *)(r + 0x58), a);
            l.quadTextureCoordinateTriples[3].y = fxm(*(s32 *)(r + 0x5c), b);
        }
        break;
    }
    case 4:
        break;
    }
    componentVectorCurveByteOffset = componentIndex * 0x34;
    Curve_EvaluateVector(&l.curveVectorValues, componentResourceData + 0x94 + componentVectorCurveByteOffset, *(s32 *)(self + 0x28));
    if (DualScreen3D_IsEnabled() != 0) {
        l.quadTranslation.x = l.curveVectorValues.x >> 8;
        l.quadTranslation.y = l.curveVectorValues.y >> 8;
    } else {
        l.quadTranslation.x = FX_Div(l.curveVectorValues.x, 0xa000);
        l.quadTranslation.y = FX_Div(l.curveVectorValues.y, 0xa000);
    }
    l.quadTranslation.z = l.curveVectorValues.z;
    if (useRectangleExclusions != 0) {
        j = 0;
        goto c2;
    b2:
        {
            EfxOrthographicExclusionRect *to = &q[j];
            q[j].x0 = q[j].x0 - (l.quadTranslation.x >> 4);
            to->y0 = to->y0 + (l.quadTranslation.y >> 4);
            to->x1 = to->x1 - (l.quadTranslation.x >> 4);
            to->y1 = to->y1 + (l.quadTranslation.y >> 4);
        }
        j++;
    c2:
        if (j < exclusionRectCount) goto b2;
    }
    if (useRectangleExclusions != 0) goto flagset;
    if (gEfxCurrentInstance != 0 && (gEfxCurrentInstance->b5 == 1 || gEfxCurrentInstance->b6 == 1)) {
        ang = Curve_EvaluateChannel(componentResourceData + 0xfc + componentIndex * 16, *(s32 *)(self + 0x28));
        l.curveVectorValues.z = ang;
        if (gEfxCurrentInstance->b5 == 1 && gEfxCurrentInstance->b6 == 1) {
            angleTableIndex = AngIdx(ang);
            cs = CosIdx(angleTableIndex); sn = SinIdx(angleTableIndex); MTX_RotZ33_(&l.componentRotationMatrix, sn, cs);
            Curve_EvaluateVector(&l.curveVectorValues, componentResourceData + 0x11c + componentVectorCurveByteOffset, *(s32 *)(self + 0x28));
            MTX_Scale33_(&l.quadTransformMatrix, (s32)(0u - (u32)l.curveVectorValues.x), (s32)(0u - (u32)l.curveVectorValues.y), l.curveVectorValues.z);
        } else if (gEfxCurrentInstance->b5 == 1) {
            ang = (s32)(0u - (u32)l.curveVectorValues.z);
            angleTableIndex = AngIdx(ang);
            l.curveVectorValues.z = ang;
            cs = CosIdx(angleTableIndex); sn = SinIdx(angleTableIndex); MTX_RotZ33_(&l.componentRotationMatrix, sn, cs);
            Curve_EvaluateVector(&l.curveVectorValues, componentResourceData + 0x11c + componentVectorCurveByteOffset, *(s32 *)(self + 0x28));
            MTX_Scale33_(&l.quadTransformMatrix, (s32)(0u - (u32)l.curveVectorValues.x), l.curveVectorValues.y, l.curveVectorValues.z);
        } else if (gEfxCurrentInstance->b6 == 1) {
            ang = (s32)(0u - (u32)l.curveVectorValues.z);
            angleTableIndex = AngIdx(ang);
            l.curveVectorValues.z = ang;
            cs = CosIdx(angleTableIndex); sn = SinIdx(angleTableIndex); MTX_RotZ33_(&l.componentRotationMatrix, sn, cs);
            Curve_EvaluateVector(&l.curveVectorValues, componentResourceData + 0x11c + componentVectorCurveByteOffset, *(s32 *)(self + 0x28));
            MTX_Scale33_(&l.quadTransformMatrix, l.curveVectorValues.x, (s32)(0u - (u32)l.curveVectorValues.y), l.curveVectorValues.z);
        }
        MTX_Concat33(&l.quadTransformMatrix, &l.componentRotationMatrix, &l.quadTransformMatrix);
    } else {
        ang = Curve_EvaluateChannel(componentResourceData + 0xfc + componentIndex * 16, *(s32 *)(self + 0x28));
        angleTableIndex = AngIdx(ang);
        l.curveVectorValues.z = ang;
        cs = CosIdx(angleTableIndex); sn = SinIdx(angleTableIndex); MTX_RotZ33_(&l.quadTransformMatrix, sn, cs);
        Curve_EvaluateVector(&l.curveVectorValues, componentResourceData + 0x11c + componentVectorCurveByteOffset, *(s32 *)(self + 0x28));
        MTX_ScaleApply33(&l.quadTransformMatrix, &l.quadTransformMatrix, l.curveVectorValues.x, l.curveVectorValues.y, l.curveVectorValues.z);
    }
    goto after;
flagset:
    Curve_EvaluateVector(&l.curveVectorValues, componentResourceData + 0x11c + componentVectorCurveByteOffset, *(s32 *)(self + 0x28));
    MTX_Scale33_(&l.quadTransformMatrix, l.curveVectorValues.x, l.curveVectorValues.y, l.curveVectorValues.z);
    if (gEfxCurrentInstance != 0 && gEfxCurrentInstance->b5 == 1) {
        MTX_ScaleApply33(&l.quadTransformMatrix, &l.quadTransformMatrix, -0x1000, 0x1000, 0x1000);
    }
    j = 0;
    goto c3;
b3:
    p = &q[j];
    if (l.curveVectorValues.x != 0) {
        p->x0 = FX_Div((s32)((u32)(s32)p->x0 << 12), l.curveVectorValues.x) >> 12;
        p->x1 = FX_Div((s32)((u32)(s32)p->x1 << 12), l.curveVectorValues.x) >> 12;
    }
    if (l.curveVectorValues.y != 0) {
        p->y0 = FX_Div((s32)((u32)(s32)p->y0 << 12), l.curveVectorValues.y) >> 12;
        p->y1 = FX_Div((s32)((u32)(s32)p->y1 << 12), l.curveVectorValues.y) >> 12;
    }
    j++;
c3:
    if (j < exclusionRectCount) goto b3;
after:
    workingColorChannels = Curve_EvaluateColorChannels(componentResourceData + 0x220 + componentRecordByteOffset, *(s32 *)(self + 0x28));
    color = &workingColorChannels;
    if (baseColorModulation.w != 0x10101010) {
        Color_MultiplyRgbaBytes(color, color, &baseColorModulation);
    }
    vertexColorRgb555 = (u16)(workingColorChannels.b[0] | (workingColorChannels.b[1] << 5) | (workingColorChannels.b[2] << 10));
    if (workingColorChannels.b[3] == 0) return;
    l.material.b4[0] = workingColorChannels.b[3];
    if (useRectangleExclusions != 0) {
        { s32 tm = *(s32 *)(self + 0x28); s32 a = Curve_EvaluateChannel(componentResourceData + 0xfc + componentIndex * 16, tm); ang = a; }
        angleTableIndex = (u16)((u16)ang * (u32)-1);
        angleTableIndex = AngIdx(angleTableIndex);
        cs = CosIdx(angleTableIndex); sn = SinIdx(angleTableIndex); MTX_RotZ33_(&l.textureRotationMatrix, sn, cs);
        MTX_Inverse33(&l.textureRotationMatrix, &l.inverseTextureRotationMatrix);
        { s32 tm = *(s32 *)(self + 0x28); Curve_EvaluateVector(&l.curveVectorValues, componentResourceData + 0x184 + componentVectorCurveByteOffset, tm); }
        VEC_Subtract(&l.quadTextureCoordinateTriples[1], &l.quadTextureCoordinateTriples[0], &l.textureCoordinateWorkVectors[0]);
        VEC_Subtract(&l.quadTextureCoordinateTriples[3], &l.quadTextureCoordinateTriples[0], &l.textureCoordinateWorkVectors[1]);
        vx = l.curveVectorValues.x;
        l.textureCoordinateWorkVectors[0].x = fxm(l.textureCoordinateWorkVectors[0].x, vx);
        vy = l.curveVectorValues.y;
        l.textureCoordinateWorkVectors[0].y = fxm(l.textureCoordinateWorkVectors[0].y, vy);
        l.textureCoordinateWorkVectors[1].x = fxm(l.textureCoordinateWorkVectors[1].x, vx);
        pp = fxm(l.textureCoordinateWorkVectors[1].y, vy);
        l.textureCoordinateWorkVectors[1].y = pp;
        VEC_Add(&l.quadTextureCoordinateTriples[0], &l.textureCoordinateWorkVectors[0], &l.quadTextureCoordinateTriples[1]);
        VEC_Add(&l.quadTextureCoordinateTriples[1], &l.textureCoordinateWorkVectors[1], &l.quadTextureCoordinateTriples[2]);
        VEC_Add(&l.quadTextureCoordinateTriples[0], &l.textureCoordinateWorkVectors[1], &l.quadTextureCoordinateTriples[3]);
        if (ang != 0) {
            V3 *pa;
            V3 *pb;
            VEC_Subtract(&l.quadTextureCoordinateTriples[0], &l.quadTextureCoordinateTriples[2], &l.textureCoordinateWorkVectors[0]);
            l.textureCoordinateWorkVectors[0].x = l.textureCoordinateWorkVectors[0].x >> 1;
            l.textureCoordinateWorkVectors[0].y = l.textureCoordinateWorkVectors[0].y >> 1;
            VEC_Subtract(&l.quadTextureCoordinateTriples[1], &l.quadTextureCoordinateTriples[3], &l.textureCoordinateWorkVectors[1]);
            l.textureCoordinateWorkVectors[1].x = l.textureCoordinateWorkVectors[1].x >> 1;
            l.textureCoordinateWorkVectors[1].y = l.textureCoordinateWorkVectors[1].y >> 1;
            VEC_Subtract(&l.quadTextureCoordinateTriples[2], &l.quadTextureCoordinateTriples[0], &l.textureCoordinateWorkVectors[2]);
            l.textureCoordinateWorkVectors[2].x = l.textureCoordinateWorkVectors[2].x >> 1;
            l.textureCoordinateWorkVectors[2].y = l.textureCoordinateWorkVectors[2].y >> 1;
            VEC_Subtract(&l.quadTextureCoordinateTriples[3], &l.quadTextureCoordinateTriples[1], &l.textureCoordinateWorkVectors[3]);
            l.textureCoordinateWorkVectors[3].x = l.textureCoordinateWorkVectors[3].x >> 1;
            l.textureCoordinateWorkVectors[3].y = l.textureCoordinateWorkVectors[3].y >> 1;
            j = 0;
            pa = l.textureCoordinateWorkVectors;
            pb = l.rotatedTextureCoordinateVectors;
            goto c4;
        b4:
            MTX_MultVec33(&pa[j], &l.textureRotationMatrix, &pb[j]);
            VEC_Subtract(&pa[j], &pb[j], &pa[j]);
            MTX_MultVec33(&pa[j], &l.inverseTextureRotationMatrix, &pa[j]);
            VEC_Add(&l.quadTextureCoordinateTriples[j], &pa[j], &l.quadTextureCoordinateTriples[j]);
            j++;
        c4:
            if (j < 4) goto b4;
        }
    } else {
        Curve_EvaluateVector(&l.curveVectorValues, componentResourceData + 0x184 + componentVectorCurveByteOffset, *(s32 *)(self + 0x28));
        vy = l.curveVectorValues.y;
        l.quadTextureCoordinateTriples[1].y = fxm(l.quadTextureCoordinateTriples[1].y, vy);
        vx = l.curveVectorValues.x;
        l.quadTextureCoordinateTriples[2].x = fxm(l.quadTextureCoordinateTriples[2].x, vx);
        l.quadTextureCoordinateTriples[2].y = fxm(l.quadTextureCoordinateTriples[2].y, vy);
        l.quadTextureCoordinateTriples[3].x = fxm(l.quadTextureCoordinateTriples[3].x, vx);
    }
    {
        float fa = 0.01f * (float)(1 << l.textureDescriptor.b[1]);
        float fb = 0.01f * (float)(1 << l.textureDescriptor.b[2]);
        float v;
        s32 xs;
        s32 xx;
        Curve_EvaluateVector(&l.curveVectorValues, componentResourceData + 0x1ec + componentRecordByteOffset, *(s32 *)(self + 0x28));
        xx = l.curveVectorValues.x;
        if (fa > 0.0f) v = 0.5f + 4096.0f * fa;
        else v = 4096.0f * fa - 0.5f;
        l.curveVectorValues.x = fxm(xx, (s32)v);
        xs = l.curveVectorValues.y;
        if (fb > 0.0f) v = 0.5f + 4096.0f * fb;
        else v = 4096.0f * fb - 0.5f;
        l.curveVectorValues.y = fxm(xs, (s32)v);
        xs = l.curveVectorValues.x = (s32)((u32)l.curveVectorValues.x + (u32)*(s32 *)(self + 0x24c + componentIndex * 8));
        ang = l.curveVectorValues.y = (s32)((u32)l.curveVectorValues.y + (u32)*(s32 *)(self + 0x250 + componentIndex * 8));
        j = 0;
        goto c5;
    b5:
        l.quadTextureCoordinateTriples[j].x = (s32)((u32)l.quadTextureCoordinateTriples[j].x - (u32)xs);
        l.quadTextureCoordinateTriples[j].y += (u32)ang;
        j++;
    c5:
        if (j < 4) goto b5;
    }
    if (useRectangleExclusions == 0) {
        Graphics_QueueOrthographicTexturedQuad(&l.material, &l.quadTransformMatrix, &l.quadTranslation, 0x1000, 0x1000, vertexColorRgb555, l.quadTextureCoordinateTriples, projectionLayerIndex);
    } else {
        Graphics_QueueOrthographicTexturedQuadWithRectExclusions(&l.material, &l.quadTransformMatrix, &l.quadTranslation, 0x1000, 0x1000, vertexColorRgb555, l.quadTextureCoordinateTriples, projectionLayerIndex, q, exclusionRectCount);
    }
next:
    componentIndex++;
cond:
    if (componentIndex < 2) goto body;
}
