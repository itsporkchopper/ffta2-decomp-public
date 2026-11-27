#include "types.h"
extern u8 *MenuWidget_GetTextContentOrderStorage();
u8 MenuWidget_GetTextContentOrder(void)
{
    return *MenuWidget_GetTextContentOrderStorage();
}
