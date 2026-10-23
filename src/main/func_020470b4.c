#include "types.h"
typedef struct { u8 p0[0xb]; u8 b; } S;
extern S *func_020cb068(void);
BOOL func_020470b4(void) { return func_020cb068()->b == 0x12; }
