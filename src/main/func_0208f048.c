#include "types.h"
extern u16 *data_0212eea8;
BOOL func_0208f048(void)
{
    if (data_0212eea8 == 0) return 0;
    return *data_0212eea8 >= 2;
}
