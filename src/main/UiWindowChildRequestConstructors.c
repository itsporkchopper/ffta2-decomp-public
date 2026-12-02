#include "ui_sequence_request.h"

const UiChildRequestConstructorTable gUiWindowChildRequestConstructors = {{
    UiWindow_CreateAndOpenMessageRequest,
    UiWindow_CreateAndOpenChoiceRequest,
    UiWindow_CreateAndOpenMessageRequest,
}};
