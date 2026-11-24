#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; } G;
extern const char data_0211c6c4[];
extern void func_01ff9218(void *, const char *, ...);
extern G *Battle_GetContext(void);
extern void func_0209c274(u32);
extern s32 func_0209c640(void);
s32 func_0206c640(void *s)
{
    s32 a;
    func_01ff9218(s, data_0211c6c4, &a);
    func_0209c274((u8)a);
    goto cond;
body:
    Battle_GetContext()->vt->f(1);
cond:
    if (func_0209c640() == 0) goto body;
    return 2;
}
