#include "types.h"
typedef struct { u8 p0[0xf]; u8 b; } S;
extern S *func_020cb068(void);
BOOL func_02045748(void) {
    return func_020cb068()->b == 10;
}
