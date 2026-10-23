#include "types.h"

extern u32 func_020b4e18(void *r, s32 id);

static inline BOOL isz(void *r)
{
    return func_020b4e18(r, 6) == 0;
}

BOOL func_020b5060(void *r)
{
    if (isz(r)) {
        return 0;
    }
    switch (func_020b4e18(r, 6)) {
    case 0x5c: case 0x5d: case 0x5e: case 0x5f: case 0x60: case 0x61:
        return 1;
    }
    return 0;
}
