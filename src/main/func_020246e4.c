#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 a;
    u32 b;
    u32 c;
    u32 w18;
    u32 w1c;
    u8 d;
    u8 e;
    u8 pad22[2];
    u32 f;
    u32 pad28[2];
} Req;

extern void func_02009594(void *, u32, u32);
extern void func_020304b8(u32);
extern void func_020304c8(void);
extern u32 func_0202443c(Req *);

u32 func_020246e4(u32 a, u32 b, u32 c, u8 d, u8 e, u32 f)
{
    Req r;
    u32 res;

    func_02009594(&r, 0, 0x30);
    r.a = a;
    r.b = b;
    r.c = c;
    r.d = d;
    r.e = e;
    r.f = f;
    func_020304b8(5);
    res = func_0202443c(&r);
    func_020304c8();
    return res;
}
