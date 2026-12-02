#include "types.h"
typedef struct { u32 f0, f4, f8, fc, f10; float elapsedSeconds, f18; } O;
typedef struct { u32 f0, f4; O *f8; void (*yield)(s32); } Tk;
extern u32 EventAudio_GetLoadedSoundEffectPlayer(void);
extern void SndPlayer_Start(u32, u32);
void EventAudio_RunDelayedSoundEffectTask(Tk *task)
{
    O *o = task->f8;
    float lim;
    task->yield(0x3c);
    o->elapsedSeconds = 0;
    lim = 3.0f;
    goto c1;
b1:
    task->yield(1);
    o->elapsedSeconds += 0.016666668f;
c1:
    if (o->elapsedSeconds <= lim) goto b1;
    o->elapsedSeconds = lim;
    goto c2;
b2:
    task->yield(1);
c2:
    if (o->f4 == 0) goto b2;
    SndPlayer_Start(EventAudio_GetLoadedSoundEffectPlayer(), 4);
    goto c3;
b3:
    task->yield(1);
    o->elapsedSeconds += 0.016666668f;
c3:
    if (o->elapsedSeconds <= o->f18) goto b3;
    o->elapsedSeconds = o->f18;
    o->f8 = 1;
}
