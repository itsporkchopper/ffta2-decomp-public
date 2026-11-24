#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct En { u8 type; u8 pad[3]; u32 p; } En;
typedef struct L { u32 w0; u32 w1; u32 w2; } L;
typedef struct S { u8 n; u8 pad[3]; En *a; u32 cb; u32 d; } S;

extern const L data_0211b17c;
extern u32 func_020a3b14(u32 p);
extern u32 UiTexture_FindByName(u32 p);
extern u32 func_020a3f2c();
extern u32 MsgGroup_GetLoadState(u32 p);
extern u32 Sound_HasCommonBank(u32 p);
extern s32 func_020e19a0(u32 p, u32 *buf, u32 n);
extern void UiObj_CallHandler(u32 cb, L *l);
extern u32 UiObj_Create(u32 a, u32 sz, void *fn, L *l);
extern void func_020e40bc();

u32 func_020e4b98(En *a, s32 n, u32 cb, u32 d)
{
    u32 buf[20];
    S s;
    L loc;
    s32 ok;
    s32 i;
    s32 j;
    u8 cnt;
    s32 m;
    loc = data_0211b17c;
    loc.w1 = d;
    if (a == 0 || n == 0) {
        if (cb != 0) UiObj_CallHandler(cb, &loc);
        return 0;
    }
    i = cnt = 0;
    goto c1;
b1:
    switch (a[i].type) { case 0xf: cnt = cnt + func_020a3b14(a[i].p); break; default: cnt = cnt + 1; }
    i++;
c1:
    if (i < n) goto b1;
    ok = i = 0;
    goto c2;
b2:
    switch (a[i].type) {
    case 2:
        if (UiTexture_FindByName(a[i].p) == 0) goto fail;
        switch (func_020a3f2c()) { case 0: goto fail; }
        goto next;
    case 3: {
        u32 r = MsgGroup_GetLoadState(a[i].p);
        if (r == 0 || r == 1) goto fail;
        switch (r) { case 2: goto next; }
        goto fail;
    }
    case 9:
        switch (Sound_HasCommonBank(a[i].p)) { case 0: goto fail; }
        goto next;
    case 15:
        m = func_020e19a0(a[i].p, buf, 0x14);
        j = 0;
        goto jc;
    jb:
        if (UiTexture_FindByName(buf[j]) == 0) goto jd;
        if (func_020a3f2c() == 0) goto jd;
        j++;
    jc:
        if (j < m) goto jb;
    jd:
        if (j == m) goto next;
        goto fail;
    case 16:
        goto next;
    case 0: case 1: case 4: case 5: case 6: case 7: case 8: case 10: case 11: case 12: case 13: case 14:
    default:
        goto fail;
    }
fail:
    ok = 1;
    goto done;
next:
    i++;
c2:
    if (i < n) goto b2;
done:
    if (ok == 0) {
        if (cb != 0) UiObj_CallHandler(cb, &loc);
        return 0;
    }
    s.n = n;
    s.a = a;
    s.cb = cb;
    s.d = d;
    loc.w0 = 1;
    loc.w1 = (u32)&s;
    {
        u32 sz = 0x94;
        return UiObj_Create(0, sz + cnt * 16, func_020e40bc, &loc);
    }
}
