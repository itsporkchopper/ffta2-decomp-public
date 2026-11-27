#include "types.h"
typedef struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 rest : 29; } Fu;
typedef struct { s32 b0 : 1; s32 b1 : 1; s32 rest : 30; } Fs;
typedef struct { u8 pad[4]; s16 h4; s16 h6; u16 h8; u16 ha; } P;
typedef struct { u32 f0; u8 b4; u8 b5; u8 b6; u8 b7; u16 h8; u16 pada; Fs fc; u32 f10; } D;
typedef struct { s32 type; D *p; u32 id; } M;
typedef struct { u32 pad[2]; u32 f8; } E;
typedef struct {
    u8 pad[0x7c];
    u8 b7c;
    u8 pad7d[3];
    u32 f80;
    u8 b84;
    u8 b85;
    u8 b86;
    u8 b87;
    u16 h88;
    u8 pad8a[14];
    Fu f98;
} O;
typedef struct { u16 h[8]; } Tab;
extern const u8 gUiWindowUnitGrowthResultTransitionPreset[];
extern P *UiElements_BuildFromLayout(void *a, u32 b, s32 c, void *d);
extern E *UiElement_FindById(void *p, u32 id);
extern void UiWindow_ApplyAndDisplayUnitGrowthResults(O *o);
extern void UiObj_UpdatePulsingImageOpacity(O *o);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ConfigureTransitions(void *o, void *t);
extern void UiObj_ShowTree(void *o);
extern void UiObj_SaveRenderCounters(void *o);
extern void UiObj_RestoreRenderCounters(void *o);
extern s32 Stub_ReturnZero(void *o, s32 a);
s32 UiWindow_HandleUnitGrowthResultMessage(O *o, M *m)
{
    Tab tab;
    P *p;
    D *d;
    E *e;
    u32 id;
    switch (m->type) {
    case 1:
        d = m->p;
        o->f80 = d->f0;
        o->b84 = d->b4;
        o->b85 = d->b5;
        o->b86 = d->b6;
        o->b87 = d->b7;
        o->h88 = d->h8;
        o->f98.b0 = d->fc.b0;
        o->f98.b1 = d->fc.b1;
        o->f98.b2 = 0;
        id = d->f10;
        if (o == 0) p = 0;
        else p = UiElements_BuildFromLayout((u8 *)o + 0x24, id, 4, o);
        e = UiElement_FindById((u8 *)o + 0x24, 0x3e);
        e->f8 |= 0x40000000;
        UiWindow_ApplyAndDisplayUnitGrowthResults(o);
        o->b7c = 3;
        UiObj_SetRect(o, p->h4, p->h6, p->h8, p->ha);
        tab = *(Tab *)gUiWindowUnitGrowthResultTransitionPreset;
        UiObj_ConfigureTransitions(o, &tab);
        UiObj_ShowTree(o);
        break;
    case 5:
        o->b7c = 4;
        break;
    case 10:
        if (((s32)(*(u32 *)&o->f98 << 31) >> 31) != 0) UiObj_UpdatePulsingImageOpacity(o);
        if (o->b85 != o->b84 - 1) UiObj_SaveRenderCounters(o);
        break;
    case 11:
        if (o->b85 != o->b84 - 1) UiObj_RestoreRenderCounters(o);
        break;
    case 6:
        o->b7c = 6;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
