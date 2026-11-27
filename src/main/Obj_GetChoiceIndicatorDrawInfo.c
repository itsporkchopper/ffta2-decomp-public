#include "types.h"
#pragma opt_common_subs off
typedef struct { u32 a, b, c, d; } Q;
typedef struct {
    u8 p0[0xc];
    u32 fc, f10, f14, f18, f1c;
    Q x[2];
    Q y[2];
    u8 p1[0x60 - 0x60];
    u32 f60 : 1;
} L;
typedef struct { u32 f0; L *list; void *cur; } G;
typedef struct { u8 p0[6]; u8 f6; u8 p1[0x12 - 7 - 0]; u16 f12; } H;
extern G gObjManager;
extern const u8 gObjChoiceIndicatorTextureNameStorage[];
extern u8 *UiTexture_FindByName(const u8 *a);
extern s32 Obj_GetWindowPaletteIndex(void);
extern s32 UiTexture_GetPaletteAddress(u8 *h, s32 a);
extern u16 *UiTexture_GetRect(u8 *h, s32 a);
u8 *Obj_GetChoiceIndicatorDrawInfo(void)
{
    u8 *h;
    s32 a;
    u32 b;
    u16 *s[2];
    s32 i;
    u16 *p;
    s32 w;
    s32 hh;
    h = UiTexture_FindByName(gObjChoiceIndicatorTextureNameStorage);
    a = Obj_GetWindowPaletteIndex();
    b = *(u16 *)(h + 0x12);
    gObjManager.list->f1c = a * b + UiTexture_GetPaletteAddress(h, 0);
    if (gObjManager.list->f60 == 0) {
        s[0] = UiTexture_GetRect(h, 0);
        s[1] = UiTexture_GetRect(h, 1);
        gObjManager.list->fc = h[6];
        gObjManager.list->f10 = h[0x10];
        gObjManager.list->f14 = h[0x11];
        gObjManager.list->f18 = *(u32 *)(h + 0x38);
        i = 0;
        goto cond;
    body:
        p = s[i];
        a = (p ? p[0] : 0) << 12;
        b = (p ? p[1] : 0) << 12;
        w = p ? p[2] : 0;
        hh = p ? p[3] : 0;
        hh = b + (hh << 12);
        w = a + (w << 12);
        gObjManager.list->x[i].a = a;
        gObjManager.list->y[i].a = b;
        gObjManager.list->x[i].b = a;
        gObjManager.list->y[i].b = hh;
        gObjManager.list->x[i].c = w;
        gObjManager.list->y[i].c = hh;
        gObjManager.list->x[i].d = w;
        gObjManager.list->y[i].d = b;
        i++;
    cond:
        if (i < 2) goto body;
        gObjManager.list->f60 = 1;
    }
    return (u8 *)gObjManager.list + 0xc;
}
