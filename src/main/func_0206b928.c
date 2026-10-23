#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0x3dd0]; s32 f3dd0; u8 pad2[0x9db8 - 0x3dd4]; u8 f9db8[0xc000 + 0x90c - 0x9db8]; Vt *vt; u8 pad3[0x30]; s32 *f940; } G;
extern G *func_020672ec(void);
extern void func_02009594(void *, s32, s32);
extern void func_02009650(void *, void *, s32);
extern void func_ov007_02135800(s32 *, u8 *, s32);
extern s32 func_020643e8(u8 *);
extern void func_0206e4c4(s32, s32, s32);
extern void func_020adca4(s32, s32);
extern s32 func_0205d828(u8 *, s32);
extern void func_0205cddc(u8 *, s32);
extern void func_020baa44(s32);
extern void func_020441e0(s32, u8 *, u8 *);
extern void func_020ba9f8(s32, u32, u32, s32);
extern s32 func_02059a0c(u8 *, s32);
extern void func_02059694(s32, s32);
extern void func_0205e974(s32, s32);
extern void func_0206e544(s32, u32, s32, s32);
extern void func_0206bcec(s32, s32);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
void func_0206b928(void)
{
    u32 fl[6];
    u8 b2[6];
    u8 pr[2];
    s32 i;
    s32 *g;
    s32 x1;
    s32 x3;
    s32 x4;
    s32 r;
    func_02009594(fl, 0, 0x18);
    func_ov007_02135800(func_020672ec()->f940 + 6, b2, 6);
    g = func_020672ec()->f940;
    i = 0;
    goto c1;
b1: x1 = g[i];
    if (x1 != 0 && x1 != *(s32 *)((u8 *)func_020672ec()->f940 + i * 4 + 0x18)) {
        func_0206e4c4(x1, 16, 1);
        func_020adca4(g[i], 0);
        fl[i] = 1;
    }
    i++;
c1: if ((u32)i < 6) goto b1;
    goto c2;
b2: func_020672ec()->vt->f(1);
c2: if (func_020672ec() == 0) r = 1; else r = func_020643e8(func_020672ec()->f9db8);
    if (r == 0) goto b2;
    g = func_020672ec()->f940;
    i = 0;
    goto c3;
b3: x3 = g[i];
    if (x3 != 0 && fl[i] != 0) {
        x3 = func_0205d828(func_020672ec()->f9db8, x3);
        func_0205cddc(func_020672ec()->f9db8, x3);
        func_020baa44(g[i]);
    }
    i++;
c3: if ((u32)i < 6) goto b3;
    g = func_020672ec()->f940 + 6;
    i = 0;
    goto c4;
b4: if (g[i] != 0 && (fl[i] != 0 || g[i] != func_020672ec()->f940[i])) {
        func_020441e0(i, &pr[1], &pr[0]);
        func_020ba9f8(g[i], pr[1], pr[0], 0);
        x4 = func_02059a0c(func_020672ec()->f9db8, g[i]);
        func_02059694(x4, 1);
        func_0205e974(x4, 0);
        func_0206e544(g[i], b2[i], i == 0, 1);
    }
    i++;
c4: if ((u32)i < 6) goto b4;
    func_0206bcec(1, 1);
    i = 0;
    goto c5;
b5: func_0206e4c4(*(s32 *)((u8 *)func_020672ec()->f940 + i * 4 + 0x18), 16, 0);
    i++;
c5: if ((u32)i < 6) goto b5;
    goto c6;
b6: func_020672ec()->vt->f(1);
c6: if (func_020672ec() == 0) r = 1; else r = func_020643e8(func_020672ec()->f9db8);
    if (r == 0) goto b6;
    {
        G *a = func_020672ec();
        G *b = func_020672ec();
        func_02009650(a->f940 + 6, b->f940, 0x18);
    }
}
