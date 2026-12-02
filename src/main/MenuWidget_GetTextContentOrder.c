#include "types.h"
extern u8 *MenuWidget_GetTextContentOrderStorage(u32 i);
u8 MenuWidget_GetTextContentOrder(u32 i)
{
    return *MenuWidget_GetTextContentOrderStorage(i);
}
