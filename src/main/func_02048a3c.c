#include "types.h"
extern u16 *ItemData_GetRecord();
BOOL func_02048a3c(s32 x)
{
    if (x == 0 || *ItemData_GetRecord() == 0xe) {
        return 1;
    }
    return 0;
}
