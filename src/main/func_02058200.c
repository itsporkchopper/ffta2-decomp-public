#include "types.h"

extern u32 func_02048e3c(u16);

u32 func_02058200(u32 v)
{
    switch (v) {
    case 0: case 1: case 2: case 3: case 4: case 5:
    case 0x11:
        return 1;
    }
    return func_02048e3c(v);
}
