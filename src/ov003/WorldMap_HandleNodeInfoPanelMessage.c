#include "types.h"

typedef struct { u8 pad[4]; s16 a; s16 b; u16 c; u16 d; } T;
typedef struct { u32 pad[2]; u32 lo : 22; u32 flag : 1; u32 hi : 9; } B;
typedef struct { u8 pad[0xe]; s16 v; } V;
extern u8 *gWorldMap;
extern T *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern void UiObj_SetRect(void *a, s32 b, s32 c, u32 d, u32 e);
extern B *UiElement_FindById(void *a, u32 b);
extern void UiText_SetPaletteIndex(void *a, u32 b);
extern void UiElement_SetVisibleWithChildren(void *a, u32 b);
extern void UiElement_SetDrawCallback(void *a, void *fn, void *c, u32 d);
extern void WorldMap_DrawNodeImage(void);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 WorldMap_HandleNodeInfoPanelMessage(u8 *a, u32 *b)
{
    T *t;
    u32 f;
    u32 on;
    u8 *g;
    switch (*b) {
    case 1:
        f = *(u32 *)(gWorldMap + 0x18c);
        if (a == 0) {
            t = 0;
        } else {
            t = UiElements_BuildFromLayout(a + 0x24, f, 0x11, a);
        }
        UiObj_SetRect(a, t->a, t->b, t->c, t->d);
        UiText_SetPaletteIndex(UiElement_FindById(a + 0x24, 0xb), 0xa);
        UiText_SetPaletteIndex(UiElement_FindById(a + 0x24, 0xe), 0xa);
        UiText_SetPaletteIndex(UiElement_FindById(a + 0x24, 0xf), 0xa);
        UiText_SetPaletteIndex(UiElement_FindById(a + 0x24, 0x10), 0xa);
        *(s32 *)(gWorldMap + 0x846c) = ((V *)UiElement_FindById(a + 0x24, 0xd))->v;
        UiElement_SetDrawCallback(UiElement_FindById(a + 0x24, 6), (void *)WorldMap_DrawNodeImage, a, 0);
        break;
    case 8:
        g = gWorldMap;
        if (*(u32 *)(g + 0x836c) != 0 && *(s8 *)(g + 0x8391) != 0 && *(s16 *)(g + 0x8388) != -1 && *(s8 *)(g + 0x8392) != 0) {
            on = 1;
        } else {
            on = 0;
        }
        UiElement_SetVisibleWithChildren(UiElement_FindById(a + 0x24, 0), on & 0xff);
        UiElement_FindById(a + 0x24, 0xb)->flag = on;
        UiElement_FindById(a + 0x24, 0xe)->flag = on;
        UiElement_FindById(a + 0x24, 0xf)->flag = on;
        UiElement_FindById(a + 0x24, 0x10)->flag = on;
        break;
    default:
        return Stub_ReturnZero(a, 0);
    }
    return 0;
}
