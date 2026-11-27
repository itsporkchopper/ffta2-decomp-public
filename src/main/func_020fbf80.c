#include "types.h"
typedef struct { u8 p[0x18]; u8 f18; } L;
extern void MenuWidget_BuildEntryGroupSummary(void *, L *);
extern s32 func_020f516c(void *);
s32 func_020fbf80(void *a)
{
    L l;
    MenuWidget_BuildEntryGroupSummary(a, &l);
    switch (l.f18) { case 2: case 3: return func_020f516c(a); } return 0;}