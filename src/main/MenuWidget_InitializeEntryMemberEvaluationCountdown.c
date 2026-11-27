#include "types.h"
typedef struct { u8 b0, b1; } R;
typedef struct { u8 p[0x21]; u8 b21; } T;
extern R *func_020f21b8(u32 id);
extern T *func_020cb288(u32 id);
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32 id, u32 v, s32 f);
extern void MenuWidget_TransitionEntryState(u32 id, u32 a, u32 b);
void MenuWidget_InitializeEntryMemberEvaluationCountdown(u32 id, u32 v)
{
    R *r = func_020f21b8(id);
    T *t = func_020cb288(id);
    MenuWidget_UpdateEntryMappedFlagsAndBytes(id, t->b21, 0);
    r->b1 = v;
    MenuWidget_TransitionEntryState(id, 7, 0);
}
