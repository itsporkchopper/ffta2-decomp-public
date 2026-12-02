#include "types.h"
typedef struct { u8 p[0x18]; u8 resultCode; } MenuWidgetEntryGroupSummaryView;
extern void MenuWidget_BuildEntryGroupSummary(void *, MenuWidgetEntryGroupSummaryView *);
extern s32 MenuWidget_MarkRepresentativeEntryGroupFlagged(void *);
s32 MenuWidget_MarkRepresentativeEntryGroupFlaggedIfSummaryState2Or3(void *entryId)
{
    MenuWidgetEntryGroupSummaryView groupSummary;
    MenuWidget_BuildEntryGroupSummary(entryId, &groupSummary);
    switch (groupSummary.resultCode) { case 2: case 3: return MenuWidget_MarkRepresentativeEntryGroupFlagged(entryId); } return 0;}