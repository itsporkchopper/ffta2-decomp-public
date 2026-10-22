#include "types.h"

typedef struct S6 { u8 f : 1; u8 pad; u16 pad2; u16 v; } S6;
extern BOOL func_ov007_0213d4f4(u32 a, S6 *b);

BOOL func_ov007_0213e6b4(u32 a)
{
    S6 s;
    if (func_ov007_0213d4f4(a, &s) == 0) {
        return 0;
    }
    if (s.f == 0) {
        return 0;
    }
    return s.v == 0xffff;
}
