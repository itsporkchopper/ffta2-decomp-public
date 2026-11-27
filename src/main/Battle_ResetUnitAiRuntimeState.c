#include "types.h"
typedef struct { u32 f0 : 1; } B;
extern B data_02131170;
extern u32 data_02131168;
void Battle_ResetUnitAiRuntimeState(void)
{
    data_02131168 = 0;
    data_02131170.f0 = 0;
}
