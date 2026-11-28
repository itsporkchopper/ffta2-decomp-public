#include "types.h"

typedef struct { u8 pad[4]; s16 a; s16 b; u16 c; u16 d; } T;
typedef struct { u8 pad[0x6b]; u8 f6b; u8 pad2[4]; u32 f70; } O;
typedef struct { u8 pad[0x4c]; u32 f4c; } X;
extern u8 *gWorldMap;
extern T *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern void UiObj_SetRect(void *a, s32 b, s32 c, u32 d, u32 e);
extern u32 UiElement_FindById(void *a, u32 b);
extern void UiElement_UpdateImagePolygonIds(u32 a);
extern void UiElement_SetVisibleWithChildren(u32 a, u32 b);
extern void UiElement_SetOpacityWeightWithChildren(u32 a, u32 b);
extern void UiObj_SetDrawPriority(void *a, u32 b);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 WorldMap_HandleAreaViewLayoutEMessage(O *a, u32 *b)
{
    T *t;
    u32 f;
    u32 h;
    u32 flag;
    switch (*b) {
    case 1:
        f = *(u32 *)(gWorldMap + 0x18c);
        if (a == 0) {
            t = 0;
        } else {
            t = UiElements_BuildFromLayout((u8 *)a + 0x24, f, 0xe, a);
        }
        UiObj_SetRect(a, t->a, t->b, t->c, t->d);
        if (a != 0) a->f70 = 0x20000;
        UiObj_SetDrawPriority(a, 0x62);
        if (a != 0) a->f6b = 1;
    case 8:
        h = UiElement_FindById((u8 *)a + 0x24, 0);
        flag = 0;
        if (*(u32 *)(gWorldMap + 0x8398) == 2) {
            if (*(u32 *)(gWorldMap + 0x839c) != 0) flag = 1;
        }
        UiElement_SetVisibleWithChildren(h, flag & 0xff);
        if (*(X **)(gWorldMap + 0x887c) != 0) {
            UiElement_SetOpacityWeightWithChildren(h, (*(X **)(gWorldMap + 0x887c))->f4c & 0xff);
        }
        if (flag != 0) {
            UiElement_UpdateImagePolygonIds(UiElement_FindById((u8 *)a + 0x24, 0));
        }
        break;
    default:
        return Stub_ReturnZero(a, 0);
    }
    return 0;
}
