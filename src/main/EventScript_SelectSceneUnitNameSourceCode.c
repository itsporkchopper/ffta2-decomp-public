#include "save_data.h"

extern char abs_00009092[];
extern char abs_00009093[];
extern char abs_00009094[];
extern char abs_00009095[];
extern SaveSceneLoadParameters *SaveData_GetSceneLoadParameters(void);

s32 EventScript_SelectSceneUnitNameSourceCode(s32 a)
{
    SaveSceneLoadParameters *sceneLoadParameters = SaveData_GetSceneLoadParameters();
    if (sceneLoadParameters->unitTemplateIndex != 0) {
        if (a != 0) {
            return (s32)abs_00009092;
        }
        return (s32)abs_00009094;
    }
    if (sceneLoadParameters->unitTypeIndex != 0) {
        if (a != 0) {
            return (s32)abs_00009093;
        }
        return (s32)abs_00009095;
    }
    return 0;
}
