#include "types.h"
typedef struct { u8 p[0x7c]; u8 lifecyclePhase; } UiObjectClosePhasePrefixView;
extern void UiObj_Destroy(UiObjectClosePhasePrefixView *);
static inline s32 chk(UiObjectClosePhasePrefixView *object) { if (object != 0) return object->lifecyclePhase == 6; return 1; }
UiObjectClosePhasePrefixView *UiObj_DestroyIfClosed(UiObjectClosePhasePrefixView *object){ if (object == 0) return 0; if (chk(object) == 0) return object; if (object != 0) UiObj_Destroy(object); return 0;}