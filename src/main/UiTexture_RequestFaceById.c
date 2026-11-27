#include "types.h"
typedef struct { u8 pad[0xc]; u16 fc; u8 pad2[0xa]; void *f18; } T;
typedef struct { u8 pad[0xa]; u8 fa; u8 pad1; u8 fc; u8 pad2[7]; T *f14; } O;
extern struct { u32 pad[3]; void *f; } gUiMenuColorCount;
extern char gFaceTextureLoadNameFmt[], gFacePakPath[];
extern void OS_SPrintf(void *buf, void *fmt, void *n);
extern O *UiResource_BeginPackedFileLoadRequest(void *a, void *b, void *c, u32 d);
extern T *UiTexture_ReserveCacheEntry(u8 *s);
T *UiTexture_RequestFaceById(void *p, s32 flag)
{
    u8 buf[0x10];
    O *o;
    T *t;
    if (p == 0) return 0;
    OS_SPrintf(buf, gFaceTextureLoadNameFmt, p);
    o = UiResource_BeginPackedFileLoadRequest(gUiMenuColorCount.f, gFacePakPath, p, 5);
    if (o == 0) return 0;
    t = UiTexture_ReserveCacheEntry(buf);
    o->fa = 1;
    o->f14 = t;
    o->fc = 3;
    t->fc |= 0x20;
    if (flag != 0) t->fc |= 0x100;
    t->f18 = o;
    return t;
}
