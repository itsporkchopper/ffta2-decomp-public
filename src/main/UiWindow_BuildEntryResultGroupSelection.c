#include "types.h"
typedef struct { u8 pad[0x7e]; u8 b7e; u8 b7f; u16 h80[12]; u16 h98; u8 pad9a[3]; u8 b9d; u8 pad9e[6]; u32 f0 : 1; u32 f1 : 1; u32 f2 : 1; u32 rest : 29; } O;
typedef struct { u32 f0; u16 h[8]; s32 a : 1; s32 b : 1; s32 rest : 30; u8 b18; } L;
extern s32 MenuWidget_CollectFilteredEntryIdsThunk(s32 a, void *b, s32 c);
extern s32 MenuWidget_BuildEntryGroupSummary(u32 a, L *b);
extern s32 MenuWidget_IsEntryInStatesSevenEightOrTwelve(u32 a);
extern s32 MenuWidget_GetSavedEntryState(u32 a);
s32 UiWindow_BuildEntryResultGroupSelection(O *o, s32 mode)
{
    L l;
    u16 *hp;
    s32 r5;
    s32 n;
    s32 i;
    s32 k;
    if (mode != 0) {
        k = 0x4000;
        r5 = 0;
    } else {
        k = 0x400;
        r5 = 0xa;
    }
    o->b7e = 0;
    o->b7f = 0;
    o->f0 = 0;
    o->f1 = 0;
    o->f2 = 0;
    if (MenuWidget_CollectFilteredEntryIdsThunk(k, &o->h98, 1) == 0) return 0;
    n = MenuWidget_BuildEntryGroupSummary(o->h98, &l);
    o->b9d = l.b18;
    if (n == 1) {
        o->b7f = 1;
        o->h80[0] = o->h98;
        o->f1 = 1;
        goto done;
    }
    i = 0;
    hp = l.h;
    goto cond;
body:
    if (mode != 0) {
        if (MenuWidget_IsEntryInStatesSevenEightOrTwelve(hp[i]) == 0) goto next;
    } else {
        if (r5 != MenuWidget_GetSavedEntryState(hp[i])) goto next;
    }
    o->h80[o->b7f] = hp[i];
    o->b7f = o->b7f + 1;
next:
    i++;
cond:
    if (i < n) goto body;
    o->f0 = 1;
    if (l.a == 0) o->f1 = 1;
    o->f2 = l.b;
done:
    return 1;
}
