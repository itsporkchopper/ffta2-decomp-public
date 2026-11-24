#include "types.h"

extern void SndPlayer_UpdateSystem(void);

void Sound_UpdateTask(void)
{
    SndPlayer_UpdateSystem();
}
