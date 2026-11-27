#include "types.h"

typedef struct { u8 pad[4]; s16 a; s16 b; u16 c; u16 d; } T;
typedef struct { u8 pad[0x18c]; u32 f; } G;
extern G *gWorldMap;
extern T *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern void UiObj_SetRect(void *a, s32 b, s32 c, u32 d, u32 e);
extern u32 UiElement_FindById(void *a, u32 b);
extern void UiText_SetPaletteIndex(u32 a, u32 b);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 WorldMap_HandleAreaInfoPanelMessage(u8 *a, u32 *b)
{
    u32 f;
    T *t;
    if (*b == 1) {
        f = gWorldMap->f;
        if (a == 0) {
            t = 0;
        } else {
            t = UiElements_BuildFromLayout(a + 0x24, f, 0x12, a);
        }
        UiObj_SetRect(a, t->a, t->b, t->c, t->d);
        UiText_SetPaletteIndex(UiElement_FindById(a + 0x24, 4), 0xb);
        UiText_SetPaletteIndex(UiElement_FindById(a + 0x24, 5), 0xb);
        UiText_SetPaletteIndex(UiElement_FindById(a + 0x24, 6), 0xb);
    } else {
        return Stub_ReturnZero(a, 0);
    }
    return 0;
}
