#include "types.h"
extern u32 data_02128f4c;
extern u8 data_02128f50[];
u8 *Graphics_GetProjectionMatrixStorage(void)
{
    data_02128f4c = 1;
    return data_02128f50;
}
