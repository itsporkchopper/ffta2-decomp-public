#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct { u8 pad[0xc000 + 0x90c]; T *f90c; } S;
typedef struct { u8 pad[0x32]; u16 f32; u8 f34; u8 pad2[3]; void *f38; } A;
#pragma opt_propagation off
static inline BOOL lt(A *a) { return a->f32 < 0xff; }
extern void func_0206e100(void *);
extern void func_0206e6ac(void *, s32, s32, s32, s32);
extern s32 Battle_GetContext(void);
extern s32 func_020643e8(s32);
void func_02080e44(S *s, A *a)
{
    s32 r;
    if (lt(a)) {
        func_0206e100(a->f38);
        func_0206e6ac(a->f38, a->f32, a->f34, 2, 1);
    }
    do {
        s->f90c->f0c(1);
        if (Battle_GetContext() == 0) {
            r = 1;
        } else {
            r = func_020643e8(Battle_GetContext() + 0x9db8);
        }
    } while (r == 0);
}
#pragma opt_propagation reset
