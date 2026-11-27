#include "types.h"

typedef struct {
    u8 pad0[0x84];
    u8 f84;
    u8 pad85;
    u16 f86;
    u8 f88;
    u8 f89;
    u8 pad8a[2];
    u32 f8c;
    u8 f90[2];
    u8 pad92[0xd0 - 0x92];
    u8 fd0;
    u8 padd1[0xfc - 0xd1];
    u32 ffc_pad : 4;
    s32 ffc_4 : 1;
    void *f100;
} O;

typedef struct {
    u8 a;
    u8 b;
    u8 pad[2];
    u32 w;
} Msg;

extern u8 data_ov007_02142970;
extern void MI_CpuCopy8(void *, void *, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u8 MenuWidget_GetCompositePageCount(u32);
extern void MenuWidget_GetEntryResultValues(u32, void *, u32);
extern u8 MenuWidget_BuildEntryGroupDisplayData(u32, void *, u32);
extern void MenuWidget_ApplyCompositeEntrySaveUpdates(void *);
extern void ResourceLoad_RequestDestroy(void *);
extern u32 MenuWidget_BuildPreviewUnitLoadDescriptors(u32, void *, void *, u32);
extern void *ResourceLoad_Start(void *, u32, void *);

u32 MenuWidget_ConfigureCompositeMenu(O *o, u32 a1, u32 a2, void *src)
{
    struct { u8 a[0x20]; Msg m; u8 b[0x20]; } L;
    u8 cnt = 0;
    u32 w;
    u32 r5;
    if (src != 0) {
        MI_CpuCopy8(src, o->f90, 2);
    } else {
        MI_CpuFill8(o->f90, cnt, 2);
    }
    o->f84 = a1;
    o->f86 = a2;
    o->f89 = MenuWidget_GetCompositePageCount(o->f84);
    o->f88 = o->f90[0];
    o->fd0 = 9;
    switch (o->f84) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
        MenuWidget_GetEntryResultValues(o->f86, (u8 *)o + 0x92, 0);
        o->fd0 = MenuWidget_BuildEntryGroupDisplayData(o->f86, (u8 *)o + 0xb0, 0);
        r5 = 3;
        break;
    case 0:
        r5 = 4;
        break;
    case 7:
        r5 = 5;
        break;
    }
    MenuWidget_ApplyCompositeEntrySaveUpdates(o);
    if (o->f100 != 0) {
        ResourceLoad_RequestDestroy(o->f100);
        o->f100 = 0;
    }
    if (o->ffc_4) {
        return 0;
    }
    w = r5 | (o->f86 << 16);
    L.m.a = 6;
    L.m.b = 0xff;
    L.m.w = w;
    cnt++;
    if (o->f84 == 5 && data_ov007_02142970 != 2) {
        cnt = cnt + MenuWidget_BuildPreviewUnitLoadDescriptors(o->f86, L.b, L.a, 4);
    }
    o->f100 = ResourceLoad_Start(&L.m, cnt, o);
    o->f8c = L.m.w;
    return 1;
}
