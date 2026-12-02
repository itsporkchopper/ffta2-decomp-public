#include "types.h"
struct MenuWidgetContentLists;
extern struct MenuWidgetContentLists *MenuWidget_CreatePresetContentLists(u16 contentId, u8 initialPreviewIndex);
struct MenuWidgetContentLists *ClanPub_CreatePresetContentLists(u16 contentId, u8 initialPreviewIndex)
{
    return MenuWidget_CreatePresetContentLists(contentId, initialPreviewIndex);
}
