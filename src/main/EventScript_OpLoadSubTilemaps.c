#include "types.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern void func_02104b20(void);
extern void MenuGraphics_IsSubTilemapLoadComplete(void);
s32 EventScript_OpLoadSubTilemaps(S *s) {
    func_02104b20();
    s->f1c = MenuGraphics_IsSubTilemapLoadComplete;
    return 0x15;
}
