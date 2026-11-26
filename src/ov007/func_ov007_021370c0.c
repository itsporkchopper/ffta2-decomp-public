#pragma opt_strength_reduction off
#include "types.h"

typedef struct { u32 pad[2]; u32 pad2 : 22; u32 f : 1; } B;

extern B *UiElement_FindById(void *p, u32 i);
extern void UiImage_SetTextureRectIndex(B *b);
extern u8 data_ov007_0214235b[][4];
extern u8 gMenuWidgetListImageElementIds[];

void func_ov007_021370c0(u8 *p, u32 idx)
{
    s32 i;
    i = 0;
    goto cond;
body: {
        B *b = UiElement_FindById(p + 0x24, gMenuWidgetListImageElementIds[i]);
        switch (data_ov007_0214235b[idx][i]) {
        case 0xfe:
            b->f = 1;
            break;
        case 0xff:
            b->f = 0;
            break;
        default:
            UiImage_SetTextureRectIndex(b);
            break;
        }
        i++;
    }
cond:
    if (i < 4) goto body;
}
