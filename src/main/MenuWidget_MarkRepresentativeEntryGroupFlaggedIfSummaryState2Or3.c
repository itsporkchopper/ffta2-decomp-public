#include "types.h"
typedef struct { u8 p[0x18]; u8 f18; } L;
extern void MenuWidget_BuildEntryGroupSummary(void *, L *);
extern s32 MenuWidget_MarkRepresentativeEntryGroupFlagged(void *);
s32 MenuWidget_MarkRepresentativeEntryGroupFlaggedIfSummaryState2Or3(void *a)
{
    L l;
    MenuWidget_BuildEntryGroupSummary(a, &l);
    switch (l.f18) { case 2: case 3: return MenuWidget_MarkRepresentativeEntryGroupFlagged(a); } return 0;}