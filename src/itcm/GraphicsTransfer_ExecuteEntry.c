#include "types.h"
typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u8 idx : 6;
} S;
typedef void (*Fn)(u32, u32, u32);
extern Fn data_0211a18c[];
extern void DC_FlushRange(u32 a, u32 b);
void GraphicsTransfer_ExecuteEntry(S *s)
{
    Fn fn = data_0211a18c[s->idx];
    if (s->a != 0) {
        DC_FlushRange(s->a, s->c);
    }
    fn(s->a, s->b, s->c);
}
