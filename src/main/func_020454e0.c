#include "types.h"
typedef struct { u8 p0[0xb]; u8 b; } S;
extern S *func_020cb068(void);
BOOL func_020454e0(void) {
    switch (func_020cb068()->b) {
    case 1: case 2: case 6: case 9: case 10: case 0x10: case 0x11:
        return 1;
    default:
        return 0;
    }
}
