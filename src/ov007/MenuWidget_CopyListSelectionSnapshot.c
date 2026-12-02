#include "menu_widget_kinds.h"
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);

#pragma opt_strength_reduction off
u32 MenuWidget_CopyListSelectionSnapshot(MenuWidgetListSelectionHost *selectionHost, MenuWidgetListSelectionSnapshot *out)
{
    s32 i;
    u8 *workspace;

    if (selectionHost == 0 || out == 0) return 0;
    MI_CpuFill8(out, 0, 0x1e);
    if (selectionHost->kind == MENU_WIDGET_KIND_LIST_SELECTION_HOST) {
        workspace = (u8 *)selectionHost->selectionWorkspace;
        out->recordCount = workspace[0];
        i = 0;
        goto cond;
    body:
        {
            u8 *recordBase = workspace + i * 12;
            out->rows[i].contentSelector = recordBase[0x404];
            out->rows[i].firstVisibleIndex = *(u16 *)(recordBase + 0x408);
            out->rows[i].selectionRowOffset = recordBase[0x405];
            switch (selectionHost->presetIndex) {
            case 0:
            case 4:
            case 5:
                out->rows[i].selectedValue = (*(u8 **)(recordBase + 0x40c))[*(u16 *)(recordBase + 0x40a)];
                break;
            case 1:
            case 2:
            case 3:
                out->rows[i].selectedValue = (*(u16 **)(recordBase + 0x40c))[*(u16 *)(recordBase + 0x40a)];
                break;
            }
        }
        i++;
    cond:
        if (i < out->recordCount) goto body;
        out->selectedRecordIndex = workspace[1];
        out->selectedContentSelector = (workspace + workspace[1] * 12)[0x404];
    } else {
        return 0;
    }
    return 1;
}
#pragma opt_strength_reduction reset
