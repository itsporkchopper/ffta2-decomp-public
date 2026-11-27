#include "types.h"
typedef struct {
    u8 pad0[0x7c];
    u8 type; u8 pad1[0x85-0x7d]; u8 value;
    u8 pad2[0x2ec-0x86];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    u8 pad3[0x309-0x2f0]; u8 result;
} O;
extern u32 MenuWidget_TryGetListSelectionResult(u8 *a, u8 *b);
extern u32 MenuWidget_TryGetCompositeMenuResult(u8 *a, u8 *b);
extern u32 MenuWidget_GetContentPreviewSelectedIndex(u8 *a);
u32 MenuWidget_TryReadContentSelectionResult(O *a, u8 *b)
{
    u8 v;
    if (a == 0) return 0;
    switch (a->type) {
    case 1:
    case 2:
    case 3:
    case 5:
        break;
    case 0:
        return MenuWidget_TryGetListSelectionResult((u8 *)a, b);
    case 4:
        return MenuWidget_TryGetCompositeMenuResult((u8 *)a, b);
    case 6:
        v = a->value;
        if (b != 0) {
            if (((O *)a)->b2 != 0) {
                *(u16 *)(b + 2) = a->result;
            } else {
                *(u16 *)(b + 2) = MenuWidget_GetContentPreviewSelectedIndex((u8 *)a);
            }
            b[0] = v;
        }
        a->value = 0;
        if (v != 0) return 1;
        break;
    }
    return 0;
}
