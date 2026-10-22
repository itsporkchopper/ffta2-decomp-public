#include "types.h"

char *func_02014270(const char *s, const char *t)
{
    u32 c;
    u32 d;
    u32 e;
    const u8 *p;
    const u8 *q;
    const u8 *n;
    if (t == 0 || (c = *(u8 *)t) == 0) {
        return (char *)s;
    }
    d = *(u8 *)s;
    n = (const u8 *)s + 1;
    while (d != 0) {
        if (d == c) {
            p = (const u8 *)t + 1;
            q = n;
            do {
                d = *p++;
                e = *q++;
                if (e != d) {
                    break;
                }
            } while (e != 0);
            if (d == 0) {
                return (char *)(n - 1);
            }
        }
        d = *n++;
    }
    return 0;
}
