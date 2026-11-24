#include "types.h"

typedef struct { u8 pad[8]; s32 f8; } T;
extern char abs_00000002[];
extern void func_02041dd0(s32);
extern void func_02041e10(void);
extern void Scene_RequestChange(s32);
extern void func_ov002_02132fc0(T *);

void func_020da84c(T *t)
{
    switch (t->f8) {
    case 0:
        t->f8 = 1;
        func_02041dd0((s32)abs_00000002);
        return;
    case 8:
        t->f8 = 7;
        func_02041e10();
        Scene_RequestChange(9);
        return;
    default:
        func_ov002_02132fc0(t);
        return;
    }
}
