#include "types.h"

extern u32 strlen(char *buf);
extern void strncpy(char *dst, char *src, u32 n);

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
