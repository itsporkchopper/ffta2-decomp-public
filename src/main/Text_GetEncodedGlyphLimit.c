#include "types.h"
extern struct { u16 f0; u16 f2; } data_0212e4b0;
u16 Text_GetEncodedGlyphLimit(void)
{
    return data_0212e4b0.f2;
}
