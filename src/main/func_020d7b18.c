#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211dc18[];
extern void func_0206e018(void *, u8 *, u8 *);
extern s32 func_02045f50(void *, void *, u16, u16, s32, u8, u8, s32, s32);
extern void *func_020427d8(u32);
extern void func_0201f188(void *);
typedef struct { u8 pad[0x10]; s8 f10, f11; u8 pad2[10]; u32 f1c; u8 pad3[0xe]; u16 f2e; u8 pad4[6]; void *f38; } Q;
typedef struct { u8 pad[8]; Q *f8; } W;
typedef struct { u8 pad[0x208]; s32 f208; u8 pad2[0xc4]; W *f2d0; } S;
s32 func_020d7b18(S *s)
{
    s32 a, b, c;
    u8 u1, u0;
    u8 v1, v0;
    W *w = s->f2d0;
    func_01ff9218(s, data_0211dc18, &a, &b, &c);
    if (a < 0) {
        Q *q;
        func_0206e018(w->f8->f38, &u1, &u0);
        q = w->f8;
        s->f208 = func_02045f50(0, q->f38, q->f2e, q->f1c, 1, u1, u0, q->f10, q->f11);
    } else {
        Q *q;
        s32 n;
        u8 *buf;
        s->f208 = 1;
        func_0206e018(w->f8->f38, &v1, &v0);
        q = w->f8;
        n = func_02045f50(0, q->f38, q->f2e, q->f1c, 1, v1, v0, q->f10, q->f11);
        if (n == 0) {
            s->f208 = 0;
        } else {
            buf = func_020427d8(n * 2);
            q = w->f8;
            n = func_02045f50(buf, q->f38, q->f2e, q->f1c, 1, v1, v0, q->f10, q->f11);
            if (a >= n) {
                n = 0;
            } else {
                n = 1;
                *(s32 *)b = ((u8 (*)[2])buf)[a][0];
                *(s32 *)c = ((u8 (*)[2])buf)[a][1];
            }
            s->f208 = n;
            func_0201f188(buf);
        }
    }
    return 2;
}
