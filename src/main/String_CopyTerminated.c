#include "types.h"

extern u32 strlen(char *s);
extern void strncpy(char *d, char *s, u32 n);

void String_CopyTerminated(char *dst, char *src, u32 size)
{
    u32 copyLength;
    if (src == 0) {
        return;
    }
    copyLength = strlen(src);
    if (copyLength > size - 1) {
        copyLength = size - 1;
    }
    strncpy(dst, src, copyLength);
    dst[copyLength] = 0;
}
