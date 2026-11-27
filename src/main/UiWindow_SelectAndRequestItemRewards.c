#include "types.h"
typedef struct { u8 pad[0x85]; u8 b85; u16 h86[3]; } O;
extern const u16 gUiWindowItemRewardSelectionThresholds[];
extern const u16 gUiWindowItemRewardCounterVariableIds[];
extern u32 EventScript_GetSavedEventState(void);
extern u32 MenuWidget_GetItemRewardCount(void);
extern u32 SaveData_GetByteVariable(u32 a);
extern void SaveData_SetByteVariable(u32 a, u8 b);
extern u32 Rand_NextU32(u32 a);
extern u16 *MenuWidget_GetItemRewardSelectionRecord(u32 a);
extern void Inventory_AdjustQuantity(u32 a, u32 b);
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
void UiWindow_SelectAndRequestItemRewards(O *o)
{
    u32 i;
    u32 n;
    u32 id;
    u32 v;
    u16 *p;
    u32 w;
    u16 x;
    i = 0;
    goto c1;
b1:
    if (EventScript_GetSavedEventState() <= gUiWindowItemRewardSelectionThresholds[i]) goto e1;
    i++;
c1:
    if (i < 4) goto b1;
e1:
    n = ((i + 1) * 10) & 0xff;
    w = MenuWidget_GetItemRewardCount();
    o->b85 = w;
    if ((w & 0xff) > 3) o->b85 = 3;
    i = 0;
    goto c2;
b2:
    id = gUiWindowItemRewardCounterVariableIds[i];
    v = SaveData_GetByteVariable(id);
    if ((s32)v >= (s32)n) {
        v = (Rand_NextU32(0) >> 16) % n;
    } else {
        SaveData_SetByteVariable(id, v + 1);
    }
    p = MenuWidget_GetItemRewardSelectionRecord(v);
    switch (i) {
    case 0: x = p[0]; break;
    case 1: x = p[1]; break;
    default: x = p[2]; break;
    }
    o->h86[i] = x;
    Inventory_AdjustQuantity(x, 1);
    i++;
c2:
    if ((s32)i < (s32)o->b85) goto b2;
}
