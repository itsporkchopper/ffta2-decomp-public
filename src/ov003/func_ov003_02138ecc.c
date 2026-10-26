#include "types.h"

typedef struct { s16 x; s16 y; s16 w; s16 h; s8 d[1]; } Img;
typedef struct { u8 pad[0x10]; Img *img; } H;
typedef struct { u8 pad[0xc]; void (*cb)(s32); } Obj;
typedef struct { u8 pad[0x12]; u8 f; u8 pad2[5]; } Ent;
typedef struct { u8 pad[0x140]; Ent *t; } G;
extern G *data_ov003_0213f0a0;
extern const char data_ov003_0213f014[];
extern s32 func_020d0bf8(u16 a);
extern void func_02013f5c(void *buf, const char *fmt, s32 a);
extern H *func_0201fe48(void *buf, s32 a);
extern s32 func_02020000(H *h);
extern void func_0201ffe8(H *h);
extern void func_0201f188(void *p);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_propagation off
void func_ov003_02138ecc(Obj *obj, s8 *dst, s32 w, s32 start, s32 end, void *buf)
{
    goto test;
body:
    if (data_ov003_0213f0a0->t[start].f != 0 && func_020d0bf8(start + 0x6a) != 0) {
        H *h;
        Img *im;
        s32 half;
        s32 x;
        s8 *src;
        s32 y;
        func_02013f5c(buf, data_ov003_0213f014, start);
        h = func_0201fe48(buf, 6);
        im = h->img;
        for (;;) {
            if (func_02020000(h) != 0) {
                break;
            }
            obj->cb(1);
        }
        func_0201ffe8(h);
        half = w / 2;
        y = 0;
        src = im->d;
        goto ytest;
ybody:
        {
            s32 base;
            x = 0;
            base = half * (y + im->y) + im->x;
            goto xtest;
xbody:
            dst[base + x] = *src++;
            x++;
xtest:
            if (x < im->w) goto xbody;
        }
        y++;
ytest:
        if (y < im->h) goto ybody;
        func_0201f188(im);
    }
    start++;
test:
    if (start <= end) goto body;
}
