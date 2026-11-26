#include "types.h"

typedef struct {
    u8 pad[0xc];
    u32 fc;
} G;

extern G *data_ov008_02139d10;

u32 ItemMenu_IsAbilityPreviewTaskIdle(void)
{
    G *g = data_ov008_02139d10;
    if (g == 0) {
        return 1;
    }
    switch (g->fc) {
    default:
        return 0;
    case 0:
        return 1;
    }
}
