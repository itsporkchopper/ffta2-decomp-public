#include "types.h"

typedef struct { u8 pad[0xc]; u8 b0; u8 b1; } S;
extern char abs_00009092[];
extern char abs_00009093[];
extern char abs_00009094[];
extern char abs_00009095[];
extern S *SaveData_GetSceneLoadParameters(void);

s32 EventScript_SelectSceneUnitNameSourceCode(s32 a)
{
    S *s = SaveData_GetSceneLoadParameters();
    if (s->b0 != 0) {
        if (a != 0) {
            return (s32)abs_00009092;
        }
        return (s32)abs_00009094;
    }
    if (s->b1 != 0) {
        if (a != 0) {
            return (s32)abs_00009093;
        }
        return (s32)abs_00009095;
    }
    return 0;
}
