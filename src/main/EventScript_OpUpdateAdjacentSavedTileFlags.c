#include "event_script_opcode.h"
extern s32 Unit_ResolveSelector(u32 a);
extern s32 Unit_GetProperty(s32 o, s32 m);
extern void Unit_UpdateAdjacentSavedTileFlags(s32 o, u32 b, u32 c, u32 d);
static inline BOOL z(s32 o) { return Unit_GetProperty(o, 6) == 0; }
s32 EventScript_OpUpdateAdjacentSavedTileFlags(EventScriptContext *s, u8 *a) {
    s32 o = Unit_ResolveSelector(a[4]);
    if (z(o)) return 0x10;
    Unit_UpdateAdjacentSavedTileFlags(o, 1, a[2], a[3]);
    return 0x10;
}
