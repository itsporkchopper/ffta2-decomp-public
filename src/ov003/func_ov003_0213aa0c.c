#include "types.h"

typedef struct G { u8 pad[0x88ac]; s32 w88ac; s32 w88b0; } G;
typedef struct T { union { u16 h0; u8 b0; } u; u16 h2; u8 b4; u8 b5; u8 b6; u8 b7; u8 b8; u8 b9; u8 ba; u8 bb; u8 bc; u8 bd; u8 be; } T;
#define A T
#define B T
#define h0 u.h0
#define b0 u.b0
extern u8 *data_ov003_0213f0a0;
extern s32 func_020e8b6c(void);
extern B *func_020cb7a8(u32 a);
extern u32 func_020e89b4(u32 a);
extern u32 func_020d3a5c(void);
extern A *func_020cb6c4(u32 a);
extern s32 func_020d0bf8(u16 a);
extern s32 func_020cad30(u32 a);
extern s32 func_020d0c50(u16 a);
extern u8 *func_020cb738(u32 a);
extern u32 func_0201eb88(u32 a);
extern void func_ov003_0213a858(u32 a);

void func_ov003_0213aa0c(u32 a)
{
    s32 one;
    s32 t;
    s32 sc;
    B *r6;
    s32 pass;
    T *p;
    s32 idx;
    u32 lim;
    s32 found;
    if (func_020e8b6c() >= 6) return;
    r6 = func_020cb7a8(func_020e89b4(a));
    lim = func_020d3a5c();
    pass = 0;
    goto pcond;
pbody:
    {
        idx = 0;
        one = 1;
        goto icond;
ibody:
        {
            p = func_020cb6c4(idx);
            t = 1;
            if (p->h0 != 0 && p->h0 > lim) t = 0;
            if (p->h2 != 0 && func_020d0bf8(p->h2 + 0x2e0) == 0) t = 0;
            if (p->b4 != 0 && func_020cad30(p->b4) == 0) t = 0;
            if (p->h0 == 0 && p->h2 == 0 && p->b4 == 0) t = 0;
            if (t == 0) goto inext;
            sc = 0;
            if (a == 2) sc = p->b5;
            if (a == 5) sc = p->b6;
            found = 0;
            if (a == 9) sc = p->b7;
            if (a == 10) sc = p->b8;
            if (a == 0x11) sc = p->b9;
            for (t = 0; t < 8; t++) {
                p = func_020cb7a8(t);
                if (r6->b0 == p->bd) {
                    if (p->b8 != 0 && idx == func_020d0c50(p->b8 + 0xa9)) found = one;
                    if (p->b9 != 0 && idx == func_020d0c50(p->b9 + 0xa9)) found = 1;
                    if (p->ba != 0 && idx == func_020d0c50(p->ba + 0xa9)) found = 1;
                    if (p->bb != 0 && idx == func_020d0c50(p->bb + 0xa9)) found = 1;
                    if (p->bc != 0 && idx == func_020d0c50(p->bc + 0xa9)) found = 1;
                }
            }
            for (t = 0; t < 8; t++) {
                p = func_020cb7a8(t);
                if (r6->b0 == p->be) {
                    if (p->b8 != 0 && idx == func_020d0c50(p->b8 + 0xa9)) found = 1;
                    if (p->b9 != 0 && idx == func_020d0c50(p->b9 + 0xa9)) found = 1;
                    if (p->ba != 0 && idx == func_020d0c50(p->ba + 0xa9)) found = 1;
                    if (p->bb != 0 && idx == func_020d0c50(p->bb + 0xa9)) found = 1;
                    if (p->bc != 0 && idx == func_020d0c50(p->bc + 0xa9)) found = 1;
                }
            }
            if (found != 0) {
                sc += *func_020cb738(*(data_ov003_0213f0a0 + idx + 0x888a));
            }
            if (pass == 5 && sc > 0) sc = 100;
            if (sc == 0) goto inext;
            if (func_0201eb88(0) % 100 > (u32)sc) goto inext;
            func_ov003_0213a858(idx);
            if (func_020e8b6c() == 6) return;
            if (((G *)data_ov003_0213f0a0)->w88b0 == func_020e8b6c()) return;
            if (func_020e8b6c() >= ((G *)data_ov003_0213f0a0)->w88ac) return;
inext:
            idx++;
        }
icond:
        if (idx < 0x20) goto ibody;
    }
    pass++;
pcond:
    if (pass < 6) goto pbody;
}
