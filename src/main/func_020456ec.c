#include "types.h"
typedef struct { u8 p0[0x20]; u32 pad:7; u32 f:1; } S;
extern S *func_020cb068(void);
BOOL func_020456ec(void) {
    return func_020cb068()->f != 0;
}
