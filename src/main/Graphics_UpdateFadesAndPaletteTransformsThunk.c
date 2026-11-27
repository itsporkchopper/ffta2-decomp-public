#include "types.h"

extern void Graphics_UpdateFadesAndPaletteTransforms(void);

void Graphics_UpdateFadesAndPaletteTransformsThunk(void)
{
    Graphics_UpdateFadesAndPaletteTransforms();
}
