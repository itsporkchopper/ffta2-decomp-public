#include "event_script_opcode.h"
extern s32 Unit_ResolveSelector(u32 a);
extern s32 Unit_GetProperty(s32 o, s32 m);
typedef struct { u8 p[0xa]; u16 h; } T;
static inline BOOL z(s32 o) { return Unit_GetProperty(o, 6) == 0; }
s32 EventScript_OrUnitFlags(EventScriptContext *s, u8 *a) {
    T *t = (T *)Unit_ResolveSelector(a[2]);
    if (!z((s32)t)) {
        t->h = t->h | (u16)(a[3] | (a[4] << 8));
    }
    return 0x10;
}
