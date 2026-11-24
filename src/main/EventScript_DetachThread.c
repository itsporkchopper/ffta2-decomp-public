#include "types.h"
typedef struct { s32 f0; s32 s[12]; } G;
extern G *gEventScriptManagerControl;
void EventScript_DetachThread(s32 v)
{
    s32 i;
    G *g = gEventScriptManagerControl;
    if (g == 0) return;
    i = 0;
    goto cond;
body:
    {
        s32 t = g->s[i];
        if (t != -1) {
            if (t == v) {
                g->s[i] = -1;
                return;
            }
        }
    }
    i++;
cond:
    if (i < 12) goto body;
}
