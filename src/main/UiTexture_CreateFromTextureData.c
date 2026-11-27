#include "types.h"
typedef struct { u8 pad[0xc]; u16 fc; u8 pad2[0xa]; void *f18; } T;
typedef struct { s32 f0; s32 f4; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 pad[3]; s32 f10; T *f14; } E;
extern T *UiTexture_ReserveCacheEntry(s32);
extern E *UiResource_GetFreeLoadRequest(void);
extern void UiTexture_PrepareDataAndQueueUploads(T *, s32, u32);
T *UiTexture_CreateFromTextureData(s32 a, s32 b, u32 c) {
    T *t = UiTexture_ReserveCacheEntry(b);
    E *e = UiResource_GetFreeLoadRequest();
    e->f8 = 2;
    e->fa = 1;
    e->f14 = t;
    e->fc = c;
    UiTexture_PrepareDataAndQueueUploads(e->f14, a, c & 0xff);
    t->fc |= 8;
    t->f18 = e;
    return t;
}
