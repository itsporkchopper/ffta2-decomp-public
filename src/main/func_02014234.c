#include "types.h"

char *func_02014234(const char *s, s32 c)
{
    s32 ch;
    char want = c;
    ch = *s++;
    while (ch != 0) {
        if (ch == want) {
            return (char *)(s - 1);
        }
        ch = *s++;
    }
    if (want != 0) {
        return 0;
    }
    return (char *)(s - 1);
}
