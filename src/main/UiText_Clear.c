#include "types.h"

extern void UiText_ReleaseElementData();

void UiText_Clear(void *o)
{
    UiText_ReleaseElementData(o);
}
