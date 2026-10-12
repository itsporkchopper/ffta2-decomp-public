#include "types.h"
typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u8 idx : 6;
} S;
typedef void (*Fn)(u32, u32, u32);
extern Fn data_0211a18c[];
extern void func_02007b7c(u32 a, u32 b);
void func_01ff94dc(S *s)
{
    Fn fn = data_0211a18c[s->idx];
    if (s->a != 0) {
        func_02007b7c(s->a, s->c);
    }
    fn(s->a, s->b, s->c);
}
