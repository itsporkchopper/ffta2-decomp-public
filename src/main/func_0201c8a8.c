#include "types.h"

typedef struct { u32 n : 24; u32 fl : 8; } W;

extern W *func_0201c26c(u32 a);
extern u32 func_0201c454(u32 a);
extern u32 func_0201cb18(u32 a, u32 b, u32 c);
extern u32 func_0201caac(u32 a, u32 b, u32 c);

u32 func_0201c8a8(u32 a, u32 flags, u32 b, u32 c, u32 *out)
{
    W *w = func_0201c26c(a);
    u32 r;
    if (w == 0) {
        return 5;
    }
    if (flags & 4) {
        if (w->fl & 1) {
            r = func_0201cb18(w->n, b, c);
        } else {
            r = func_0201caac(w->n, b, c);
        }
        if (r == 0) {
            return 9;
        }
    } else {
        r = func_0201c454(w->n);
    }
    if (out != 0) {
        *out = r;
    }
    return 0;
}
