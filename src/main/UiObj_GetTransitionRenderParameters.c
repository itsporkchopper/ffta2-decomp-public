#include "types.h"

typedef struct { s16 x, y; u8 opacityFactor; } UiTransitionRenderParameters;
typedef struct { u8 kind; u8 fl; u16 pad; s16 xOffset; s16 yOffset; } UiTransitionSlotAccess;
typedef struct {
    u8 pad0[0x48];
    UiTransitionSlotAccess e[1];
    u8 pad50[0x10 - 8];
    s16 f60;
    u8 pad62;
    u8 f63;
} Q;

void UiObj_GetTransitionRenderParameters(u8 *object, UiTransitionRenderParameters *out)
{
    UiTransitionSlotAccess *slot;
    s32 coefficient;
    u8 k;
    out->y = 0;
    out->x = 0;
    out->opacityFactor = object[0x6a];
    k = object[0x63];
    if (k == 0xff) {
        return;
    }
    slot = (UiTransitionSlotAccess *)(object + 0x48) + k;
    coefficient = *(s16 *)(object + 0x60);
    if (slot->kind == 1) {
        s32 xOffset = slot->xOffset;
        s32 yOffset = slot->yOffset;
        out->x = xOffset - (xOffset * coefficient) / 4096;
        out->y = yOffset - (yOffset * coefficient) / 4096;
    }
    if (((u32)(slot->fl << 31) >> 31) == 0) {
        return;
    }
    out->opacityFactor = (out->opacityFactor * coefficient) / 4096;
}
