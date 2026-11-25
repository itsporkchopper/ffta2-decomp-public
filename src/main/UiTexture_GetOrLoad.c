#include "types.h"
typedef struct { u8 pad[0xc]; u16 fc; u8 pad2[0x2a]; s32 f38; } T;
typedef struct { s32 f0; s32 f4; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 pad[3]; s32 f10; T *f14; } E;
typedef struct { u8 pad[0x18]; void *f18; } T2;
extern T *UiTexture_FindByName(s32);
extern T *UiTexture_ReserveCacheEntry(s32);
extern s32 UiTexture_UsesLocalizedPath(s32);
extern s32 Language_GetResourceCode(void);
extern void OS_SPrintf(void *, const char *, ...);
extern E *UiResource_BeginFileLoadRequest(void *, s32);
extern s32 UiTexture_GetPixelHeapId(u32);
extern s32 GraphicsHeap_AllocTailById(s32, s32);
extern const char gUiTextureLoadLocalizedPathFmt[];
extern const char gUiTextureLoadSharedPathFmt[];
T *UiTexture_GetOrLoad(s32 a, s32 name, u32 c, s32 d) {
    u8 buf[0x80];
    T *t;
    E *e;
    t = UiTexture_FindByName(name);
    if (t != 0) {
        return t;
    }
    t = UiTexture_ReserveCacheEntry(name);
    if (UiTexture_UsesLocalizedPath(name) != 0) {
        OS_SPrintf(buf, gUiTextureLoadLocalizedPathFmt, Language_GetResourceCode(), name);
    } else {
        OS_SPrintf(buf, gUiTextureLoadSharedPathFmt, name);
    }
    e = UiResource_BeginFileLoadRequest(buf, 5);
    if (e == 0) {
        return 0;
    }
    e->fa = 1;
    e->f14 = t;
    e->fc = c;
    e->f10 = a;
    if (d > 0 && t->f38 == -1) {
        t->f38 = GraphicsHeap_AllocTailById(UiTexture_GetPixelHeapId(c), d);
    }
    t->fc |= 8;
    ((T2 *)t)->f18 = e;
    return t;
}
