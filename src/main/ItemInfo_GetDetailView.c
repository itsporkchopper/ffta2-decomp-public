#include "types.h"

extern struct { u32 detailView; u32 pad; u32 f8; } gItemInfoDetailPanel;

u32 ItemInfo_GetDetailView(void)
{
    return gItemInfoDetailPanel.detailView;
}
