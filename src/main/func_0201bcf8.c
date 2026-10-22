#include "types.h"
typedef struct S { u8 pad[0x24]; s32 f24_0 : 1; s32 f24_1 : 1; u8 pad2[0x18]; s32 f40; u32 f44; } S;
extern void func_02009b4c(u32 a, u32 b, u32 c, u32 d);
extern void func_0200ea94(void *p);
extern void func_0200eaac(void *p);
extern u32 func_0200a2e4(void);
extern void func_0200a0bc(u32 a);
extern void func_0200a278(u32 a);
extern void func_0201bd6c(S *s);
void func_0201bcf8(S *s)
{
    if (s->f24_1) {
        u32 r;
        func_02009b4c(s->f44, 0, 1 << s->f40, 0);
        func_0200ea94((u8 *)s + 8);
        func_0200eaac((u8 *)s + 0x14);
        s->f24_1 = 0;
        r = func_0200a2e4();
        func_0200a0bc(1);
        func_0200a278(r);
    }
    func_0201bd6c(s);
}
