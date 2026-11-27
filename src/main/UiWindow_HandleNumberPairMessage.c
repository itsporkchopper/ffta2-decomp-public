#include "types.h"

typedef struct { u16 a, b; } Pt;

typedef struct { Pt p[4]; } L;

typedef struct {
    u8 pad[0x24];
    u8 f24[0x58];
    u8 b7c;
    u8 b7d;
    u8 b7e;
} O;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} Msg;

typedef struct {
    u8 pad[4];
    s16 h4;
    s16 h6;
    u16 h8;
    u16 ha;
} Z;

typedef struct { u32 pad[10]; void *f28; } G1;

extern G1 gUiWindows;
extern Z *gUiWindowSharedStatusLayoutResource;
extern const L gUiWindowNumberPairTransitionPreset;

extern Z *UiElements_BuildFromLayout(void *a, Z *b, s32 c, void *d);
extern void *UiElement_FindById(void *p, s32 v);
extern void UiImage_SetRelativePolygonId(void *p, s32 v);
extern void UiNumber_UpdateDigitImages(void *p, s32 a, s32 b, s32 c, s32 d);
extern void UiObj_SetRect(void *o, s16 a, s16 b, s32 c, u16 d);
extern void UiObj_ConfigureTransitions(void *o, void *p);
extern void UiObj_ShowTree(void *o);
extern void UiObj_Destroy(void *o);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 UiWindow_HandleNumberPairMessage(O *o, Msg *m)
{
    switch (m->f0) {
    case 1: {
        Z *z;
        L l;
        void *p;
        void *q;
        Z *g;
        g = gUiWindowSharedStatusLayoutResource;
        if (o == 0) {
            z = 0;
        } else {
            z = UiElements_BuildFromLayout(o->f24, g, 0, o);
        }
        gUiWindows.f28 = o;
        o->b7c = 0;
        o->b7e = m->f4;
        o->b7d = m->f8;
        p = UiElement_FindById(o->f24, 2);
        UiImage_SetRelativePolygonId(p, 0);
        UiNumber_UpdateDigitImages(p, 3, 1, 0, o->b7e);
        UiImage_SetRelativePolygonId(UiElement_FindById(o->f24, 4), 0);
        q = UiElement_FindById(o->f24, 3);
        UiImage_SetRelativePolygonId(q, 0);
        UiNumber_UpdateDigitImages(q, 3, 1, 0, o->b7d);
        UiImage_SetRelativePolygonId(UiElement_FindById(o->f24, 5), 0);
        UiObj_SetRect(o, z->h4, z->h6, z->h8, z->ha);
        l = gUiWindowNumberPairTransitionPreset;
        UiObj_ConfigureTransitions(o, &l);
        UiObj_ShowTree(o);
        break;
    }
    case 3:
        o->b7c = 1;
        break;
    case 5:
        o->b7c = 2;
        break;
    case 6:
        o->b7c = 3;
        UiObj_Destroy(o);
        break;
    case 2:
        gUiWindows.f28 = 0;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
