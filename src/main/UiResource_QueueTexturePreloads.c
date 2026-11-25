#include "types.h"
#pragma opt_lifetimes off
typedef struct { u8 pad[0xc]; u16 fc; } T;
typedef struct { u8 pad[0xa]; u8 fa; } Q;
typedef struct { u8 pad[0x10]; Q *f10; } E;
extern s32 UiResource_GetTextureNameCount(u8 *);
extern s32 UiResource_GetTextureNameEntry(u8 *, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern T *UiTexture_FindByName(s32);
extern s32 func_020a3754(s32);
extern s32 UiTexture_GetPixelHeapId(u32);
extern s32 GraphicsHeap_GetFreeSizeById(s32);
extern T *UiTexture_GetOrLoad(s32, s32, u32, s32);
void UiResource_QueueTexturePreloads(u8 *o, u8 *list, E *e) {
    s32 buf[20];
    s32 len;
    s32 k;
    u32 c;
    Q *q;
    s32 id;
    s32 n;
    s32 i;
    T *t;
    n = UiResource_GetTextureNameCount(o);
    q = e->f10;
    if (n == 0) {
        return;
    }
    MI_CpuFill8(buf, 0, 0x50);
    i = 0;
    goto c1;
b1:
    buf[i] = UiResource_GetTextureNameEntry(o, i) + 1;
    i++;
c1:
    if (i < n) goto b1;
    i = 1;
    goto c2;
b2:
    c = list[i];
    if (c == 0) {
        return;
    }
    k = 0;
    goto c3;
b3:
    id = buf[k];
    if (UiTexture_FindByName(id) != 0) goto next;
    len = func_020a3754(id);
    if (GraphicsHeap_GetFreeSizeById(UiTexture_GetPixelHeapId(c)) < len) goto next;
    t = UiTexture_GetOrLoad(0, id, c, len);
    t->fc |= 0x80;
    o[2] = 0x80;
    if (q != 0) {
        q->fa++;
    }
next:
    k++;
c3:
    if (k < n) goto b3;
    i++;
c2:
    if (i < 4) goto b2;
}
