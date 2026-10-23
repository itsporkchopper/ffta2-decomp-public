#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; } F;
s32 func_020f2288(F *p)
{
    switch (p->f) {
    case 2: case 3:
        return 1;
    }
    return 0;
}
