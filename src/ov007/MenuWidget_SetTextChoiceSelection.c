#include "types.h"

extern u32 func_ov007_02136180(u32 a);
extern u32 MenuWidget_CollectTextChoiceElements(u8 *p, u32 *out);

#pragma opt_propagation off
typedef struct { u32 pad[2]; u32 pad2 : 27; u32 f : 1; } B;

void MenuWidget_SetTextChoiceSelection(u8 *p, u32 idx)
{
    u32 arr[3];
    u32 n; s32 i;
    if (p == 0) return;
    if (idx >= func_ov007_02136180(p[0x1c8])) return;
    p[0x1c9] = idx;
    n = MenuWidget_CollectTextChoiceElements(p, arr);
    if (n < 2) return;
    i = 0;
    goto cond;
body:
    { u32 v = i == idx ? 0 : (v = 0, 1); ((B *)arr[i])->f = v; }
    i++;
cond:
    if (i < (s32)n) goto body;
}
