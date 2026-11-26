#include "types.h"
typedef struct { u8 pad[0x80]; s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; s32 b3 : 1; s32 b4 : 1; } NameEntryLifecycleAccess;
extern void UiObj_Destroy(NameEntryLifecycleAccess *);
static inline s32 chk(NameEntryLifecycleAccess *child) { return child ? child->b3 : 1; }
NameEntryLifecycleAccess *NameEntry_PollChildDestruction(NameEntryLifecycleAccess *child) { if (child == 0) return 0; if (chk(child) == 0) return child; if (child != 0) UiObj_Destroy(child); return 0; }
