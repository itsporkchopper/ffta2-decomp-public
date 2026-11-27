#include "types.h"

typedef struct { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 f3 : 1; } Fl;
typedef struct { u8 id; u8 p1; s16 h2; s16 h4, h6, h8, ha; } Ec;
typedef struct { Fl fl; s16 h4, h6, h8, ha; u8 pad[0x3c]; s16 h48, h4a; } Er;
typedef struct {
    u8 id; u8 b1; u8 b2; u8 f3 : 5; u8 m3 : 3;
    s16 h4, h6;
    s16 v[4][2];
    u16 h18, h1a;
    u16 k[4];
    s16 h24, h26;
    Er *p28;
} Ee;
typedef struct { s16 h0, h2; u16 h4; u8 b6; u8 b7; u32 f8; } R;
typedef struct { u8 c0, c1, c2; } Cr;
typedef struct { u16 h0, h2; } Sp;
typedef struct { u8 pad[6]; u8 b6; u8 p7[9]; u8 b10, b11; u8 p12[0x26]; u32 f38; } Pt;
typedef struct {
    u8 p0[0xc];
    s16 hc, he;
    u8 p10[0x2a];
    u8 f3a;
    u8 p3b[3];
    u8 f3e;
    u8 p3f;
    Fl fl;
    u8 p44[0x2c];
    Pt *p70;
    Ee *p74;
    u8 p78[4];
    Ec *p7c;
    u32 f80;
} S;
typedef struct { s16 s[8]; u16 c[4]; s32 w[8]; } Q;

extern R *Scene3D_GetEnvironmentLayer(u32);
extern Cr *Scene3D_GetEnvironmentLayerColor(u32);
extern void Map_GetViewPosition(s16 *, s16 *);
extern void Graphics_SetMapRelativeViewMatrix(s32, s32, s32, s32);
extern u32 UiTexture_GetPaletteAddress(Pt *, s32);
extern Sp *UiTexture_GetRect(Pt *, u32);
extern s32 Map_HasActiveRectangleCutouts(void);
extern void *Map_GetActiveRectangleCutouts(void);
extern s32 Map_GetRectangleCutoutCount(void);
extern u32 Color_ModulateBgr555WithRgba(Cr *, u32);
extern Q *Graphics_SubtractRectsFromTexturedColorQuad(Q *, void *, s32, Q *);

#define W(a, v) (*(vu32 *)(a) = (v))

static inline void G3_TexImageParam(u32 fmt, u32 gen, u32 s, u32 t, u32 rep, u32 flip, u32 pl0, u32 addr)
{ W(0x40004a8, (addr >> 3) | (fmt << 26) | (gen << 30) | (s << 20) | (t << 23) | (rep << 16) | (flip << 18) | (pl0 << 29)); }
static inline void G3_Translate(s32 x, s32 y, s32 z) { W(0x4000470, x); W(0x4000470, y); W(0x4000470, z); }
static inline void G3_Scale(s32 x, s32 y, s32 z) { W(0x400046c, x); W(0x400046c, y); W(0x400046c, z); }
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
void Scene3D_DrawEnvironmentTextureElements(S *environmentContext)
{
    u32 vertexColor;
    Q *clippedQuad;
    u32 z;
    u32 one;
    u32 kk;
    signed long vertexIndex;
    vu32 *b;
    s32 effectiveAlpha;
    s32 textureSCoordinates[4];
    s32 textureTCoordinates[4];
    Q clippedQuads[20];
    R *environmentLayer;
    Cr *layerColor;
    s32 elementIndex;
    Q sourceQuad;
    s32 flag;
    Sp *textureRect;
    Q *clippedQuadsEnd;
    s32 boundsGroupIndex;
    Ec *boundsGroup;
    s16 scaleX, scaleY;
    s32 offsetScalePercent;
    s32 elementOffsetX, elementOffsetY;
    Ee *element;
    s16 viewX, viewY;

    if (environmentContext->f80 == 0 || environmentContext->p70 == 0) {
        return;
    }
    environmentLayer = Scene3D_GetEnvironmentLayer(1);
    if (environmentLayer == 0) {
        return;
    }
    if (environmentLayer->b6 <= 1) {
        return;
    }
    Map_GetViewPosition(&viewX, &viewY);
    Graphics_SetMapRelativeViewMatrix(environmentLayer->h0, environmentLayer->h2, environmentLayer->h4, 0);
    W(0x4000440, 3);
    W(0x4000454, 0);
    W(0x4000440, 2);
    W(0x4000444, 0);
    W(0x400046c, 0x1000);
    W(0x400046c, 0x1000);
    W(0x400046c, 0x40000);
    G3_TexImageParam(environmentContext->p70->b6, 1, environmentContext->p70->b10, environmentContext->p70->b11, 0, 0, 1, environmentContext->p70->f38);
    {
        u32 textureFormat = environmentContext->p70->b6;
        u32 paletteAddress = UiTexture_GetPaletteAddress(environmentContext->p70, 0);
        W(0x40004ac, paletteAddress >> (4 - (textureFormat == 2)));
    }
    if (environmentContext->fl.f3) {
        flag = 0x8000;
    } else {
        flag = 0;
    }
    layerColor = Scene3D_GetEnvironmentLayerColor(1);
    boundsGroup = environmentContext->p7c;
    boundsGroupIndex = 0;
    goto oc;
ob:
    offsetScalePercent = boundsGroup->h2;
    if (offsetScalePercent <= 1) {
        offsetScalePercent = 0;
    }
    offsetScalePercent = 100 - offsetScalePercent;
    elementOffsetX = (environmentContext->hc * offsetScalePercent) / 100;
    elementOffsetY = (environmentContext->he * offsetScalePercent) / 100;
    element = environmentContext->p74;
    b = (vu32 *)0x4000480;
    one = 1;
    kk = 0x1000;
    elementIndex = 0;
    goto ic;
ib:
    if (element->b1 != boundsGroup->id) goto nx;
    textureRect = UiTexture_GetRect(environmentContext->p70, element->b2);
    if (textureRect == 0) goto nx;
    effectiveAlpha = element->f3;
    if (environmentLayer->b6 != 0x1f) {
        effectiveAlpha = (effectiveAlpha * environmentLayer->b6) / 31;
        if (effectiveAlpha <= 0) goto nx;
    }
    W(0x4000444, 0);
    b[9] = ((flag | (environmentLayer->f8 << 4 | 0xc0)) | ((element->b1 % 4 + 0x17) << 24) | (effectiveAlpha << 16));
    {
        s32 textureStartS = textureRect != 0 ? textureRect->h0 : 0;
        s32 textureStartT;
        textureStartS = textureStartS << 12;
        textureSCoordinates[0] = textureStartS;
        textureSCoordinates[1] = textureStartS;
        textureSCoordinates[2] = textureStartS + (element->h18 << 12);
        textureSCoordinates[3] = textureSCoordinates[2];
        textureStartT = (textureRect != 0 ? textureRect->h2 : 0) << 12;
        textureTCoordinates[0] = textureStartT;
        textureTCoordinates[3] = textureStartT;
        textureTCoordinates[1] = textureStartT + (element->h1a << 12);
        scaleX = element->h24;
        scaleY = element->h26;
        textureTCoordinates[2] = textureTCoordinates[1];
    }
    if (element->p28 != 0) {
        Er *r = element->p28;
        if (r->fl.f1) {
            scaleX = (scaleX * r->h48) >> 12;
            scaleY = (scaleY * r->h4a) >> 12;
        }
        if (r->fl.f0 != 0 && scaleX != 0x1000) {
            scaleX = (s16)(scaleX + r->ha);
        }
    }
    if (environmentLayer->f8 != 0) {
        vertexColor = (u16)(layerColor->c0 | (layerColor->c1 << 5) | (layerColor->c2 << 10));
    }
    if (Map_HasActiveRectangleCutouts() == 0) {
        vertexIndex = 0;
        G3_Translate(element->h4 + elementOffsetX, element->h6 + elementOffsetY, boundsGroup->h2);
        G3_Scale(scaleX, scaleY, kk);
        b[0x20] = 1;
        goto vc;
    vb:
        if (environmentLayer->f8 == 0) {
            vertexColor = Color_ModulateBgr555WithRgba(layerColor, element->k[vertexIndex]);
        }
        b[0] = vertexColor;
        b[2] = (u32)(u16)(s16)(textureSCoordinates[vertexIndex] >> 8) | ((u32)(u16)(s16)(textureTCoordinates[vertexIndex] >> 8) << 16);
        b[3] = (u16)element->v[vertexIndex][0] | ((u32)(u16)element->v[vertexIndex][1] << 16);
        b[3] = 0;
        vertexIndex++;
    vc:
        if (vertexIndex < 4) goto vb;
        b[0x21] = 0;
        goto pop;
    }
    vertexIndex = 0;
    G3_Translate(0, 0, boundsGroup->h2);
    goto sc_;
sb:
    sourceQuad.s[vertexIndex] = elementOffsetX + (element->h4 + (scaleX * element->v[vertexIndex][0]) / 4096);
    sourceQuad.s[4 + vertexIndex] = elementOffsetY + (element->h6 + (scaleY * element->v[vertexIndex][1]) / 4096);
    if (vertexIndex == 0) {
        if (sourceQuad.s[vertexIndex] >= viewX + 0x100) goto sdone;
        if (sourceQuad.s[4 + vertexIndex] >= viewY + 0xc0) goto sdone;
    } else if (vertexIndex == 2) {
        if (sourceQuad.s[vertexIndex] <= viewX) goto sdone;
        if (sourceQuad.s[4 + vertexIndex] <= viewY) goto sdone;
    }
    if (environmentLayer->f8 == 0) {
        vertexColor = Color_ModulateBgr555WithRgba(layerColor, element->k[vertexIndex]);
    }
    sourceQuad.c[vertexIndex] = vertexColor;
    sourceQuad.w[vertexIndex] = textureSCoordinates[vertexIndex];
    sourceQuad.w[4 + vertexIndex] = textureTCoordinates[vertexIndex];
    vertexIndex++;
sc_:
    z = 0;
    if (vertexIndex < 4) goto sb;
sdone:
    if (vertexIndex == 4) {
        void *rectangleCutouts;
        s32 rectangleCutoutCount;
        clippedQuad = clippedQuads;
        rectangleCutouts = Map_GetActiveRectangleCutouts();
        rectangleCutoutCount = Map_GetRectangleCutoutCount();
        clippedQuadsEnd = Graphics_SubtractRectsFromTexturedColorQuad(&sourceQuad, rectangleCutouts, rectangleCutoutCount, clippedQuad);
        if (clippedQuadsEnd != clippedQuad) {
            b[0x20] = 1;
            do {
                vertexIndex = 0;
                goto ec_;
            eb_:
                b[0] = clippedQuad->c[vertexIndex];
                b[2] = (u32)(u16)(s16)(clippedQuad->w[vertexIndex] >> 8) | ((u32)(u16)(s16)(clippedQuad->w[4 + vertexIndex] >> 8) << 16);
                b[3] = (u16)clippedQuad->s[vertexIndex] | ((u32)(u16)clippedQuad->s[4 + vertexIndex] << 16);
                b[3] = z;
                vertexIndex++;
            ec_:
                if (vertexIndex < 4) goto eb_;
                clippedQuad++;
            } while (clippedQuad != clippedQuadsEnd);
            b[0x21] = 0;
        }
    }
pop:
    W(0x4000448, one);
nx:
    elementIndex++;
    element++;
ic:
    if (elementIndex < environmentContext->f3a) goto ib;
    boundsGroupIndex++;
    boundsGroup++;
oc:
    if (boundsGroupIndex < environmentContext->f3e) goto ob;
    W(0x4000448, 1);
}
