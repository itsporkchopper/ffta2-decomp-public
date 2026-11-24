#include "types.h"
typedef struct { s32 f0; s32 s[12]; } G;
extern G *data_0212eec8;
void EventScript_AttachThread(s32 i, s32 v)
{
    if (data_0212eec8->s[i] == -1) data_0212eec8->s[i] = v;
}
