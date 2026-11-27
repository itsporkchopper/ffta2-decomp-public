#include "types.h"

extern u8 gMenuWidgetCellOverlayPhasePeriods[];
extern s16 gFxSinCosFirstQuadrantView[];
extern u32 _s32_div_f(u32 a, u32 b);
extern u8 *UiElement_FindById(u8 *p, u32 n);

void MenuWidget_UpdateCellOverlayOscillation(u8 *p)
{
    u32 m;
    u16 ang;
    s32 s;
    u8 *r;
    m = gMenuWidgetCellOverlayPhasePeriods[p[0xbc]];
    switch (p[0xbc]) {
    case 0:
        ang = _s32_div_f(p[0xbd] << 14, m);
        break;
    case 1:
        ang = _s32_div_f((m - p[0xbd]) << 14, m);
        break;
    case 2:
        ang = 0;
        break;
    }
    s = gFxSinCosFirstQuadrantView[(ang >> 4) * 2];
    r = UiElement_FindById(p + 0x24, 0);
    *(s16 *)(r + 0xe) = *(s16 *)(p + 0xba) + ((s << 2) / 4096);
    if (++p[0xbd] >= m) {
        p[0xbd] = 0;
        if (++p[0xbc] == 3) {
            p[0xbc] = 0;
        }
    }
}
