#include "types.h"

typedef struct { u32 a, b; } S;

extern BOOL func_0200c330(S *);
extern BOOL func_0200c3b8(u32, S);

BOOL func_0200c428(u32 o)
{
    S s;
    if (func_0200c330(&s)) {
        if (func_0200c3b8(o, s)) {
            return 1;
        }
    }
    return 0;
}
