#include "ui_object_message_template.h"

// linker-alias: gUiObjectDestroyMessageTemplate gUiObjectInitMessageTemplate 12 .rodata
// linker-alias: gUiObjectVisibilityTransitionMessageTemplate gUiObjectInitMessageTemplate 24 .rodata
// linker-alias: gUiObjectHideTreeMessageTemplate gUiObjectInitMessageTemplate 36 .rodata
// linker-alias: gUiObjectRequestDestroyMessageTemplate gUiObjectInitMessageTemplate 48 .rodata
// linker-alias: gUiObjUpdateMessageTemplate gUiObjectInitMessageTemplate 60 .rodata
// linker-alias: gUiObjInputDispatchMessageTemplate gUiObjectInitMessageTemplate 72 .rodata
// linker-alias: gUiObjectBeforeRenderMessageTemplate gUiObjectInitMessageTemplate 84 .rodata
// linker-alias: gUiObjectAfterRenderMessageTemplate gUiObjectInitMessageTemplate 96 .rodata
const UiObjectMessageTemplate gUiObjectInitMessageTemplate[9] = {
    {1, 0, 0},
    {2, 0, 0},
    {3, 0, 0},
    {4, 0, 0},
    {4, 0, 0},
    {8, 0, 0},
    {12, 0, 0},
    {10, 0, 0},
    {11, 0, 0},
};
