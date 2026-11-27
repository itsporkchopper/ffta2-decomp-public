#include "types.h"
extern void EventScript_CreateChoiceWindowTask(u32 a, u32 b, u32 c);
s32 EventScript_OpCreateTemplateChoiceWindow(u32 a, u32 b) {
    EventScript_CreateChoiceWindowTask(a, b, 1);
    return 0x13;
}
