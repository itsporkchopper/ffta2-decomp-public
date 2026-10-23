#include "types.h"
extern char abs_00000003[];
extern void func_02041dd0(s32 n);
extern void func_ov003_02137820(void *w);
extern void func_ov003_0213e87c(void *w);
extern void func_020cab04(void *w, s32 n);
extern void func_ov003_02136e2c(void *w, s32 n);
extern void func_02041e10(void);
extern void func_020f65b8(void);
extern void func_020caa5c(void *w, s32 n);
void func_020cab40(void *w)
{
    func_02041dd0((s32)abs_00000003);
    func_ov003_02137820(w);
    func_ov003_0213e87c(w);
    func_020cab04(w, 1);
    func_ov003_02136e2c(w, 9);
    func_02041e10();
    func_020f65b8();
    func_020caa5c(w, 9);
}
