#include "types.h"
typedef struct { u8 pad[0x80]; s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; s32 b3 : 1; s32 b4 : 1; } O;
extern void UiObj_Destroy(O *);
static inline s32 chk(O *o) { return o ? o->b3 : 1; }
O *NameEntry_PollChildDestruction(O *o) { if (o == 0) return 0; if (chk(o) == 0) return o; if (o != 0) UiObj_Destroy(o); return 0; }
