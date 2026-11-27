#include "types.h"
extern u8 *MenuWidget_GetMessageImageOrderStorage();
u8 MenuWidget_GetMessageImageOrder(void)
{
    return *MenuWidget_GetMessageImageOrderStorage();
}
