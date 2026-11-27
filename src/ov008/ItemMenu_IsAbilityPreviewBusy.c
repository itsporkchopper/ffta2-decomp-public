#include "types.h"

typedef struct {
    u8 pad[0x1d2];
    u16 f1d2;
} Z;

typedef struct {
    u8 pad[0x10];
    Z *f10;
} G;

extern G *gItemMenuAbilityPreviewContext;
extern u32 ItemMenu_IsAbilityPreviewTaskIdle(void);

u32 ItemMenu_IsAbilityPreviewBusy(void)
{
    G *g = gItemMenuAbilityPreviewContext;
    Z *z;
    if (ItemMenu_IsAbilityPreviewTaskIdle() != 0) {
        return 0;
    }
    if (g == 0 || (z = g->f10) == 0) {
        return 0;
    }
    switch (z->f1d2) {
    case 2:
    case 5:
        return 0;
    }
    return 1;
}
