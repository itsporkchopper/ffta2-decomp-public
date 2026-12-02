#include "name_entry.h"
extern void UiObj_Destroy(NameEntryWindowHeader *);
static inline s32 chk(NameEntryWindowHeader *child) { return child ? child->lifecycle.closed : 1; }
NameEntryWindowHeader *NameEntry_PollChildDestruction(NameEntryWindowHeader *child) { if (child == 0) return 0; if (chk(child) == 0) return child; if (child != 0) UiObj_Destroy(child); return 0; }
