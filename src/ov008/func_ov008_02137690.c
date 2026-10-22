#include "types.h"

typedef struct { u16 v[9]; s8 idx; } T;
extern T data_ov008_02139b60;

u32 func_ov008_02137690(void)
{
    return data_ov008_02139b60.v[data_ov008_02139b60.idx] != 0;
}
