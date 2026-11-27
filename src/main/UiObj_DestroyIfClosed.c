#include "types.h"
typedef struct { u8 p[0x7c]; u8 f7c; } O;
extern void UiObj_Destroy(O *);
static inline s32 chk(O *o) { if (o != 0) return o->f7c == 6; return 1; }
O *UiObj_DestroyIfClosed(O *o){ if (o == 0) return 0; if (chk(o) == 0) return o; if (o != 0) UiObj_Destroy(o); return 0;}