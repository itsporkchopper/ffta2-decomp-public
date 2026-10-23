#include "types.h"
extern u32 func_020b4e18(u32, u32);
extern u32 func_020bd280();
extern u32 func_020ba970();
extern u32 func_020b98a0();
extern void func_02009594();
extern void func_020b9360();
extern void func_020b96c0();
extern u32 func_020b59a8();
extern void func_020ba9f8();
typedef struct { u8 f0, f1; u8 p[12]; u16 fe; u8 rest[12]; } Q;
typedef struct { Q q; u8 f1c, f1d, f1e, f1f, f20; } S;
static inline BOOL z6(u32 a) { return func_020b4e18(a, 6) == 0; }
static inline BOOL m8(u32 a, u32 m) { return (func_020b4e18(a, 8) & m) != 0; }
u32 func_02093ea4(S *a)
{
    u32 h;
    s32 f;
    s32 i;
    s32 found;
    u32 s4;
    Q l;
    h = 0;
    f = h;
    if (a == 0) return 0;
    s4 = a->f1e;
    switch (a->f1f) {
    case 0:
        if (a->q.f0 == 0) {
            found = 0;
            h = func_020bd280();
            i = 0;
            goto c1;
        b1:
            if (!z6(h)) {
                if (!m8(h, 8)) {
                    if (!m8(h, 0x200)) {
                        if (func_020b4e18(h, 4) == 0) {
                            if (a->q.f1 == func_020b4e18(h, 6)) {
                                found = 1;
                                goto d1;
                            }
                        }
                    }
                }
            }
            i++;
            h += 0x11c;
        c1:
            if (i < 0x18) goto b1;
        d1:
            if (found != 0) goto end;
            f = 1;
            goto l1;
        } else {
            h = func_020ba970(a);
            if (h == 0) return 0;
            goto end;
        }
    case 1:
    case 2:
    case 3:
    l1:
        h = func_020b98a0(1);
        if (h == 0) return 0;
    l2:
        func_02009594(&l, 0, 0x1c);
        l = a->q;
        l.fe |= 0x10;
        func_020b9360(h, &l);
        if (m8(h, 1) || m8(h, 4)) func_020b96c0(h, 1);
        if (f != 0) func_020b96c0(h, 1);
        break;
    case 4:
        if (func_020b59a8(h, a->q.f1, 0x8d) != 0) {
            s4 = h;
            goto l1;
        }
        h = func_020b98a0(2);
        if (h == 0) return 0;
        func_02009594(&l, f, 0x1c);
        l = a->q;
        l.fe |= 0x40;
        s4 = 0;
        func_020b9360(h, &l);
        break;
    default:
        break;
    }
end:
    *(u8 *)(h + 8) = a->f20;
    func_020ba9f8(h, a->f1c, a->f1d, s4);
    return h;
}
