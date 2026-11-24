#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } S;
extern s32 FileEntry_IsDone(u32 a);
void func_0204905c(u32 a, S *s)
{
    for (;;) {
        if (FileEntry_IsDone(a) != 0) return;
        s->f(1);
    }
}
