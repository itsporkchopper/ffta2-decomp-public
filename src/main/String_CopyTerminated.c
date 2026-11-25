#include "types.h"

extern u32 strlen(char *s);
extern void strncpy(char *d, char *s, u32 n);

void String_CopyTerminated(char *dst, char *src, u32 size)
{
    u32 n;
    if (src == 0) {
        return;
    }
    n = strlen(src);
    if (n > size - 1) {
        n = size - 1;
    }
    strncpy(dst, src, n);
    dst[n] = 0;
}
