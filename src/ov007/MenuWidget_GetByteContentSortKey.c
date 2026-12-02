#include "entry_data.h"

extern u8 MenuWidget_GetTextContentOrder(u32 i);
extern u8 MenuWidget_GetMessageImageOrder(u32 i);

u32 MenuWidget_GetByteContentSortKey(u32 contentId, u32 presetCode, u32 sortMode)
{
    u32 sortKey = 0;
    switch (sortMode) {
    case 1:
    case 2:
        if (presetCode == 0) {
            sortKey = MenuWidget_GetTextContentOrder(contentId);
        } else {
            sortKey = MenuWidget_GetMessageImageOrder(contentId);
        }
        if (sortMode == 1) {
            sortKey = 0xff - sortKey;
        }
        break;
    case 6:
        if (presetCode == 0) {
            sortKey = SystemData_GetMenuTextContentRecord(contentId)->category;
        } else {
            sortKey = SystemData_GetMenuMessageImageRecord(contentId)->category;
        }
        break;
    }
    return sortKey;
}
