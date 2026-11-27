#include "types.h"

extern void MI_CpuFill8(void *a, u32 b, u32 c);
extern u32 Msg_GetString(u32 a, u32 b, u32 c);
extern void Text_Copy(void *a, u32 b);
extern void Text_ConcatFirstSegments(void *a, void *b, u32 c);
extern void UiTextPanel_SetStringById(u32 a, void *b);
extern u8 data_ov007_02142984[];
extern u16 gMenuWidgetOptionalTextSuffixMessageIds[];

void MenuWidget_UpdateIndexedTextPanel(u8 *p, u32 idx)
{
    u32 r;
    u32 v;
    if (p == 0) return;
    if (p[0x7c] != 3) return;
    if (idx >= 7) return;
    p[0x84] = idx;
    MI_CpuFill8(data_ov007_02142984, 0, 0x3e);
    r = Msg_GetString(0x4274, 0, 0);
    Text_Copy(data_ov007_02142984, r);
    v = gMenuWidgetOptionalTextSuffixMessageIds[idx];
    if (v != 0xffff) {
        r = Msg_GetString(v, 0, 0);
        Text_ConcatFirstSegments(data_ov007_02142984, data_ov007_02142984, r);
    }
    UiTextPanel_SetStringById(0x63, data_ov007_02142984);
}
