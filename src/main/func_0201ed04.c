#include "types.h"

extern u32 func_02013fbc(char *s);
extern void func_020140a0(char *d, char *s, u32 n);

void func_0201ed04(char *dst, char *src, u32 size)
{
    u32 n;
    if (src == 0) {
        return;
    }
    n = func_02013fbc(src);
    if (n > size - 1) {
        n = size - 1;
    }
    func_020140a0(dst, src, n);
    dst[n] = 0;
}
