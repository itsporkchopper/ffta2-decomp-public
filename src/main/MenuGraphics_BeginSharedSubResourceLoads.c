#include "types.h"
typedef struct { u32 pad[6]; s32 f18; s32 f1c; u32 f20; } S24;
typedef struct { u32 pad[7]; s32 f1c; s32 f20; u32 f24; } S28;
typedef struct { u32 pad[7]; s32 f1c; u32 fl : 1; } S24b;
extern S24 data_02130ed0;
extern S24b data_02130eac;
extern S28 data_02130e84;
extern S28 data_02130e5c;
extern S28 data_02130e34;
extern S24 data_02130e10;
extern S24 data_02130dec;
extern S24 data_02130dc8;
extern S28 data_02130da0;
extern S28 data_02130d78;
extern struct { u32 pad[5]; s32 f14; } data_02130174;
extern struct { u8 pad[0x76d]; u8 f76d; } data_02130510;
extern void MI_CpuFill8(void *, s32, s32);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);
extern void MenuGraphics_BeginSubResourcePositionLoad(void);
void MenuGraphics_BeginSharedSubResourceLoads(void)
{
    MI_CpuFill8(&data_02130ed0, 0, 0x24);
    data_02130ed0.f18 = -1;
    data_02130ed0.f1c = 5;
    MI_CpuFill8(&data_02130eac, 0, 0x24);
    data_02130eac.f1c = -1;
    data_02130eac.fl = 1;
    MI_CpuFill8(&data_02130e84, 0, 0x28);
    data_02130e84.f1c = -1;
    data_02130e84.f20 = 5;
    MI_CpuFill8(&data_02130e5c, 0, 0x28);
    data_02130e5c.f1c = -1;
    data_02130e5c.f20 = 5;
    MI_CpuFill8(&data_02130e34, 0, 0x28);
    data_02130e34.f1c = -1;
    data_02130e34.f20 = 5;
    MI_CpuFill8(&data_02130e10, 0, 0x24);
    data_02130e10.f1c = -1;
    MI_CpuFill8(&data_02130dec, 0, 0x24);
    data_02130dec.f18 = -1;
    data_02130dec.f1c = 5;
    if (data_02130174.f14 != 0xd) data_02130dec.f20 |= 1;
    data_02130dec.f1c = 5;
    MI_CpuFill8(&data_02130dc8, 0, 0x24);
    data_02130dc8.f18 = -1;
    data_02130dc8.f1c = 5;
    data_02130dc8.f20 |= 1;
    data_02130dc8.f1c = 5;
    MI_CpuFill8(&data_02130da0, 0, 0x28);
    data_02130da0.f1c = -1;
    data_02130da0.f20 = 5;
    if (data_02130174.f14 != 0xd) data_02130da0.f24 |= 1;
    data_02130da0.f20 = 5;
    MI_CpuFill8(&data_02130d78, 0, 0x28);
    data_02130d78.f1c = -1;
    data_02130d78.f20 = 5;
    data_02130d78.f24 |= 1;
    data_02130d78.f20 = 5;
    MenuGraphics_BeginResourceLoad(&data_02130ed0, 0, 2);
    MenuGraphics_BeginResourceLoad(&data_02130eac, 1, 2);
    if (data_02130510.f76d == 0) {
        MenuGraphics_BeginResourceLoad(&data_02130e84, 2, 2);
    } else {
        MenuGraphics_BeginResourceLoad(&data_02130e84, 9, 2);
    }
    MenuGraphics_BeginResourceLoad(&data_02130e5c, 3, 2);
    if (data_02130174.f14 != 0xc && data_02130174.f14 != 0xd) {
        MenuGraphics_BeginResourceLoad(&data_02130e34, 6, 2);
    }
    MenuGraphics_BeginResourceLoad(&data_02130e10, 1, 2);
    if (data_02130510.f76d == 0) {
        MenuGraphics_BeginResourceLoad(&data_02130dec, 4, 2);
    } else {
        MenuGraphics_BeginResourceLoad(&data_02130dec, 0xa, 2);
    }
    if (data_02130174.f14 != 0xd) {
        MenuGraphics_BeginResourceLoad(&data_02130dc8, 7, 2);
    }
    MenuGraphics_BeginResourceLoad(&data_02130da0, 5, 2);
    if (data_02130174.f14 != 0xd) {
        MenuGraphics_BeginResourceLoad(&data_02130d78, 8, 2);
    }
    MenuGraphics_BeginSubResourcePositionLoad();
}
