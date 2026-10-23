#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;
typedef struct F { u32 lo : 12; s32 f : 1; u32 rest : 19; } F;

extern F *func_020bca7c(void);
extern void func_02009594(void *p, u32 v, u32 n);
extern u32 func_02096a58(u32 a);
extern void func_020dfa44(u32 *p);
extern s32 func_020dfa9c(void);

s32 func_02089df4(T *t)
{
    u32 b[2];
    if (func_020bca7c()->f == 0) return 0;
    func_02009594(b, 0, 8);
    b[0] = func_02096a58(3);
    func_020dfa44(b);
    for (;;) {
        if (func_020dfa9c() != 0) break;
        t->f0c(1);
    }
    return 0;
}
