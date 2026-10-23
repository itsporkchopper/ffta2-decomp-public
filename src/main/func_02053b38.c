#include "types.h"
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
extern G data_021299e8;
extern const u8 data_0211c3c0[];
extern u8 *func_020a370c(const u8 *a);
extern s32 func_02053f8c(void);
extern s32 func_020a37dc(u8 *h, s32 a);
extern u16 *func_020a38e8(u8 *h, s32 a);
u8 *func_02053b38(void)
{
    u8 *h = func_020a370c(data_0211c3c0);
    s32 a = func_02053f8c();
    u32 b = *(u16 *)(h + 0x12);
    data_021299e8.list->f1c = a * b + func_020a37dc(h, 0);
    if (data_021299e8.list->f60 == 0) {
        u16 *s[2];
        s32 i;
        s[0] = func_020a38e8(h, 0);
        s[1] = func_020a38e8(h, 1);
        data_021299e8.list->fc = h[6];
        data_021299e8.list->f10 = h[0x10];
        data_021299e8.list->f14 = h[0x11];
        data_021299e8.list->f18 = *(u32 *)(h + 0x38);
        i = 0;
        goto cond;
    body:
        {
            u16 *p = s[i];
            s32 x, y, w, hh;
            if (p != 0) x = p[0]; else x = 0;
            x <<= 12;
            if (p != 0) y = p[1]; else y = 0;
            y <<= 12;
            if (p != 0) w = p[2]; else w = 0;
            w = x + (w << 12);
            if (p != 0) hh = p[3]; else hh = 0;
            hh = y + (hh << 12);
            data_021299e8.list->x[i].a = x;
            data_021299e8.list->y[i].a = y;
            data_021299e8.list->x[i].b = x;
            data_021299e8.list->y[i].b = hh;
            data_021299e8.list->x[i].c = w;
            data_021299e8.list->y[i].c = hh;
            data_021299e8.list->x[i].d = w;
            data_021299e8.list->y[i].d = y;
        }
        i++;
    cond:
        if (i < 2) goto body;
        data_021299e8.list->f60 = 1;
    }
    return (u8 *)data_021299e8.list + 0xc;
}
