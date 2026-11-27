#include "types.h"
extern u8 *data_021316b4[];
extern void UiWindow_RequestNumericWindowClose(u8 *o);
void UiWindow_RequestDefaultNumericWindowClose(void)
{
    UiWindow_RequestNumericWindowClose(data_021316b4[1]);
}
