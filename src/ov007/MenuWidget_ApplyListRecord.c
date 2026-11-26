#include "types.h"

extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern void func_ov007_02136fd0(void *p, void *q, u32 r);
extern void MenuWidget_ApplyListImagePreset(void *p, u32 i);

void MenuWidget_ApplyListRecord(u8 *window, u8 *record, u32 r)
{
    if (record[0] >= 10) return;
    MI_CpuCopy8(record, window + 0x88, 0xc);
    func_ov007_02136fd0(window, record, r);
    MenuWidget_ApplyListImagePreset(window, record[0]);
}
