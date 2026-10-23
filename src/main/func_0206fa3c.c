#include "types.h"
extern u8 *func_020672ec(void);
extern void func_020c28e8(void);
extern void func_0209247c(void);
extern void func_0206f4f4(void *m);
extern void func_02009594(void *p, s32 v, s32 n);
extern s32 func_0203b6cc(void *h);
extern void func_0206d8f4(s32 a);
extern s32 func_0201fa04(void);
extern s32 func_0201fe38(void *a);
extern s32 func_0201fea0(s32 a);
extern void func_0201ff60(s32 a, void *b, s32 c);
extern s32 func_02020000(s32 a);
extern void func_0201ffe8(s32 a);
extern void func_0203a788(void *a, void *b, s32 c, void *d);
extern void func_0203a97c(void *a, void *b, s32 c);
extern void func_0206f810(void);
extern void func_0206c69c(void);
extern u8 data_0211c7a4[];
typedef struct { u8 pad[0xc]; void (*cb)(s32); } M;
typedef struct { u8 pad[0x2c4]; void *f2c4; u8 pad2[8]; u32 *f2d0; void *f2d4; } H;
#define HH (*(H **)(func_020672ec() + 0xc910))
void func_0206fa3c(M *m)
{
    u8 buf[0x218];
    s32 r;
    u8 *b;
    void *r4;
    s32 r7;
    func_020c28e8();
    func_0209247c();
    func_0206f4f4(m);
    func_02009594(buf, 0, 0x218);
    for (;;) {
        if (func_020672ec() == 0) break;
        HH->f2d0 = (u32 *)buf;
        *(M **)buf = m;
        r = func_0203b6cc(HH);
        if (r == 0) break;
        if (r == 3) {
            b = func_020672ec();
            *(u8 *)(b + 0xc93c) = *(s8 *)(b + 0xc93c) + 1;
            func_0206d8f4(0);
            for (;;) { if (func_0201fa04() > 0) break; m->cb(1); }
            r4 = HH->f2c4;
            r7 = func_0201fe38(HH->f2d4);
            func_0201ff60(r7, r4, func_0201fea0(r7));
            for (;;) { if (func_02020000(r7) != 0) break; m->cb(1); }
            func_0201ffe8(r7);
            func_02009594(HH, 0, 0x2dc);
            func_0203a788(HH, r4, 0x400, func_0206c69c);
            func_0203a97c(HH, data_0211c7a4, 0);
            b = func_020672ec();
            *(u8 *)(b + 0xc93c) = *(s8 *)(b + 0xc93c) - 1;
        }
        m->cb(1);
    }
    func_0206f810();
}
