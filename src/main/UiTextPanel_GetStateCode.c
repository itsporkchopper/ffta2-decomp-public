#include "types.h"

typedef struct UiTextPanelStateAccess {
    u8 pad0[0x80];
    u8 state;
    u8 pad81[7];
    s32 f88_0 : 17;
    s32 inactive : 1;
} UiTextPanelStateAccess;

s32 UiTextPanel_GetStateCode(UiTextPanelStateAccess *panel)
{
    if (panel == 0) return 0;
    if (panel->inactive != 0) return 6;
    switch (panel->state) {
    case 0: return 2;
    case 1: return 3;
    case 2: return 4;
    case 3: return 5;
    }
    return 0;
}
