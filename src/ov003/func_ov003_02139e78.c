#include "types.h"

typedef struct P { u8 pad[0x9c]; u8 f0 : 1; } P;
typedef struct G { u8 pad0[0x8391]; s8 b8391; s8 b8392; s8 b8393; } G;
extern G *data_ov003_0213f0a0;
extern P *func_020e89a0(void);
extern u32 func_02100c70(void);
extern void func_ov003_02136d40(u32 *a, u32 b);
extern void func_ov003_02136da8(u32 *a, u32 b);
extern void func_ov003_02133630(u32 a);
extern void func_ov003_02133760(u32 a);
extern void func_ov003_02133740(u32 a);
extern void func_ov003_0213366c(u32 a);
extern void func_ov003_021337b4(void);
extern s32 func_02100d28(u32 *a);
extern u32 func_020d0c50(u32 a);
extern u32 func_020ef450(void);
extern void func_ov003_0213861c(void);
extern void func_020d0c20(u32 a, u32 b);
extern s32 func_02091f4c(s32 a);
extern s32 func_020d3b40(void);
extern void func_02091ba8(void);
extern s32 func_02091bfc(void);
extern void func_020cab04(u32 *a, u32 b);
extern void func_020caa84(u32 *a, u32 b);
extern void func_ov003_02139d40(u32 *a);
extern s32 func_02100c54(void);

u32 func_ov003_02139e78(u32 *a, s32 b, s32 c)
{
    s8 saved = data_ov003_0213f0a0->b8391;
    u32 ret = 0;
    P *p;
    u32 r;
    s32 t;
    u32 bit;
    p = func_020e89a0();
    r = func_02100c70();
    if (r != 0) {
        bit = r & 1;
        if (bit != 0) func_ov003_02136d40(a, 0x1e);
        func_ov003_02133630(0);
        func_ov003_02133760(1);
        data_ov003_0213f0a0->b8392 = 0;
        data_ov003_0213f0a0->b8391 = 0;
        func_ov003_02133740(0);
        if (data_ov003_0213f0a0->b8393 != 0) {
            func_ov003_0213366c(0);
            func_ov003_021337b4();
        }
        func_ov003_02133630(0);
        if (func_02100d28(a) == 1) {
            if (bit != 0) func_ov003_02136da8(a, 0x26);
            func_ov003_02133630(1);
            data_ov003_0213f0a0->b8391 = saved;
            if (saved != 0) func_ov003_02133740(1);
            func_ov003_02133630(1);
            if (p->f0 != 0) {
                if (func_020d0c50(0xc3) != func_020ef450()) func_ov003_02133630(0);
            } else {
                if (func_020d0c50(0xc3) == func_020ef450()) func_ov003_02133630(0);
            }
            if (data_ov003_0213f0a0->b8393 != 0) func_ov003_0213861c();
        }
    }
    if (b != 0xc) {
        func_020d0c20(0x2c, 0);
        c = func_02091f4c(b);
    }
    if (c > 0) {
        func_ov003_02133760(1);
        data_ov003_0213f0a0->b8392 = 0;
        data_ov003_0213f0a0->b8391 = 0;
        func_ov003_02133740(0);
        func_ov003_02133630(0);
        t = func_020d3b40();
        if (t == 4) {
            func_02091ba8();
            do { ((void (*)(u32))a[3])(1); } while (func_02091bfc() != 0);
            t = func_020d3b40();
            if (t == 4) {
                ret = 1;
                goto after;
            }
        } else if (t == 9) {
            func_02091ba8();
            do { ((void (*)(u32))a[3])(1); } while (func_02091bfc() != 0);
            func_020cab04(a, 1);
            func_020caa84(a, 9);
            goto after;
        }
        func_ov003_02139d40(a);
        func_020cab04(a, 1);
        if (t != 3) func_020d0c20(0x7c2, 1);
        func_020caa84(a, t);
after:
        if ((ret & 1) != 0) {
            if (func_02100c54() == 1) {
                func_ov003_02136d40(a, 0x1e);
                if (func_02100d28(a) == 1) func_ov003_02136da8(a, 0x26);
            }
        }
        data_ov003_0213f0a0->b8391 = saved;
        if (saved != 0) func_ov003_02133740(1);
        func_ov003_02133630(1);
    }
    return ret;
}
