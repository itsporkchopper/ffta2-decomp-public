#ifndef UI_OBJECT_MESSAGE_TEMPLATE_H
#define UI_OBJECT_MESSAGE_TEMPLATE_H

#include "types.h"

typedef struct {
    u32 messageId;
    u32 argument0;
    u32 argument1;
} UiObjectMessageTemplate;

extern const UiObjectMessageTemplate gUiObjectInitMessageTemplate[9];
extern const UiObjectMessageTemplate gUiObjectDestroyMessageTemplate;
extern const UiObjectMessageTemplate gUiObjectVisibilityTransitionMessageTemplate;
extern const UiObjectMessageTemplate gUiObjectHideTreeMessageTemplate;
extern const UiObjectMessageTemplate gUiObjectRequestDestroyMessageTemplate;
extern const UiObjectMessageTemplate gUiObjUpdateMessageTemplate;
extern const UiObjectMessageTemplate gUiObjInputDispatchMessageTemplate;
extern const UiObjectMessageTemplate gUiObjectBeforeRenderMessageTemplate;
extern const UiObjectMessageTemplate gUiObjectAfterRenderMessageTemplate;

#endif
