#include "types.h"

extern void Texture_GetWidthCode(void);

void Texture_GetWidthCodeThunk(void)
{
    Texture_GetWidthCode();
}
