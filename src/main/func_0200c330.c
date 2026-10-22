#include "types.h"

typedef struct { u32 f[18]; } B;

extern void func_0200c148(B *);
extern u32 func_0200c170(B *, u32, u32, u32);

BOOL func_0200c330(u32 a, u32 b)
{
    B x;
    func_0200c148(&x);
    return func_0200c170(&x, b, a, 0) != 0;
}
