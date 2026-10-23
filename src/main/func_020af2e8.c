#include "types.h"
typedef struct { u8 pad[0x280]; u8 f280[0x20]; u8 f2a0[0x40]; u32 f2e0; u32 f2e4; u32 f2e8; u32 f2ec; u8 f2f0; u8 pad2[3]; } E;
typedef struct { u8 pad[0x90]; E e[0x18]; } W;
extern W *data_0213050c;
extern struct { u32 pad[5]; u32 f14; u32 pad2; u32 f1c; } data_02130174;
extern struct { u32 pad[0x15]; u32 f54; } data_0211d2ac;
extern void func_020a8748(void);
extern s32 func_020bb9e0(u32, u32, u32 *, u32);
extern u32 func_020a5524(u32, u32 *, u32 *, u32);
extern s32 func_020a5778(u32 *, u8 *, u32, u32);
extern u32 func_020a5b6c(u32);
extern void func_02009650(void *, void *, u32);
extern void func_020a57e0(E *, u32 *, u32, u32);
extern void func_020a5c04(u32);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 func_020af2e8(void)
{
    u32 buf[6];
    s32 i;
    s32 n;
    s32 ok;
    E *e;
    ok = 1;
    if (data_02130174.f14 != 6) {
        return 0;
    }
    if (data_0211d2ac.f54 != 0) {
        data_0211d2ac.f54 = 0;
        func_020a8748();
        n = func_020bb9e0(8, 0, buf, 6);
        i = 0;
        goto c1;
    b1:
        e = &data_0213050c->e[i];
        e->f2e0 = buf[i];
        e->f2ec = func_020a5524(e->f2e0, &e->f2e4, &e->f2e8, 0);
        i++;
    c1:
        if (i < n) goto b1;
    }
    if (data_0213050c != 0) {
        i = 0;
        goto c2;
    b2:
        {
            u32 t;
            e = &data_0213050c->e[i];
            if (e->f2e4 != 0) {
                if (func_020a5778(&e->f2e4, e->f280, 0, e->f2ec) != 0) {
                    t = func_020a5b6c(e->f2e0);
                    func_02009650(e->f280, e->f2a0, 0x20);
                    e->f2f0 = 0;
                    func_020a57e0(e, &e->f2ec, 0, 1);
                    if (t != 0) {
                        func_020a5c04(t);
                    }
                } else {
                    ok = 0;
                }
            }
        }
        i++;
    c2:
        if (i < 0x18) goto b2;
    }
    if (ok != 0) {
        data_02130174.f14 = 7;
        data_0211d2ac.f54 = 1;
        data_02130174.f1c = 1;
    }
    return ok;
}
