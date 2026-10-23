#include "types.h"

extern u32 func_020b4e18(void *r, s32 id);

static inline BOOL isz(void *r)
{
    return func_020b4e18(r, 6) == 0;
}

BOOL func_020b5110(void *r)
{
    if (isz(r)) {
        return 0;
    }
    switch (func_020b4e18(r, 6)) {
    case 0x9d: case 0x9e: case 0x9f: case 0xa0: case 0xa1: case 0xa2:
        return 1;
    }
    return 0;
}
