#include "types.h"
#pragma opt_propagation off

typedef struct {
    u32 f0;
    u32 f4;
    u8 *f8;
    u32 fc;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 pad13;
    u32 f14;
    u32 pad18;
    u32 pad1c;
    u32 f20;
    u32 f24;
    u32 f28;
} G;

extern G gItemMenuControlStateStorage;

typedef struct { u32 a; u32 b; u32 c; u16 d; u16 e; } Msg;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiWindow_GetOrCreateNumericWindow(s32 a, Msg *m);
extern void ItemMenu_StartEquipmentCostColorUpdateTask(void);

void UiWindow_ShowComparisonNumber(u16 a, u16 b)
{
    Msg m;
    G *g;
    MI_CpuFill8(&m, 0, 0x10);
    g = &gItemMenuControlStateStorage;
    m.a = 1;
    m.b = g->f28;
    m.c = 3;
    m.d = a;
    m.e = b;
    UiWindow_GetOrCreateNumericWindow(3, &m);
    ItemMenu_StartEquipmentCostColorUpdateTask();
}
