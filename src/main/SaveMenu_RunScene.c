#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*cb)(s32);
} O;

extern char abs_00000009[];
extern void Overlay_LoadSlot(s32 a);
extern u16 SaveMenu_Main(void *o);
extern void Overlay_UnloadCurrent(void);
extern void func_0201eb38(void);
extern void Scene_RequestChange(u32 a);

void SaveMenu_RunScene(O *o)
{
    u32 r;
    s32 one;
    Overlay_LoadSlot((s32)abs_00000009);
    r = SaveMenu_Main(o);
    Overlay_UnloadCurrent();
    func_0201eb38();
    Scene_RequestChange((u16)r);
    one = 1;
    for (;;) {
        o->cb(one);
    }
}
