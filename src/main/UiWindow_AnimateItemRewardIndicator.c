#include "types.h"
typedef struct { u8 pad[0x81]; u8 b81; u8 b82; u8 b83; u8 b84; u8 b85; } O;
extern const u8 gUiWindowItemRewardIndicatorPhaseDurationsStorage[];
extern s16 gFxSinCosFirstQuadrantView[];
extern s32 _s32_div_f(s32 a, s32 b);
extern u8 *UiElement_FindById(void *a, s32 b);
extern void UiImage_SetTextureRectIndex(void *a, u8 b);
void UiWindow_AnimateItemRewardIndicator(O *o)
{
    u32 n;
    u32 r;
    s32 sn;
    if (o->b82 == 4) return;
    n = gUiWindowItemRewardIndicatorPhaseDurationsStorage[o->b82];
    switch (o->b82) {
    case 0:
        r = (u16)_s32_div_f(o->b83 << 14, n);
        break;
    case 1:
        r = (u16)_s32_div_f((n - o->b83) << 14, n);
        break;
    case 2:
        r = 0;
        break;
    }
    sn = gFxSinCosFirstQuadrantView[((s32)r >> 4) * 2];
    *(s16 *)(UiElement_FindById((u8 *)o + 0x24, 0xd) + 0xe) = o->b81 - (sn * 4) / 0x1000;
    if (++o->b83 >= n) {
        o->b83 = 0;
        if (++o->b82 == 3) o->b82 = 0;
    }
    if (++o->b85 < 0x10) return;
    o->b85 = 0;
    if (++o->b84 >= 4) o->b84 = 0;
    UiImage_SetTextureRectIndex(UiElement_FindById((u8 *)o + 0x24, 0xe), o->b84 + 0x43);
}
