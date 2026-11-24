#include "types.h"

extern void Texture_GetHeightCode(void);

void Texture_GetHeightCodeThunk(void)
{
    Texture_GetHeightCode();
}
