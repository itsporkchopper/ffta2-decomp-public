#include "types.h"
typedef struct { u8 pad[4]; s16 h4; s16 h6; u16 h8; u16 ha; } P;
typedef struct { s32 type; u32 *p; u32 id; } M;
typedef struct { u8 pad[0x7c]; u8 b7c; } O;
typedef struct { u16 h[8]; } Tab;
extern const u8 gUiWindowEntryUnitGrowthLayoutTransitions[];
extern P *UiElements_BuildFromLayout(void *a, u32 b, s32 c, void *d);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ConfigureTransitions(void *o, void *t);
extern void UiObj_ShowTree(void *o);
extern s32 Stub_ReturnZero(void *o, s32 a);
s32 UiWindow_HandleEntryUnitGrowthLayoutMessage(O *o, M *m)
{
    Tab tab;
    P *p;
    u32 id;
    switch (m->type) {
    case 1:
        id = *m->p;
        if (o == 0) p = 0;
        else p = UiElements_BuildFromLayout((u8 *)o + 0x24, id, 0, o);
        UiObj_SetRect(o, p->h4, p->h6, p->h8, p->ha);
        tab = *(Tab *)gUiWindowEntryUnitGrowthLayoutTransitions;
        UiObj_ConfigureTransitions(o, &tab);
        UiObj_ShowTree(o);
        break;
    case 5:
        o->b7c = 4;
        break;
    case 6:
        o->b7c = 6;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
