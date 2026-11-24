#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*cb)(s32);
} O;

extern char abs_00000009[];
extern void func_02041dd0(s32 a);
extern u16 func_ov009_02134c90(void *o);
extern void func_02041e10(void);
extern void func_0201eb38(void);
extern void Scene_RequestChange(u32 a);

void func_0210cf24(O *o)
{
    u32 r;
    s32 one;
    func_02041dd0((s32)abs_00000009);
    r = func_ov009_02134c90(o);
    func_02041e10();
    func_0201eb38();
    Scene_RequestChange((u16)r);
    one = 1;
    for (;;) {
        o->cb(one);
    }
}
