#include "types.h"

typedef struct { u8 pad[4]; s16 a; s16 b; u16 c; u16 d; } T;
typedef struct { u8 pad[0x6b]; u8 f6b; u8 pad2[4]; u32 f70; } O;
typedef struct { u32 pad[2]; u32 lo : 22; u32 flag : 1; u32 hi : 9; } B;
extern u8 *gWorldMap;
extern T *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern void UiObj_SetRect(void *a, s32 b, s32 c, u32 d, u32 e);
extern B *UiElement_FindById(void *a, u32 b);
extern u32 SaveData_GetByteVariable(u32 a);
extern void UiText_SetMessage(void *a, u32 b, u32 c);
extern void UiText_SetOffsetGlyphPassEnabled(void *a, u32 b);
extern void UiObj_SetDrawPriority(void *a, u32 b);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 WorldMap_HandleAreaLabelMessage(O *a, u32 *b)
{
    T *t;
    u32 f;
    u32 n;
    void *h;
    u32 flag;
    switch (*b) {
    case 1:
        f = *(u32 *)(gWorldMap + 0x18c);
        if (a == 0) {
            t = 0;
        } else {
            t = UiElements_BuildFromLayout((u8 *)a + 0x24, f, 0x10, a);
        }
        UiObj_SetRect(a, t->a, t->b, t->c, t->d);
        n = SaveData_GetByteVariable(0x16);
        h = UiElement_FindById((u8 *)a + 0x24, 0);
        UiText_SetMessage(h, (u16)(n + 0xfa0), 0);
        UiText_SetOffsetGlyphPassEnabled(h, 1);
        if (a != 0) a->f70 = 0x20000;
        UiObj_SetDrawPriority(a, 0x62);
        if (a != 0) a->f6b = 1;
    case 8:
        flag = 0;
        if (*(s32 *)(gWorldMap + 0x8398) != -1 && *(u32 *)(gWorldMap + 0x839c) != 0) flag = 1;
        UiElement_FindById((u8 *)a + 0x24, 0)->flag = flag;
        break;
    default:
        return Stub_ReturnZero(a, 0);
    }
    return 0;
}
