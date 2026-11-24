#include "types.h"
typedef struct { u8 pad[0xc]; void (*cb)(s32); } O;
extern char abs_00000006[];
extern void func_02041dd0(s32);
extern s32 func_ov013_02136048(O *);
extern void func_02041e10(void);
extern void func_02093c6c(s32);
extern void Scene_RequestChange(void);
void func_020f64b0(O *o)
{
    s32 r;
    func_02041dd0((s32)abs_00000006);
    r = func_ov013_02136048(o);
    func_02041e10();
    func_02093c6c(r == 2 ? 2 : 6);
    Scene_RequestChange();
    for (;;) {
        o->cb(1);
    }
}
