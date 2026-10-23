#include "types.h"
extern u16 *func_020cb3bc();
BOOL func_02048a3c(s32 x)
{
    if (x == 0 || *func_020cb3bc() == 0xe) {
        return 1;
    }
    return 0;
}
