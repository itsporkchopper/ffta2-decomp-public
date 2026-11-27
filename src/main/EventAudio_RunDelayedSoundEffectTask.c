#include "types.h"
typedef struct { u32 f0, f4, f8, fc, f10; float f14, f18; } O;
typedef struct { u32 f0, f4; O *f8; void (*fc)(s32); } Tk;
extern u32 EventAudio_GetLoadedSoundEffectPlayer(void);
extern void SndPlayer_Start(u32, u32);
void EventAudio_RunDelayedSoundEffectTask(Tk *t)
{
    O *o = t->f8;
    float lim;
    t->fc(0x3c);
    o->f14 = 0;
    lim = 3.0f;
    goto c1;
b1:
    t->fc(1);
    o->f14 += 0.016666668f;
c1:
    if (o->f14 <= lim) goto b1;
    o->f14 = lim;
    goto c2;
b2:
    t->fc(1);
c2:
    if (o->f4 == 0) goto b2;
    SndPlayer_Start(EventAudio_GetLoadedSoundEffectPlayer(), 4);
    goto c3;
b3:
    t->fc(1);
    o->f14 += 0.016666668f;
c3:
    if (o->f14 <= o->f18) goto b3;
    o->f14 = o->f18;
    o->f8 = 1;
}
