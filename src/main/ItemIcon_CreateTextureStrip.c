#include "types.h"
typedef struct { u16 f0, f2, f4; u8 f6, f7; u8 pad[4]; u16 fc; u8 pad2[0xa]; void *f18; u8 pad3[0x24]; void *f40; } T;
typedef struct { s32 f0; u8 *f4; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 pad[3]; s32 f10; T *f14; } E;
extern T *UiTexture_FindByName(s32);
extern T *UiTexture_ReserveCacheEntry(s32);
extern E *UiResource_GetFreeLoadRequest(void);
extern void UiTexture_PrepareDataAndQueueUploads(T *, s32, u32);
extern void *ItemIcon_GetPaletteData(void);
extern s32 UiTexture_GetPixelDataSize(T *);
extern u8 *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
T *ItemIcon_CreateTextureStrip(s32 name, u8 a, u8 c)
{
    T *t;
    T *q;
    E *e;
    s32 n;
    s32 sg;
    s32 m;
    u8 *buf;
    q = UiTexture_FindByName(name);
    if (q != 0) return q;
    t = UiTexture_ReserveCacheEntry(name);
    e = UiResource_GetFreeLoadRequest();
    e->f8 = 2;
    e->fa = 3;
    e->f14 = t;
    e->fc = c;
    t->f2 = 0x10;
    t->f4 = a << 4;
    t->f0 = 0x60;
    t->f6 = 3;
    t->f7 = a;
    t->f40 = ItemIcon_GetPaletteData();
    t->fc |= 0x40;
    t->fc &= ~4;
    n = UiTexture_GetPixelDataSize(t);
    m = n;
    sg = n < 0 ? 0 : (m = n, 1);
    buf = Mem_AllocFromHeap(5, m >= 0 ? m : -m, 2, sg);
    MI_CpuFill8(buf, 0, m);
    e->f4 = buf;
    UiTexture_PrepareDataAndQueueUploads(e->f14, (s32)buf, e->fc);
    t->f18 = e;
    return t;
}
