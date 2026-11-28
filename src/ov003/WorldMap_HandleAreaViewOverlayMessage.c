#include "types.h"

typedef struct Obj {
    u8 pad0[0x24]; u8 f24[0x47 - 0x24];
    u8 f6b_pad[0x6b - 0x47]; u8 f6b; u8 pad6c[3]; u32 f70;
} Obj;
typedef struct R {
    u8 pad0[4]; s16 h4, h6; u16 h8, ha;
} R;
typedef struct G {
    u8 pad0[0x18c]; u32 f18c;
    u8 pad1[0x8378 - 0x190]; u32 f8378;
} G;
extern G *gWorldMap;
extern R *UiElements_BuildFromLayout(void *, u32, s32, Obj *);
extern void *UiElement_FindById(void *, s32);
extern void UiElement_SetAssociatedImagesUseUiPolygonIds(void *, s32);
extern void UiObj_SetRect(Obj *, s32, s32, u32, u32);
extern void UiElement_SetOpacityWeightWithChildren(void *, u32);
extern void UiElement_SetVisibleWithChildren(void *, u32);
extern void UiElement_UpdateImagePolygonIds(void *);
extern u32 Stub_ReturnZero(Obj *, u32);

u32 WorldMap_HandleAreaViewOverlayMessage(Obj *o, u32 *ev)
{
    R *r;
    void *h;
    u32 v;
    u32 fl;
    u32 m;
    switch (ev[0]) {
    case 1:
        v = gWorldMap->f18c;
        if (o == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(o->f24, v, 2, o);
        }
        if (o != 0) o->f70 = 0x40000;
        if (o != 0) o->f6b = 1;
        UiElement_SetAssociatedImagesUseUiPolygonIds(UiElement_FindById(o->f24, 0), 1);
        UiObj_SetRect(o, r->h4, r->h6, r->h8, r->ha);
        break;
    case 8:
        v = gWorldMap->f8378;
        m = v & 0xff;
        switch (v) { default: fl = 1; break; case 0: fl = 0; }
        h = UiElement_FindById(o->f24, 0);
        UiElement_SetOpacityWeightWithChildren(h, m);
        UiElement_SetVisibleWithChildren(h, fl & 0xff);
        if (fl != 0) UiElement_UpdateImagePolygonIds(h);
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
