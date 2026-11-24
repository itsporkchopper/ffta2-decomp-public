#include "types.h"
typedef struct { u8 p[0x20]; s16 f20, f22; } G;
extern G *data_0212eea8;
extern s32 Map_IsInitialized(void);
s32 Map_GetViewPosition(s16 *a, s16 *b)
{
    if (Map_IsInitialized() == 0) return 0;
    *a = data_0212eea8->f20;
    *b = data_0212eea8->f22;
    return 1;
}
