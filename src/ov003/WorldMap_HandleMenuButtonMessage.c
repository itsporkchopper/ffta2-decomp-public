#include "types.h"

typedef struct Cfg { u8 pad[4]; s16 f4; s16 f6; u16 f8; u16 fa; } Cfg;
typedef struct Obj {
    u8 pad0[0x1c]; s16 f1c; s16 f1e; u16 f20; u16 f22;
} Obj;
typedef struct G { u8 pad[0x18c]; void *f18c; } G;
extern G *gWorldMap;
extern void *UiElements_BuildFromLayout(void *a, void *b, u32 c, void *d);
extern void HitRects_Init(void *a);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void HitRects_Add(void *a, void *b, u32 c);
extern void *UiElement_FindById(void *a, u32 b);
extern void UiText_SetMessage(void *a, u32 b, u32 c);
extern void HitRects_SetEnabled(void *a, u32 b);
extern void HitRects_Register(void *a);
extern void HitRects_Unregister(void *a);
extern void UiImage_UpdatePolygonId(void);
extern u32 Stub_ReturnZero(void *o, u32 a);

u32 WorldMap_HandleMenuButtonMessage(u8 *o, u32 *ev)
{
    switch (ev[0]) {
    case 1: {
        Cfg *c;
        s32 box[4];
        void *p = gWorldMap->f18c;
        if (o == 0) c = 0;
        else c = UiElements_BuildFromLayout(o + 0x24, p, 0x13, o);
        HitRects_Init(o + 0x7c);
        UiObj_SetRect(o, c->f4, c->f6, c->f8, c->fa);
        box[0] = ((Obj *)o)->f1c;
        box[1] = ((Obj *)o)->f1e;
        box[2] = ((Obj *)o)->f1c + ((Obj *)o)->f20;
        box[3] = ((Obj *)o)->f1e + ((Obj *)o)->f22;
        HitRects_Add(o + 0x7c, box, 4);
        UiText_SetMessage(UiElement_FindById(o + 0x24, 2), 0x23c9, 0);
        break;
    }
    case 5:
        HitRects_SetEnabled(o + 0x7c, 1);
        HitRects_Register(o + 0x7c);
        break;
    case 4:
        HitRects_SetEnabled(o + 0x7c, 0);
        HitRects_Unregister(o + 0x7c);
        break;
    case 8:
        UiElement_FindById(o + 0x24, 0);
        UiImage_UpdatePolygonId();
        UiElement_FindById(o + 0x24, 1);
        UiImage_UpdatePolygonId();
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
