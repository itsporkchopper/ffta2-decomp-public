#include "types.h"

typedef struct A24 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    s32 f20;
} A24;
typedef struct A28 {
    u8 pad0[0x1c];
    s32 f1c;
    s32 f20;
    u32 f24 : 1;
} A28;
typedef struct G {
    u8 pad0[0x448];
    A24 a1;
    A24 a2;
    A28 a3;
    A28 a4;
    A28 a5;
    A28 a6;
} G;

extern G *data_ov006_02136200;
extern void MI_CpuFill8(void *, u32, u32);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);

void WorldMapMini_BeginSubBgGraphicsLoad(s32 a)
{
    A24 *p;
    A28 *q;
    p = &data_ov006_02136200->a1;
    MI_CpuFill8(p, 0, 0x24);
    p->f18 = -1;
    p->f1c = 5;
    p = &data_ov006_02136200->a2;
    MI_CpuFill8(p, 0, 0x24);
    p->f1c = -1;
    q = &data_ov006_02136200->a3;
    MI_CpuFill8(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    data_ov006_02136200->a3.f24 = 1;
    data_ov006_02136200->a3.f20 = a;
    q = &data_ov006_02136200->a4;
    MI_CpuFill8(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    data_ov006_02136200->a4.f24 = 1;
    data_ov006_02136200->a4.f20 = a;
    q = &data_ov006_02136200->a5;
    MI_CpuFill8(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    data_ov006_02136200->a5.f24 = 1;
    data_ov006_02136200->a5.f20 = a;
    q = &data_ov006_02136200->a6;
    MI_CpuFill8(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    data_ov006_02136200->a6.f24 = 1;
    data_ov006_02136200->a6.f20 = a;
    MenuGraphics_BeginResourceLoad(&data_ov006_02136200->a1, 0x50, 2);
    MenuGraphics_BeginResourceLoad(&data_ov006_02136200->a2, 0x4f, 2);
    MenuGraphics_BeginResourceLoad(&data_ov006_02136200->a3, 0x54, 2);
    MenuGraphics_BeginResourceLoad(&data_ov006_02136200->a4, 0x55, 2);
    MenuGraphics_BeginResourceLoad(&data_ov006_02136200->a5, 0x56, 2);
    MenuGraphics_BeginResourceLoad(&data_ov006_02136200->a6, 0x53, 2);
}
