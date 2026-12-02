#include "types.h"
extern u8 *MenuWidget_GetMessageImageOrderStorage(u32 i);
u8 MenuWidget_GetMessageImageOrder(u32 i)
{
    return *MenuWidget_GetMessageImageOrderStorage(i);
}
