#include "types.h"
typedef struct { u8 p[0x18]; u8 f18; } L;
extern void func_020f5b00(void *, L *);
extern s32 func_020f516c(void *);
s32 func_020fbf80(void *a)
{
    L l;
    func_020f5b00(a, &l);
    switch (l.f18) { case 2: case 3: return func_020f516c(a); } return 0;}