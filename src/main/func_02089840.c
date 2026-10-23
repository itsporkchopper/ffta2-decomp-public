#include "types.h"

typedef struct S { u32 f0; u16 h4; s8 b6; u8 pad7; u8 d[0x1600]; } S;

extern s8 func_0201eb88(u32);
extern void func_02009650(u32 a, u8 *b, u32 n);
extern u32 func_0210d568(S *s, u32 n);
extern void func_0210cf6c(s32 v);
extern u8 func_0210cf7c(void);

void func_02089840(S *s, u32 src)
{
    u32 i;
    u8 *d;
    s->f0 = 0;
    s->h4 = 2;
    s->b6 = func_0201eb88(0);
    func_02009650(src, s->d, 0x1600);
    s->f0 = func_0210d568(s, 0x1608);
    func_0210cf6c(s->b6);
    d = s->d;
    i = 0;
    goto cond;
body:
    d[i] = d[i] + func_0210cf7c();
    i++;
cond:
    if (i < 0x1600) goto body;
}
